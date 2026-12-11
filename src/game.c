#include "../types.h"
#include <stddef.h>

typedef const char *Str;

typedef struct {
  Str name;

} Company;
typedef struct {
  int money;
  int daily_payment;
} Newsroom;
typedef enum {
  L_Company,
  L_Society,
  L_Daily,
  L_Deep,
  L_Hot,
  L_Scoop,
  L_Flash,
  L_Count
} NewsLabel;

typedef float Factor; /* 0-1.0 */
typedef int Money;
typedef struct Sprite Sprite;
typedef const Sprite *SpRef;

typedef int Layer;
void set_layer(Layer layer);
void draw_sprite(SpRef s, int x, int y, Layer l);
void draw_spritev(SpRef s, Pos p, Layer l);
void draw_sprite_(SpRef s, int x, int y);
void draw_spritev_(SpRef s, Pos p);
Pos screen_center();
Span screen_span();

void pin(SpRef select, int x, int y);
void pinv(SpRef select, Pos pos);

typedef struct {
  Str title;
  Str content;
  Idx idx;
  Factor attraction;
  NewsLabel label;
  Money fee;
  const Sprite *img;
} NewsDraft;

typedef enum {
  PXS_Background,
  PXS_News_Test,
} Px_Gen;

SpRef get(ID sp_id);

SpRef bg;
SpRef ns;
typedef enum {
  draft_ct = 4,
} ConstInts;
NewsDraft *drafts;
void *alloc_n(size_t element, Cnt n);
void set_seed(int s);
int randi(int l, int h);
float randf(float l, float h);
typedef struct {
  int f, t;
} Range;
Factor sigmoid(int i, int f, int t);
Factor sigmoidr(int i, Range r);
int logit(Factor p, int f, int t);
int logitr(Factor p, Range r);
void shuffle(void *array, int n);

void init(void) {
  bg = get(PXS_Background);
  ns = get(PXS_News_Test);

  NewsDraft *nd_p = (NewsDraft *)alloc_n(sizeof(NewsDraft), draft_ct);

  for (int i = 0; i < draft_ct; i++) {
    nd_p[i].idx = i;
    nd_p[i].img = ns;
    Factor atr = randf(0, 1);
    nd_p[i].attraction = atr;
    nd_p[i].title = "";
    nd_p[i].content = "";
    nd_p[i].fee = logit(atr, 72, 256);
    nd_p[i].label = randi(0, L_Count);
  }
  drafts = nd_p;
}

void update(void) {}

void draw_bg(void) {
  set_layer(-1);
  draw_spritev_(bg, screen_center());
}

typedef int Pad; /* 负数向外，正数向内 */
void set_pad(Pad pad);

Pos span_colc(Cnt n, Idx i, Span spn, Pad pad);
Pos span_colc_(Cnt n, Idx i, Span span); /* i of n column center pos*/

void draw_drafts() {
  set_layer(0);
  set_pad(32);
  Span s = screen_span();
  for (int i = 0; i < draft_ct; i++) {
    Pos cc = span_colc_(draft_ct, i, s);
    draw_spritev_(drafts[i].img, cc);
  }
}

void draw(void) {
  draw_bg();
  draw_drafts();
}
