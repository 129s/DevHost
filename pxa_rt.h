#pragma once

#include "types.h"
#include <assert.h>

#define PXA_RT_MAGIC "PXAR"
#define PXA_RT_V_MAJ 0
#define PXA_RT_V_MIN 1

/*--------------------------------------------------------------------------
 * > .pxa格式说明
 *--------------------------------------------------------------------------
 * > 字节序统一采用小端序
 * > 整个文件分为runtime和editor两段
 * runtime段的魔数为PXAR，editor段则是PXAE
 * runtime段会在rt_size处结束，同时也是editor段的开始
 * 本文件是runtime段的格式定义
 *--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------
 * > PxaRtHeader
 * runtime段布局:
 * PxaRtHeader
 * PxaSp[sp_cnt]
 * Pixel[atlas_w*atlas_h]
 *--------------------------------------------------------------------------*/
typedef struct {
  u8 magic[4];
  u32 v_maj;
  u32 v_min;
  u32 rt_size;
  u32 atlas_id;
  u32 atlas_w;
  u32 atlas_h;
  u32 sp_cnt;
} PxaRtHeader;
_Static_assert(sizeof(PxaRtHeader) == 32, "Unexpected PxaRtHeader layout");

/*--------------------------------------------------------------------------
 * > PxaSprite
 * id 该sprite在atlas中的唯一标识，随px编辑器导出生成
 * id内存的高32位用于索引atlas，低32位索引sprite
 * 属于同一个动画的sprite，id连续递增
 * px还会生成的一个assets.h文件，为每个atlas生成一组宏
 * 这组宏为每个id生成一个用户代码可引用的符号，格式为:
 * PX_ATLASNAME_SPRITENAME_IDX
 * 约定main.pxa的生成的符号格式简写为PX_SPRITENAME_IDX
 * 其中IDX为该sprite在它对应的帧序列动画中的编号
 * px还将生成两个宏(简写规则相同):
 * PX_ATLASNAME_SPRITENAME，指向第一帧的sprite id，是IDX为0的等价写法
 * PX_ATLASNAME_SPRITENAME_CNT，定义为对应动画总帧数
 * x/y是该sprite左上角在atlas中的位置
 * 其余字段组成了这个sprite的layout，详情见types.h
 *--------------------------------------------------------------------------*/
typedef struct {
  u64 id;
  i32 x, y;
  i32 span_w, span_h;
  i32 ori_x, ori_y;
  i32 pin_x, pin_y;
  i32 rec_x, rec_y;
  i32 rec_w, rec_h;
} PxaSprite;
_Static_assert(sizeof(PxaSprite) == 56, "Unexpected PxaSprite layout");

/*--------------------------------------------------------------------------
 * > 接下来是一段连续的RGBA，实际的atlas数据存在这里
 *--------------------------------------------------------------------------*/
