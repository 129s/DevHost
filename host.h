#pragma once

#include "keys.h"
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
 * > 设置绘制层级
 * 约定0为正常物体，负数和正数分别为background和foreground
 *--------------------------------------------------------------------------*/
Layer get_layer(void);
void set_layer(Layer layer);

/*--------------------------------------------------------------------------
 * > text
 *--------------------------------------------------------------------------*/
Str get_text(void);
void set_text(Str t, ...);
void append_text(Str t, ...);

Span measure_text(Str t);
int measure_textw(Str t);
int measure_texth(Str t);

Span measure_text_(void);
int measure_textw_(void);
int measure_texth_(void);

void draw_text(Str t, int x, int y);
void draw_textc(Str t, int x, int y, Color c);
void draw_textv(Str t, Pos p);
void draw_textvc(Str t, Pos p, Color c);

void draw_text_(int x, int y);
void draw_textc_(int x, int y, Color c);
void draw_textv_(Pos p);
void draw_textvc_(Pos p, Color c);

/*--------------------------------------------------------------------------
 * > sprite
 * SpID是保存在pxa资产中的静态标志符，而非运行时句柄
 * px编辑器将会在导出pxa时自动生成名称枚举，详情见types.h
 *--------------------------------------------------------------------------*/
void draw_sprite(SpID s, int x, int y);
void draw_spritev(SpID s, Pos pos);

/*--------------------------------------------------------------------------
 * > 加载一个.pxa图集
 * 由于atlas资源由host持有，调用侧要保证先load atlas再get sprite
 * 这类代码通常放在init回调开头，确保每次reload资源都重新加载
 *--------------------------------------------------------------------------*/
void load_atlas(Path path);

Layout sprite_layout(SpID id);
Span sprite_span(SpID id);
Pos sprite_tl(SpID id, Pos pos);
Pos sprite_pin(SpID id, Pos pos);
Rec sprite_rec(SpID id, Pos pos);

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
void output_int(int i);
void output_float(float f);
void output_double(double d);
void output_text(Str, ...);
void output_text_(void);

/*--------------------------------------------------------------------------
 * > mouse
 *--------------------------------------------------------------------------*/
Pos get_mouse_pos(void);
Vec get_mouse_delta(void);
int get_mouse_x(void);
int get_mouse_y(void);
void set_mouse_pos(int x, int y);
void set_mouse_posx(int x);
void set_mouse_posy(int y);

/*--------------------------------------------------------------------------
 * > keyboard
 *--------------------------------------------------------------------------*/
Key get_key(void);
bool key_down(Key key);
bool key_up(Key key);
bool key_released(Key key);
bool key_pressed(Key key);

/*--------------------------------------------------------------------------
 * > misc
 *--------------------------------------------------------------------------*/
Span screen_span(void);
void quit(void);
