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

/*--------------------------------------------------------------------------
 * > Render
 * 决定如何把对象绘制到屏幕上
 * 注意host不提供相机变换，需要在用户代码中按需手写
 * pos: 对象的屏幕坐标，决定了是ori所在的像素会被画在屏幕的哪个位置上
 * layer: 渲染层级，数值越大越靠前
 * 约定0为正常物体层级，负数是background，正数是foreground
 *--------------------------------------------------------------------------*/
typedef struct {
  Pos pos;
  int layer;
  bool flip_x;
} Render;

/*--------------------------------------------------------------------------
 * > Sprite
 * SpID 唯一确定sprite的标志符
 * 高32位索引atlas，低32位索引sprite
 * 同属一个动画的spid连续递增
 *--------------------------------------------------------------------------*/
typedef u64 SpID;
typedef struct {
  SpID id;
  Layout l;
} Sprite;
