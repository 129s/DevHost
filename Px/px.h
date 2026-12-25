#pragma once

#include "../types.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

enum {
  Frame_Max = 8,
  Canvas_W = 900,
  Canvas_H = 600,
  Canvas_Pxs = Canvas_W * Canvas_H,
  Pad_Min = 16,
};

/*--------------------------------------------------------------------------
 * > Frame
 * 确定了anim中的某一帧去画布哪里寻找
 * 不包含具体像素数据，因为数据存在canvas本身上
 * content是裁切掉透明的内容矩形
 *--------------------------------------------------------------------------*/
typedef struct {
  Rec content;
  Layout layout;
} Frame;

/*--------------------------------------------------------------------------
 * > Anim
 * Px中的基本创作对象
 * > 你无法创建超过Frame_Max帧数的动画
 * 当你产生这种需求时，首先应该考虑拆分成不同的anim
 * > frame_idx和frame_cnt是当前帧和用户实际创建的总帧数
 * > pos代表当前帧的ori的位置
 * > 静态sprite视作帧数为1的anim
 * > anim在导出时会被解构成sprite序列
 * > land是一个anim占领的画布区域
 * land之间会相撞，这保证了anim之间不会重叠
 * 用户可以调整land的大小，或是随画笔自动扩展
 * 当在无主之地上落笔时会自动创建一个anim
 *--------------------------------------------------------------------------*/
typedef struct {
  Str name;
  Pos pos;
  Frame frames[Frame_Max];
  Idx frame_idx;
  Cnt frame_cnt;
  Rec land;
} Anim;

typedef u8 Zoom;
/*--------------------------------------------------------------------------
 * > Canvas
 *--------------------------------------------------------------------------*/
typedef struct {
  Anim *anims;
  Cnt anim_cnt;
  Zoom zoom;
  Pos pos;
} Canvas;
typedef Pixel CanvasData[Frame_Max][Canvas_Pxs];

/*--------------------------------------------------------------------------
 * > Brush
 *--------------------------------------------------------------------------*/
typedef struct {
  Color primary;
  Color secondary;
  int size;
} Brush;

/*--------------------------------------------------------------------------
 * > Action 描述的是有开始和结束的操作
 *--------------------------------------------------------------------------*/
typedef enum {
  Action_None,
  Action_Stroke,
  Action_Pan,
  Action_Select,
  Action_Move,
  Action_Rename,
} Action;

/*--------------------------------------------------------------------------
 * > Stroke
 *--------------------------------------------------------------------------*/
typedef struct {
  bool active;
  Pos prev;
  /* target */
} Stroke;
