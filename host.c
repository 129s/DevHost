#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <libtcc.h>
#include <stdbool.h>
#include <unistd.h>

#define SRC_DIR "./src/"

// D means Default
#define DS_W 900
#define DS_H 600

typedef struct {
  SDL_Window *w;
  SDL_Renderer *r;
  TCCState *tcc;
  Uint64 t;
  int fps;
} Host_State;

#define DBG_BUF_L 256
char dbg_buf[DBG_BUF_L];

static SDL_EnumerationResult feed_src_to_tcc_cb(void *p, const char *dir,
                                                const char *file) {
  SDL_snprintf(dbg_buf, DBG_BUF_L, "%s%s", SRC_DIR, file);
  // SDL_LogError(SDL_LOG_CATEGORY_ERROR, dbg_buf);
  TCCState *tcc = (TCCState *)p;
  tcc_add_file(tcc, dbg_buf);
  return SDL_ENUM_CONTINUE;
}

SDL_AppResult SDL_AppInit(void **hs, int argc, char *argv[]) {
  SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "INIT");
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    const char *et = SDL_GetError();
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, et);
    return SDL_APP_FAILURE;
  }

  Host_State *s = SDL_calloc(1, sizeof(Host_State));
  if (!s) {
    return SDL_APP_FAILURE;
  }

  SDL_Window *w = SDL_CreateWindow("DevHost", DS_W, DS_H, SDL_WINDOW_RESIZABLE);
  if (!w) {
    return SDL_APP_FAILURE;
  }
  SDL_Renderer *r = SDL_CreateRenderer(w, NULL);
  if (!r) {
    return SDL_APP_FAILURE;
  }
  TCCState *tcc = tcc_new();
  tcc_set_output_type(tcc, TCC_OUTPUT_MEMORY);
  if (!SDL_EnumerateDirectory(SRC_DIR, feed_src_to_tcc_cb, tcc)) {
    const char *et = SDL_GetError();
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, et);
    return SDL_APP_FAILURE;
  }
  tcc_relocate(tcc);
  void (*fn)(void) = tcc_get_symbol(tcc, "test");
  fn();

  if (!tcc) {
    return SDL_APP_FAILURE;
  }
  s->w = w;
  s->r = r;
  s->tcc = tcc;
  s->t = SDL_GetTicks();
  s->fps = 60;

  *hs = s;
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *hs, SDL_Event *e) {
  if (e->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *hs) {
  Host_State *s = (Host_State *)hs;

  Uint64 et = SDL_GetTicks() - s->t;
  Uint64 ft = 1000 / s->fps;
  if (et < ft) {
    SDL_Delay(ft - et);
  }
  s->t = SDL_GetTicks();

  SDL_SetRenderDrawColor(s->r, 0, 0, 0, 0xFF);
  SDL_RenderClear(s->r);
  SDL_RenderPresent(s->r);
  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *hs, SDL_AppResult r) {
  if (r == SDL_APP_FAILURE) {
    const char *et = SDL_GetError();
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, et);
  }
  Host_State *s = (Host_State *)hs;
  if (s) {
    if (s->w) {
      SDL_DestroyWindow(s->w);
    }
    if (s->r) {
      SDL_DestroyRenderer(s->r);
    }
    SDL_free(s);
  }
  SDL_Quit();
}
