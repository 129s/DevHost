#include "assets.h"
#include "framework.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <threads.h>

typedef int Money;
enum {
  Draft_Cnt = 4,
};
typedef struct {
  Str title;
  Str content;
  Range fee;
  SpID img;
} NewsDef;

typedef enum {
  News_Letter,
  News_Society,
  News_Cnt,
} NewsKind;

typedef struct {
  NewsKind kind;
  Money fee;
  bool selected;
  bool published;
} News;

static const NewsDef news_defs[News_Cnt] = {
    [News_Letter] =
        {
            .title = "工友来信",
            .content = "锅炉房每天有大量余热，澡堂里的水却不温不火。希望厂里"
                       "引建一条管道，让大伙能痛快地洗上个热水澡。",
            .fee = {40, 90},
            .img = PX_Mock_News_Letter,
        },
    [News_Society] =
        {
            .title = "社会焦点",
            .content =
                "三家肉企被曝病猪进场，普通消费者该如何避免买到问题猪肉？",
            .fee = {70, 120},
            .img = PX_Mock_News_Society,
        },
};

const NewsDef *news_def(NewsKind kind) { return &news_defs[kind]; }
News news_create(NewsKind kind) {
  const NewsDef *def = news_def(kind);
  return (News){
      .kind = kind,
      .fee = randi(def->fee.f, def->fee.t),
  };
}

typedef struct {
  Money money;
  Money daily_payment;
  News drafts[Draft_Cnt];
} Newsroom;

typedef enum {
  Sc_Title,
  Sc_Newsroom,
  Sc_Street,
  Sc_Cnt,
} SceneKind;

typedef int Day;
typedef struct {
  Day day;
  SceneKind scene;
  Newsroom newsroom;
} Game;
Game game;

void init(void) {
  load_atlas("./main.pxa");
  game.scene = Sc_Title;
  game.day = 0;
  for (int i = 0; i < Draft_Cnt; i++) {
    game.newsroom.drafts[i] = news_create(News_Letter);
  }
}

void update(float dt) {
  switch (game.scene) {
  case Sc_Title:
    break;
  case Sc_Newsroom:
    break;
  case Sc_Street:
    break;
  default:
    error("Unkown Scene");
    break;
  }
}

void draw_newsroom(void) {
  set_layer(-1);
  draw_spritev(PX_Mock_Newsroom, screen_center());
  set_layer(0);
  set_pad(32);
  Span s = screen_span();
  for (int i = 0; i < Draft_Cnt; i++) {
    Pos cc = span_colc_(Draft_Cnt, i, s);
    draw_spritev(news_def(game.newsroom.drafts[i].kind)->img, cc);
  }
}

void draw(void) {
  switch (game.scene) {
  case Sc_Title:
    break;
  case Sc_Newsroom:
    draw_newsroom();
    break;
  case Sc_Street:
    break;
  default:
    error("Unkown Scene");
    break;
  }
}
