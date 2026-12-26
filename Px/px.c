#include "px.h"
#include <math.h>
#include <stdio.h>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

// D means Default
#define DS_W 900
#define DS_H 600

typedef struct {
  float pressure;
  float prev_touch_x;
  float prev_touch_y;
  float tilt_x;
  float tilt_y;
} Pen;

typedef struct {
  Canvas canvas;
  Brush brush;
  Pen pen;
  SDL_Window *window;
  SDL_Renderer *renderer;
  CanvasData *pxs;
  SDL_Texture *tex;
} Editor;

void focus_anim(Editor *e, Idx i);
void focus_next_frame(Editor *e);

void select_rec(Editor *e, Rec r);
void clear_selection(Editor *e);

SDL_AppResult SDL_AppInit(void **edv, int argc, char *argv[]) {
  SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "INIT");
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    const char *et = SDL_GetError();
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, et);
    return SDL_APP_FAILURE;
  }

  Editor *ed = SDL_malloc(sizeof(Editor));
  if (!ed) {
    return SDL_APP_FAILURE;
  }

  SDL_Window *w = SDL_CreateWindow("Px", DS_W, DS_H, SDL_WINDOW_RESIZABLE);
  if (!w) {
    return SDL_APP_FAILURE;
  }
  ed->window = w;

  SDL_Renderer *r = SDL_CreateRenderer(w, NULL);
  if (!r) {
    return SDL_APP_FAILURE;
  }
  ed->renderer = r;

  CanvasData *cd = SDL_calloc(1, sizeof(CanvasData));
  if (!cd) {
    return SDL_APP_FAILURE;
  }
  ed->pxs = cd;
  SDL_Texture *tex =
      SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA8888,
                        SDL_TEXTUREACCESS_STREAMING, Canvas_W, Canvas_H);
  if (!tex) {
    return SDL_APP_FAILURE;
  }
  SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_PIXELART);
  SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
  ed->tex = tex;
  Canvas c = {.anim_cnt = 0, .zoom = 4, .pos = 0};
  ed->canvas = c;
  Brush b = {.primary = 0x000000FF, .secondary = 0xFFFFFFFF, .size = 4};
  ed->brush = b;
  Pen p = {.pressure = 0.0f,
           .prev_touch_x = -1.0f,
           .prev_touch_y = -1.0f,
           .tilt_x = 0.0f,
           .tilt_y = 0.0f};
  ed->pen = p;

  SDL_SetRenderDrawColor(r, 0xFF, 0xFF, 0xFF, 0xFF);
  SDL_RenderClear(r);

  *edv = ed;
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *edv, SDL_Event *e) {
  Editor *ed = (Editor *)edv;
  if (e->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  if (e->type == SDL_EVENT_PEN_MOTION) {
    if (ed->pen.pressure > 0.0f) {
      if (ed->pen.prev_touch_x >= 0.0f) {
        SDL_SetRenderDrawColor(ed->renderer, 0, 0, 0, 0xFF);
        // SDL_RenderLine(ed->renderer, ed->pen.prev_touch_x,
        // ed->pen.prev_touch_y, e->pmotion.x, e->pmotion.y);
        // printf("%.1f\n", ed->pen.prev_touch_x);
        float spx = ed->pen.prev_touch_x;
        float spy = ed->pen.prev_touch_y;
        float sx = e->pmotion.x;
        float sy = e->pmotion.y;
        float x = (sx - ed->canvas.pos.x) / ed->canvas.zoom;
        float y = (sy - ed->canvas.pos.y) / ed->canvas.zoom;
        if (x > Canvas_W) {
          x = Canvas_W;
        }
        if (y > Canvas_H) {
          y = Canvas_H;
        }
        // printf("%.1f\n", x);
        // printf("%.1f\n", y);
        // printf("%d\n", (int)y * Canvas_W + (int)x);
        int r = ed->pen.pressure * ed->brush.size;
        for (int i = 0; i < Canvas_Pxs; i++) {
          if (r < sqrt((i % Canvas_W - (int)x) * (i % Canvas_W - (int)x) +
                       (i / Canvas_W - (int)y) * (i / Canvas_W - (int)y))) {
            continue;
          }
          // (*(ed->pxs))[0][(int)y * Canvas_W + (int)x] = 0x000000FF;
          (*(ed->pxs))[0][i] = 0x000000FF;
        }
        int pitch = Canvas_W * (int)sizeof(Pixel);
        SDL_UpdateTexture(ed->tex, NULL, (*ed->pxs)[0], pitch);
      }
      ed->pen.prev_touch_x = e->pmotion.x;
      ed->pen.prev_touch_y = e->pmotion.y;
    } else {
      ed->pen.prev_touch_x = -1.0f;
      ed->pen.prev_touch_y = -1.0f;
    }
  } else if (e->type == SDL_EVENT_PEN_AXIS) {
    if (e->paxis.axis == SDL_PEN_AXIS_PRESSURE) {
      ed->pen.pressure = e->paxis.value;
    } else if (e->paxis.axis == SDL_PEN_AXIS_XTILT) {
      ed->pen.tilt_x = e->paxis.value;
    } else if (e->paxis.axis == SDL_PEN_AXIS_YTILT) {
      ed->pen.tilt_y = e->paxis.value;
    }
  }
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *edv) {
  Editor *ed = (Editor *)edv;
  SDL_SetRenderDrawColor(ed->renderer, 0xFF, 0xFF, 0xFF, 0xFF);
  SDL_RenderClear(ed->renderer);
  SDL_FRect dst = {
      .x = (float)ed->canvas.pos.x,
      .y = (float)ed->canvas.pos.y,
      .w = (float)(Canvas_W * ed->canvas.zoom),
      .h = (float)(Canvas_H * ed->canvas.zoom),
  };
  SDL_RenderTexture(ed->renderer, ed->tex, NULL, &dst);
  SDL_RenderPresent(ed->renderer);
  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *edv, SDL_AppResult r) {
  if (r == SDL_APP_FAILURE) {
    const char *et = SDL_GetError();
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, et);
  }
  Editor *ed = (Editor *)edv;
  if (ed) {
    if (ed->pxs) {
      SDL_free(ed->pxs);
    }
    if (ed->tex) {
      SDL_DestroyTexture(ed->tex);
    }
    if (ed->window) {
      SDL_DestroyWindow(ed->window);
    }
    if (ed->renderer) {
      SDL_DestroyRenderer(ed->renderer);
    }
    SDL_free(ed);
  }
  SDL_Quit();
}
