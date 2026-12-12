#include "framework.h"
#include <stddef.h>

typedef struct {
  int money;
  int daily_payment;
} Newsroom;

typedef int Money;

typedef struct {
  Str title;
  Str content;
  Idx idx;
  Money fee;
  const Sprite *img;
} NewsDraft;

typedef enum {
  PXS_Background,
  PXS_News_Test,
} Px_Gen;

SpRef bg;
SpRef ns;

typedef enum {
  draft_ct = 4,
} ConstInts;
NewsDraft *drafts;

void init(void) {
  bg = get(PXS_Background);
  ns = get(PXS_News_Test);

  NewsDraft *nd_p = (NewsDraft *)alloc_n(sizeof(NewsDraft), draft_ct);

  for (int i = 0; i < draft_ct; i++) {
    nd_p[i].idx = i;
    nd_p[i].img = ns;
    nd_p[i].title = "";
    nd_p[i].content = "";
    nd_p[i].fee = randi(40, 90);
  }
  drafts = nd_p;
}

void update(float dt) {}

void draw_bg(void) {
  set_layer(-1);
  draw_spritev(bg, screen_center());
}
void draw_drafts() {
  set_layer(0);
  set_pad(32);
  Span s = screen_span();
  for (int i = 0; i < draft_ct; i++) {
    Pos cc = span_colc_(draft_ct, i, s);
    draw_spritev(drafts[i].img, cc);
  }
}

void draw(void) {
  draw_bg();
  draw_drafts();
}
