#ifndef _VC7_H
#define _VC7_H

#include <stdint.h>
#include "boardinfo.h"
#include "emu68-vc4.h"

/* BCM2712 (VideoCore VII / SCALER6) HVS register & DLIST offsets */
#define VC7_HVS_VERSION              0x0000UL
#define VC7_HVS_DLIST_OFFSET         0x4000UL
#define VC7_HVS_D0_CH0_CTRL          0x0100UL
#define VC7_HVS_D0_CH0_DLIST         0x0110UL
#define VC7_HVS_D0_CH0_STAT          0x0118UL
#define VC7_HVS_C0_CH0_CTRL          0x0030UL
#define VC7_HVS_C0_CH0_DLIST         0x003CUL
#define VC7_HVS_C0_CH0_STAT          0x0044UL
/* List in use, bits 11-0 (Linux: SCALER6D_DISP0_DL / SCALER6_DISP0_DL) */
#define VC7_HVS_D0_CH0_DL            0x011cUL
#define VC7_HVS_C0_CH0_DL            0x0048UL
#define VC7_HVS_DL_LACT_MASK         0x0fffUL

#define VC7_DLIST_RTG_HEAD           0x0200UL
/* Four lists for a split screen, used in turn: above the CLUT, the kernel and all blocks of buddyalloc.c (0 - 0x2ff) */
#define VC7_DLIST_SPLIT_HEAD         0x0440UL
#define VC7_DLIST_SPLIT_SIZE         0x0040UL
#define VC7_DLIST_SPLIT_END          0x0540UL
#define VC7_HVS_CXM_SIZE             0x0004UL    /* Linux: SCALER6_CXM_SIZE */
#define VC7_DLIST_BLANK_HEAD         0x0280UL
#define VC7_DLIST_CLUT_OFFSET        0x0300UL
/*
 * Filter kernels, 11 words each. Their own places: the memory of BuddyAlloc() (0x000-0x2ff) contains the lists at
 * 0x200 and 0x280, so a kernel from there can end up in the list on the display.
 */
#define VC7_DLIST_KERNEL_OFFSET      0x0420UL
#define VC7_DLIST_KERNEL2_OFFSET     0x0400UL    /* VCMD_SET_KERNEL writes the smooth kernel which is not in use */
#define VC7_DLIST_NEAREST_OFFSET     0x0430UL

#define VC7_UPM_BASE_RTG             0UL
#define VC7_UPM_HANDLE_RTG           0UL
#define VC7_UPM_BASE_SPRITE          256UL
#define VC7_UPM_HANDLE_SPRITE        1UL
#define VC7_UPM_BASE_SPLIT           512UL
#define VC7_UPM_HANDLE_SPLIT         2UL
/* Line buffer memory of the scaler for one entry: 16 * width / 128 words for 32 bit pixels (Linux, vc4_plane.c), width = the
   smaller one of bitmap and monitor; rounded up to 64 words. The part below the line gets the words behind the part above */
#define VC7_LBM_WORDS(width)         ((((width) + 7UL) / 8UL + 63UL) & ~63UL)

void VC7_InitHVS(struct VC4Base *VC4Base);
volatile ULONG *VC7_GetStatAddr(struct VC4Base *VC4Base);
void VC7_UpdateScalingKernels(struct VC4Base *VC4Base);
void VC7_SetKernel(struct VC4Base *VC4Base, BOOL smooth, ULONG b, ULONG c);

void VC7_SetDAC(struct BoardInfo *bi asm("a0"), RGBFTYPE format asm("d7"));
void VC7_SetGC(struct BoardInfo *bi asm("a0"), struct ModeInfo *mode_info asm("a1"), BOOL border asm("d0"));
UWORD VC7_SetSwitch(__REGA0(struct BoardInfo *b), __REGD0(UWORD enabled));
void VC7_SetPanning(__REGA0(struct BoardInfo *b), __REGA1(UBYTE *addr), __REGD0(UWORD width), __REGD1(WORD x_offset), __REGD2(WORD y_offset), __REGD7(RGBFTYPE format));
void VC7_SetColorArray(__REGA0(struct BoardInfo *b), __REGD0(UWORD start), __REGD1(UWORD num));
UWORD VC7_SetDisplay(__REGA0(struct BoardInfo *b), __REGD0(UWORD enabled));
void VC7_WaitVerticalSync(__REGA0(struct BoardInfo *b), __REGD0(BOOL toggle));
void VC7_SetSplitPosition(__REGA0(struct BoardInfo *b), __REGD0(SHORT line));
ULONG VC7_GetVBeamPos(struct BoardInfo *b asm("a0"));
void VC7_SetSprite(__REGA0(struct BoardInfo *b), __REGD0(BOOL enable), __REGD7(RGBFTYPE format));
void VC7_SetSpritePosition(__REGA0(struct BoardInfo *b), __REGD0(WORD x), __REGD1(WORD y), __REGD7(RGBFTYPE format));
void VC7_SetSpriteImage(__REGA0(struct BoardInfo *b), __REGD7(RGBFTYPE format));
void VC7_SetSpriteColor(__REGA0(struct BoardInfo *b), __REGD0(UBYTE idx), __REGD1(UBYTE R), __REGD2(UBYTE G), __REGD3(UBYTE B), __REGD7(RGBFTYPE format));

#endif /* _VC7_H */
