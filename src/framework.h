#include "../host.h"

typedef int Layer;
void set_layer(Layer layer);
Pos screen_center(void);
Span screen_span(void);

void *alloc_n(size_t element, Cnt n);
void set_seed(int s);
int randi(int l, int h);
float randf(float l, float h);

typedef int Pad; /* 负数向外，正数向内 */
void set_pad(Pad pad);

Pos span_colc(Cnt n, Idx i, Span spn, Pad pad);
Pos span_colc_(Cnt n, Idx i, Span span); /* i of n column center pos*/

bool rec_has(Rec r, Pos p);
