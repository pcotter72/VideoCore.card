#ifndef SRC_SPLIT_H_
#define SRC_SPLIT_H_

/*
    Split screen for rtg.library (BIF_VGASCREENSPLIT), VC4 and VC6: above the line the screen given to SetPanning(),
    from the line on the front screen, which starts at the beginning of the video memory (MemoryBase).
    Each part is a plane of its own in the display list, both with the scale of the whole screen.
*/

/* A scaled plane needs 16 bytes of line buffer per pixel, counted here in words of 2 pixels (VC4). The VC6 needs only half
   of that. Linux rounds up to 32 words on the VC4 and to 64 on the VC6. The size is the one the Linux driver uses for the VC4, the VC6 has more. */
#define SPLIT_LBM_WORDS(w)  ((8UL * (w) + 63UL) & ~63UL)
#define SPLIT_LBM_SIZE      (48UL * 1024UL)

/* Two planes, the sprite, the end word and the palette of the sprite: at most 59 words */
#define SPLIT_DL_WORDS      60

struct Split
{
    ULONG   up_dst;     /* lines on the display and lines read from the bitmap: above the line, below it */
    ULONG   up_src;
    ULONG   low_dst;
    ULONG   low_src;
};

/* The line, 0 = the current mode is not split there */
static inline ULONG split_line(struct BoardInfo *b, WORD line)
{
    return (b->ModeInfo != NULL && line > 0 && line < (LONG)b->ModeInfo->Height) ? (ULONG)line : 0;
}

/* Line buffer memory for two scaled planes and the sprite? */
static inline BOOL split_fits(struct BoardInfo *b)
{
    return 2UL * SPLIT_LBM_WORDS(b->ModeInfo->Width) + SPLIT_LBM_WORDS(MAXSPRITEWIDTH) <= SPLIT_LBM_SIZE;
}

/*
    Lines of both parts. h = lines of the screen, dst_h = lines of its picture on the display, scale = 16.16.
    The line is rounded down to a whole display line: rounded up, the last one above it would show a part of a line of
    the screen behind which is already covered. The part below may read one line more than is left of the front screen
    on the display; the bitmap has it. Returns FALSE when nothing can be shown below the line: the filter needs two lines.
*/
static inline BOOL split_lines(struct Split *s, ULONG line, ULONG h, ULONG dst_h, ULONG scale, BOOL unity)
{
    if (unity)
    {
        s->up_dst = s->up_src = line;
        s->low_dst = s->low_src = h - line;
        return TRUE;
    }

    s->up_dst = (line << 16) / scale;
    s->up_src = (s->up_dst * scale + 0xffffUL) >> 16;
    if (s->up_src < 2)
    {
        s->up_dst = 0x10000UL / scale + 1;
        s->up_src = (s->up_dst * scale + 0xffffUL) >> 16;
    }
    if (s->up_dst >= dst_h)
        return FALSE;

    s->low_dst = dst_h - s->up_dst;
    s->low_src = (s->low_dst * scale + 0xffffUL) >> 16;

    return s->low_src >= 2;
}

#endif // SRC_SPLIT_H_
