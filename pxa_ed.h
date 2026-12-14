#pragma once

#include "types.h"
#include <assert.h>

#define PXA_ED_MAGIC "PXAE"
#define PXA_ED_V_MAJ 0
#define PXA_ED_V_MIN 1

/*--------------------------------------------------------------------------
 * > .pxa格式说明
 *--------------------------------------------------------------------------
 * > 字节序统一采用小端序
 * > 整个文件分为runtime和editor两段
 * runtime段的魔数为PXAR，editor段则是PXAE
 * editor段的起始位置为rt_size(从整个文件头算起的，包含rtheader本身)
 * editor段的大小为ed_size，因此整个文件的大小将会是rt_size+ed_size
 * 本文件是editor段的格式定义
 *--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------
 * > PxaEdHeader
 * editor段布局:
 * PxaEdHeader
 * PxaEdAm[am_cnt]
 * PxaEdFr[fr_cnt]
 * Pixel[canvas_w_w*canvas_h]
 *--------------------------------------------------------------------------*/
typedef struct {
  u8 magic[4];
  u32 v_maj;
  u32 v_min;
  u32 ed_size;
  u32 canvas_w;
  u32 canvas_h;
  u32 am_cnt;
  u32 fr_cnt;
} PxaEdHeader;
_Static_assert(sizeof(PxaEdHeader) == 32, "Unexpected PxaEdHeader layout");

/*--------------------------------------------------------------------------
 * > PxaEdAnim
 * frame_fst: PxaEdFr[]的起始索引
 * frame_cnt: 总帧数
 *--------------------------------------------------------------------------*/
typedef struct {
  u32 frame_fst;
  u32 frame_cnt;
} PxaEdAnim;
_Static_assert(sizeof(PxaEdAnim) == 8, "Unexpected PxaEdAnim layout");

/*--------------------------------------------------------------------------
 * > PxaEdFrame
 * x/y: 该帧对应区域左上角在编辑器画布中的坐标
 *--------------------------------------------------------------------------*/
typedef struct {
  i32 x;
  i32 y;
} PxaEdFrame;
_Static_assert(sizeof(PxaEdFrame) == 8, "Unexpected PxaEdFrame layout");

/*--------------------------------------------------------------------------
 * > 接下来是一段连续的RGBA，草稿区的canvas数据存在这里
 *--------------------------------------------------------------------------*/
