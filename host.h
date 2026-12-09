#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

typedef uint32_t Color; /* RGBA */
typedef Color Pixel;

typedef size_t Idx;
typedef size_t Cnt;
typedef struct {
  size_t i, c; /* [i, i + c) */
} Clip;

typedef struct {
  int x, y;
} Vec;
typedef Vec Pos;
typedef Vec Ori;
typedef Vec Pin;

typedef struct {
  int w, h;
} Span;

typedef struct {
  int x, y, w, h; /* 左闭右开 */
} Rec;

typedef struct Font Font;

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
  Ori ori;
  Pin pin;
  Rec rec;
} Layout;

/*--------------------------------------------------------------------------
 * > Render
 * 决定如何把对象绘制到屏幕上
 * 注意host不提供相机变换，需要在用户代码中按需手写
 * pos: 对象的屏幕坐标，决定了是ori所在的像素会被画在屏幕的哪个位置上
 * layer: 渲染层级，数值越大越靠前
 * 约定0为正常物体层级，负数是background，正数是foreground
 * visible: true显示，false隐藏
 *--------------------------------------------------------------------------*/
typedef struct {
  Pos pos;
  int layer;
  bool visible;
} Render;

typedef struct Sprite Sprite;

/*--------------------------------------------------------------------------
 * > 以下是API
 *--------------------------------------------------------------------------
 * > 关于get/set函数
 * host会维护一个指针槽位以便快速调试
 * 但大部分情况下调用方应该显式传入指针
 * > 同一个api将提供多种变体，用尾缀区分
 *--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------
 * > 用户代码入口
 *--------------------------------------------------------------------------*/
typedef void (*CB_Init)(void);
typedef void (*CB_Update)(float dt);
typedef void (*CB_Draw)(void);
typedef void (*CB_Debug)(void);

/*--------------------------------------------------------------------------
 * > debugmode
 * 开启后host将会在CB_Draw后执行CB_Debug的代码
 *--------------------------------------------------------------------------*/
void debug_on(void);
void debug_off(void);

/*--------------------------------------------------------------------------
 * > text
 *--------------------------------------------------------------------------*/
const char *get_text(void);
void set_text(const char *t, ...);
void append_text(const char *t, ...);

Span measure_text_(void);
int measure_text_w_(void);
int measure_text_h_(void);
Span measure_text(const char *t, ...);
int measure_text_w(const char *t, ...);
int measure_text_h(const char *t, ...);

void draw_text(void);
void draw_text_c(Color c);
void draw_text_at_p(int x, int y);
void draw_text_pc(int x, int y, Color c);
void draw_text_at_v(Pos p);
void draw_text_vc(Pos p, Color c);

/*--------------------------------------------------------------------------
 * > sprite
 *--------------------------------------------------------------------------*/
const Sprite *get_sprite(void);
void set_sprite(const Sprite *s);

void draw_sprite_(void);
void draw_sprite_p_(int x, int y);
void draw_sprite_v_(Pos pos);
void draw_sprite(const Sprite *s);
void draw_sprite_p(const Sprite *s, int x, int y);
void draw_sprite_v(const Sprite *s, Pos pos);

/*--------------------------------------------------------------------------
 * > 将调试对象打印到控制台
 * 输出格式是"type: value"
 * vec: (23,-17)
 * color: 0xffffffff
 * int: 5
 * float: 0.25
 * double: 0.25
 * output_text会直接输出文本，没有标头
 *--------------------------------------------------------------------------*/
void output_vec(int x, int y);
void output_vec_v(Vec v);
void output_color(Color color);
void output_color_(void);
void output_int(int i);
void output_float(float f);
void output_double(double d);
void output_text(const char *, ...);
void output_text_(void);
