#include <errno.h>
#include <stdio.h>
#include <sys/inotify.h>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <libtcc.h>
#include <stdbool.h>
#include <unistd.h>

#define SRC_DIR "./src/"
#define IN_MASK                                                                \
  (IN_CREATE | IN_DELETE | IN_MODIFY | IN_MOVED_FROM | IN_MOVED_TO)

// D means Default
#define DS_W 900
#define DS_H 600

typedef struct {
  SDL_Window *w;
  SDL_Renderer *r;
  TCCState *tcc;
  Uint64 t;
  int fps;
  int ifd;
  bool rebuild;
} Host_State;

#define DBG_BUF_L 256
char dbg_buf[DBG_BUF_L];

static SDL_EnumerationResult feed_src_to_tcc_cb(void *p, const char *dir,
                                                const char *file) {
  if (!file) {
    return SDL_ENUM_CONTINUE;
  }
  size_t l = SDL_strlen(file);
  if (l < 2 || SDL_strcmp(file + l - 2, ".c") != 0) {
    return SDL_ENUM_CONTINUE;
  }
  SDL_snprintf(dbg_buf, DBG_BUF_L, "%s%s", SRC_DIR, file);
  // SDL_LogError(SDL_LOG_CATEGORY_ERROR, dbg_buf);
  TCCState *tcc = (TCCState *)p;
  tcc_add_file(tcc, dbg_buf);
  return SDL_ENUM_CONTINUE;
}

static int tcc_rebuild_src(Host_State *s) {
  if (s->tcc) {
    tcc_delete(s->tcc);
  }
  TCCState *tcc = tcc_new();
  if (!tcc) {
    return SDL_APP_FAILURE;
  }
  tcc_set_output_type(tcc, TCC_OUTPUT_MEMORY);
  if (!SDL_EnumerateDirectory(SRC_DIR, feed_src_to_tcc_cb, tcc)) {
    const char *et = SDL_GetError();
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, et);
    return -1;
  }
  tcc_relocate(tcc);
  void (*fn)(void) = tcc_get_symbol(tcc, "on_rebuild");
  if (fn) {
    fn();
  }
  return 0;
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
  s->ifd = inotify_init1(IN_CLOEXEC | IN_NONBLOCK);
  if (s->ifd < 0) {
    return SDL_APP_FAILURE;
  }
  if (inotify_add_watch(s->ifd, SRC_DIR, IN_MASK) < 0) {
    close(s->ifd);
    return SDL_APP_FAILURE;
  }
  tcc_rebuild_src(s);

  s->rebuild = true;
  s->w = w;
  s->r = r;
  s->t = SDL_GetTicks();
  s->fps = 60;

  *hs = s;
  return SDL_APP_CONTINUE;
}

#include <limits.h>
#define IN_BUF_L (16 * (sizeof(struct inotify_event) + NAME_MAX + 1))
static void poll_src_changes(Host_State *s) {
  // SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SHOULDLOG");
  char buf[IN_BUF_L];
  for (;;) {
    ssize_t len = read(s->ifd, buf, sizeof(buf));
    if (len == 0) {
      break;
    }
    if (len < 0) {
      if (errno == EAGAIN || errno == EWOULDBLOCK) {
        break;
      }
      if (errno == EINTR) {
        continue;
      }
      perror("read_inotify");
      break;
    }
    for (char *ptr = buf; ptr < buf + len;) {
      struct inotify_event *e = (struct inotify_event *)ptr;
      const char *name = e->name;
      if (e->mask & IN_MASK) {
        s->rebuild = true;
      }
      ptr += sizeof(struct inotify_event) + e->len;
    }
  }
}

SDL_AppResult SDL_AppEvent(void *hs, SDL_Event *e) {
  if (e->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *hs) {
  Host_State *s = (Host_State *)hs;
  if (s->rebuild) {
    s->rebuild = false;
    if (tcc_rebuild_src(s) < 0) {
      return SDL_APP_FAILURE;
    }
  }
  poll_src_changes(s);

  SDL_SetRenderDrawColor(s->r, 0, 0, 0, 0xFF);
  SDL_RenderClear(s->r);
  SDL_RenderPresent(s->r);

  Uint64 et = SDL_GetTicks() - s->t;
  Uint64 ft = 1000 / s->fps;
  if (et < ft) {
    SDL_Delay(ft - et);
  }
  s->t = SDL_GetTicks();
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
