#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef int32_t i32;
typedef float f32;
typedef double f64;
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;

typedef u32 FPS;

typedef const char *Str;
typedef Str Path;
typedef float Factor; /* 0-1.0 */
typedef struct {
  int f, t;
} Range;

typedef u32 Color; /* RGBA */
typedef Color Pixel;
typedef int Layer;

typedef size_t Idx;
typedef size_t Cnt;

typedef struct {
  int x, y;
} Vec;
typedef Vec Pos;

typedef struct {
  int w, h;
} Span;

typedef struct {
  int x, y, w, h; /* 左闭右开 */
} Rec;

/*--------------------------------------------------------------------------
 * > Layout
 * 描述了一个矩形在自身局部坐标系中的空间属性，以左上角为原点
 * 设计初衷主要是解决sprite拼接问题
 * span: 矩形的大小，w h对应宽高
 * ori: 对屏幕而言，对象的参考原点
 * 在绘制对象时，屏幕坐标的像素就是ori对应的像素
 * 对象原先的绘制原点(比如左上角)在屏幕中的位置=pos-ori
 * pin: 供其他物体对齐用的挂接点，比如手和剑柄，对话框和头像框
 * rec: 具体用法取决于用户，通常用做碰撞检测，或是ui元素的交互热区
 * 通常这些字段会在可视化编辑器中调好导进资产，运行时只读访问
 *--------------------------------------------------------------------------*/
typedef struct {
  Span span;
  Pos ori;
  Pos pin;
  Rec rec;
} Layout;
static inline Pos layout_tl(Layout l, Pos pos) {
  return (Pos){
      .x = pos.x - l.ori.x,
      .y = pos.y - l.ori.y,
  };
}
static inline Pos layout_pin(Layout l, Pos pos) {
  Pos tl = layout_tl(l, pos);
  return (Pos){
      .x = tl.x + l.pin.x,
      .y = tl.y + l.pin.y,
  };
}
static inline Rec layout_rec(Layout l, Pos pos) {
  Pos tl = layout_tl(l, pos);
  return (Rec){
      .x = tl.x + l.rec.x,
      .y = tl.y + l.rec.y,
      .w = l.rec.w,
      .h = l.rec.h,
  };
}

/*--------------------------------------------------------------------------
 * > Sprite
 * 运行时sprite对象
 * SpID 唯一确定sprite的标志符
 * 高32位索引atlas，低32位索引sprite
 * 同属一个动画的spid连续递增
 *--------------------------------------------------------------------------*/
typedef u64 SpID;
typedef struct {
  SpID id;
  Layout l;
} Sprite;
