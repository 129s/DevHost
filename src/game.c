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
  SpID img;
} NewsDraft;

typedef enum {
  PX_Background,
  PX_NewsTest,
} PX_MAIN;

typedef enum {
  draft_ct = 4,
} ConstInts;
NewsDraft *drafts;

void init(void) {
  load_atlas("./main.pxa");

  NewsDraft *nd_p = (NewsDraft *)alloc_n(sizeof(NewsDraft), draft_ct);

  for (int i = 0; i < draft_ct; i++) {
    nd_p[i].idx = i;
    nd_p[i].img = PX_NewsTest;
    nd_p[i].title = "工友来信";
    nd_p[i].content = "锅炉房每天有大量余热，澡堂里的水却不温不火。希望厂里引建"
                      "一条管道，让大伙能痛快地洗上个热水澡。";
    nd_p[i].fee = randi(40, 90);
  }
  drafts = nd_p;
}

typedef enum {
  Sc_Newsroom,
  Sc_Street,
} SceneKind;
typedef int Scene;
Scene scene;

void update(float dt) {
  switch (scene) {
  case Sc_Newsroom:
    break;
  case Sc_Street:
    break;
  default:
    break;
  }
}

void draw_newsroom(void) {
  set_layer(-1);
  draw_spritev(PX_Background, screen_center());
  set_layer(0);
  set_pad(32);
  Span s = screen_span();
  for (int i = 0; i < draft_ct; i++) {
    Pos cc = span_colc_(draft_ct, i, s);
    draw_spritev(drafts[i].img, cc);
  }
}

void draw(void) {
  switch (scene) {
  case Sc_Newsroom:
    draw_newsroom();
    break;
  case Sc_Street:
    break;
  default:
    break;
  }
}
