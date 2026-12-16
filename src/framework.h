#include "../host.h"

Pos screen_center(void);

void *alloc_n(size_t element, Cnt n);
void set_seed(int s);
int randi(int l, int h);
float randf(float l, float h);

typedef int Pad; /* 负数向外，正数向内 */
void set_pad(Pad pad);

Pos span_colc(Cnt n, Idx i, Span span, Pad pad);
Pos span_colc_(Cnt n, Idx i, Span span); /* i of n column center pos*/

Rec rec_pad(Pad pad);
Pos rec_colc(Rec r, Cnt n, Idx i);
Pos rec_rowc(Rec r, Cnt n, Idx i);

bool rec_has(Rec r, Pos p);

void error(Str msg);
