#include "../host.h"

typedef int Layer;
void set_layer(Layer layer);
Pos screen_center(void);
Span screen_span(void);

void pin(SpRef select, int x, int y);
void pinv(SpRef select, Pos pos);

SpRef get(ID sp_id);
void *alloc_n(size_t element, Cnt n);
void set_seed(int s);
int randi(int l, int h);
float randf(float l, float h);
Factor sigmoid(int i, int f, int t);
Factor sigmoidr(int i, Range r);
int logit(Factor p, int f, int t);
int logitr(Factor p, Range r);
void shuffle(void *array, int n);

typedef int Pad; /* 负数向外，正数向内 */
void set_pad(Pad pad);

Pos span_colc(Cnt n, Idx i, Span spn, Pad pad);
Pos span_colc_(Cnt n, Idx i, Span span); /* i of n column center pos*/
