#pragma once

#include "types.h"

/*--------------------------------------------------------------------------
 * > Host API
 *--------------------------------------------------------------------------
 * > 关于get/set函数
 * host会维护一个指针槽位以便快速调试
 * 但大部分情况下调用方应该显式传入指针
 * > 尾缀规则说明
 * 下划线结尾的函数操作host当前槽位的对象，多用于临时调试和快速测试
 * v表示传坐标结构体，c为color，w h分别是宽高
 * 组合排列顺序与参数顺序一致
 *--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------
 * > 用户代码入口
 * 四个回调类型分别对应的用户代码函数名如下
 * void init()
 * void update(float dt)
 * void draw()
 * void debug()
 * host侧每次热更代码后会调用一次init，然后在循环中按顺序update，draw，debug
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
int measure_textw_(void);
int measure_texth_(void);

void draw_text(const char *t, int x, int y);
void draw_textc(const char *t, int x, int y, Color c);
void draw_textv(const char *t, Pos p);
void draw_textvc(const char *t, Pos p, Color c);

void draw_text_(int x, int y);
void draw_textc_(int x, int y, Color c);
void draw_textv_(Pos p);
void draw_textvc_(Pos p, Color c);

/*--------------------------------------------------------------------------
 * > sprite
 *--------------------------------------------------------------------------*/
const Sprite *get_sprite(void);
void set_sprite(const Sprite *s);

void draw_sprite(const Sprite *s, int x, int y);
void draw_spritev(const Sprite *s, Pos pos);
void draw_sprite_(int x, int y);
void draw_spritev_(Pos pos);

/*--------------------------------------------------------------------------
 * > 由于当前框架只做固定路径的单atlas，所以load atlas签名很简单
 * 但因为host隐式地持有了atlas，调用侧要保证先load atlas再load sprite
 * 这类代码通常放在init回调开头，确保每次reload资源都重新加载
 *--------------------------------------------------------------------------*/
void load_atlas(void);

/*--------------------------------------------------------------------------
 * > ID是保存在pxa资产中的静态标志符，而非运行时句柄
 * px编辑器将会在导出pxa时自动生成名称枚举，格式为PX_name
 *--------------------------------------------------------------------------*/
const Sprite *load_sprite(const ID id);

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
void output_vecv(Vec v);
void output_color(Color color);
void output_color_(void);
void output_int(int i);
void output_float(float f);
void output_double(double d);
void output_text(const char *, ...);
void output_text_(void);
