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
    ULONG   low_lbm;    /* place of the lower plane in the line buffer */
};

/* The screen behind, when its mode has another size than the one of the front screen: shown as if it was alone */
struct Behind
{
    ULONG   id;         /* its resolution, 0 = nothing to do */
    ULONG   width;      /* of its mode */
    ULONG   height;
    ULONG   scale_x;    /* 16.16, bitmap pixels per display pixel */
    ULONG   scale_y;
    ULONG   x;          /* its picture on the display */
    ULONG   y;
    ULONG   dst_w;
    ULONG   dst_h;
    ULONG   src_h;      /* lines read from the bitmap */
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

/*
    Finds the mode of the screen behind. rtg.library 43 and later keep its ViewPort in BoardInfo while the display is
    split; the bitmap given to SetPanning() is enlarged to the size of the front mode, so its width says nothing.
    Call it only after SetSplitPosition() with a line: the BoardInfo of rtg.library 40.39 ends before these fields.
    When BoardInfo does not (yet) belong to the bitmap at addr, there is nothing to do.
*/
static inline ULONG split_behind(struct BoardInfo *b, struct VC4Base *VC4Base, UBYTE *addr, struct Behind *h)
{
    struct ViewPort *vp = b->backViewPort;
    struct BitMapExtra *extra = b->backExtra;
    struct LibResolution *res;
    struct ModeInfo *mode = NULL;
    ULONG id, factor_y, scale, scale_x, scale_y;

    h->id = 0;

    if (vp == NULL || extra == NULL || extra->RenderInfo.Memory != (APTR)addr ||
        vp->ColorMap == NULL || vp->ColorMap->cm_vp != vp)
        return 0;

    id = vp->ColorMap->VPModeID & ~0xfffUL;
    for (res = (struct LibResolution *)b->ResolutionsList.mlh_Head; res->Node.ln_Succ != NULL; res = (struct LibResolution *)res->Node.ln_Succ)
    {
        if (res->DisplayID == id)
        {
            for (int i = CHUNKY; i < MAXMODES && mode == NULL; i++)
                mode = res->Modes[i];
            break;
        }
    }

    if (mode == NULL || mode->Width < 16 || mode->Height < 16 || mode->Width > 4095 || mode->Height > 4095)
        return 0;

    /* The same picture size as the front screen: both share one scale */
    if (mode->Width == b->ModeInfo->Width && mode->Height == b->ModeInfo->Height &&
        ((mode->Flags ^ b->ModeInfo->Flags) & GMF_DOUBLESCAN) == 0)
        return 0;

    if (SPLIT_LBM_WORDS(mode->Width) + SPLIT_LBM_WORDS(b->ModeInfo->Width) + SPLIT_LBM_WORDS(MAXSPRITEWIDTH) > SPLIT_LBM_SIZE)
        return 0;

    /* The calculation of SetPanning() for a screen which is alone */
    factor_y = (mode->Flags & GMF_DOUBLESCAN) ? 0x20000 : 0x10000;
    scale_x = 0x10000UL * mode->Width / VC4Base->vc4_DispSize.width;
    scale_y = factor_y * mode->Height / VC4Base->vc4_DispSize.height;
    if (scale_x == 0 || scale_y == 0)
        return 0;

    scale = ((factor_y * mode->Height) / scale_x) > VC4Base->vc4_DispSize.height ? scale_y : scale_x;
    if (VC4Base->vc4_IntegerScaler && scale <= 0x10000)
        scale = 0x10000 / (0x10000 / scale);

    h->width = mode->Width;
    h->height = mode->Height;
    h->scale_x = scale;
    h->scale_y = (mode->Flags & GMF_DOUBLESCAN) ? scale >> 1 : scale;
    h->dst_w = (0x10000UL * mode->Width) / scale;
    h->dst_h = (factor_y * mode->Height) / scale;
    h->src_h = mode->Height;
    if (h->dst_w > VC4Base->vc4_DispSize.width || h->dst_h > VC4Base->vc4_DispSize.height)
        return 0;
    h->x = (VC4Base->vc4_DispSize.width - h->dst_w) >> 1;
    h->y = (VC4Base->vc4_DispSize.height - h->dst_h) >> 1;
    h->id = id | 1;

    return h->id;
}

/*
    The front screen starts at the display line end, its left edge is front_x: leaves of the screen behind what is above it.
    The filter needs two lines of the bitmap: when less is left, a few display lines more stay, under the plane of the front
    screen, which is drawn later. When there is nothing left, or they would show beside a narrower front screen, the plane is
    moved off the display like a hidden pointer.
*/
static inline void split_cover(struct Behind *h, ULONG end, ULONG front_x)
{
    ULONG lines = end > h->y ? end - h->y : 0;

    if (lines * h->scale_y <= 0x10000UL)
    {
        if (lines == 0 || front_x > h->x)
        {
            h->x = (ULONG)-1;
            h->y = (ULONG)-1;
        }
        lines = 0x10000UL / h->scale_y + 1;
    }
    if (lines >= h->dst_h)
        return;

    h->dst_h = lines;
    h->src_h = (lines * h->scale_y + 0xffffUL) >> 16;
}

#endif // SRC_SPLIT_H_
