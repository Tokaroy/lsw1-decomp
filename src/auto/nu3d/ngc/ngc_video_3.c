#include "types.h"
#include "numath/VuMath.h"

struct ngc_video_color_s { u8 r, g, b, a; };

extern void fn_80032CB4(u8* p);

extern u8 lbl_8040A404[4];

extern s32 lbl_8040A3C4[2];

extern s32 lbl_80407F94;
extern s32 lbl_80407F5C;

extern s32 lbl_8021FCB0[];

extern s32 lbl_8040A418;
extern s32 lbl_8040A414;

extern s32 lbl_80407FAC;

extern f32 lbl_8040A3FC;
extern f32 lbl_8040A400;

extern s32 lbl_8040A3D8;

extern u16 lbl_803404DA[];

extern u16 lbl_803404D8[];

extern f32 lbl_80407F78;

extern s32 lbl_80407F6C;

extern s32 lbl_8040A3F0;

extern s32 lbl_8040A3E8;

s32 GXReadDrawSync();
s32 fn_800165B4(s32, s32);
s32 fn_80016660(s32, s32, s32 *);
s32 fn_800166C4(s32, s32);
extern s32 lbl_8040AD9C;
s32 GXSetProjectionv(s32);
extern s32 lbl_80407FA8;
extern s32 lbl_80407FAC;
extern s32 GXEurgb60Hz480IntDf[];
extern s32 GXMpal480IntDf[];
extern s32 GXNtsc480IntDf[];
extern s32 GXPal264Int[];
extern s32 GXPal528IntDf[];
extern s32 lbl_8040A3CC;
s32 fn_800165B4(s32, s32);
s32 fn_80016660(s32, s32, s32 *);
s32 fn_800166C4(s32, s32);
void GXInitTexObj(void *, void *, u16, u16, s32, s32, s32, u8);
extern s32 lbl_8040A3DC;
extern s32 lbl_8040A3E0;
extern s32 lbl_8040A3E4;
struct ngc_pad_s {
    u16 button;
    s8 stickX, stickY, substickX, substickY;
    u8 triggerLeft, triggerRight, analogA, analogB;
    s8 err;
    u8 pad;
};
extern struct ngc_pad_s gInputState[];
extern s32 lbl_802292F0[];
extern s32 lbl_80229300[];
extern f32 lbl_80229310[];
extern f32 lbl_80229320[];
extern f32 lbl_80229330[];
extern s32 lbl_80229340[];
extern s32 lbl_80229350[];
extern s32 lbl_80229360[];
extern s32 lbl_8040A3C8;
void GXCallDisplayList(s32, s32);
void GXLoadPosMtxImm(s32 *, s32);
void GXLoadTexMtxImm(s32 *, s32, s32);
void GXSetCurrentMtx(s32);
void GXSetProjection(s32 *, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetVtxDesc(s32, s32);
void PSMTXIdentity(s32 *);
void fn_80030A34();
void fn_80030A54();
extern s32 lbl_80229370[];
extern s32 lbl_802293B0[];
extern void *lbl_8040ADB0;
void GXCopyTex(s32, s32);
void GXPixModeSync();
void GXSetDrawSync(u16);
void GXSetTexCopyDst(u16, u16, s32, u8);
void GXSetTexCopySrc(u16, u16, u16, u16);
void NuCameraClipTestExtents();
s32 fn_800165F8(s32, s32);
void fn_80035A24();
void fn_80035C10();
void fn_80038210();
struct ngc_video_mode_s {
    u32 viTVmode;

    u16 fbWidth, efbHeight, xfbHeight, viXOrigin, viYOrigin, viWidth, viHeight;

    u32 xFBmode;
    u8 fieldRendering, aa;
    u8 samplePattern[12][2];
    u8 vfilter[7];
};
extern struct ngc_video_mode_s lbl_803404D4;
extern s32 lbl_80407F7C;
extern f32 lbl_80407F84;
extern f32 lbl_80407F88;
extern s32 lbl_801B1CF8[];
extern s32 *lbl_8040ACF0;
extern s32 lbl_80407F30;
extern s32 lbl_80407F34;
void C_MTXOrtho(s32 *, f32, f32, f32, f32, f32, f32);
void PSMTXIdentity(s32 *);
extern f32 lbl_80407FA0;
extern f32 lbl_80407FA4;
void C_MTXOrtho(s32 *, f32, f32, f32, f32, f32, f32);
void C_MTXOrtho(s32 *, f32, f32, f32, f32, f32, f32);
extern s32 *lbl_8040A408;
extern u16 lbl_8040A40C;
union ngc_video_cursor_u {
    u8 *byte;
    u16 *half;
    u32 *word;
    f32 *real;
};
extern union ngc_video_cursor_u *lbl_8040A410;
void GXInitTexObj(void *, void *, u16, u16, s32, s32, s32, u8);
extern s32 lbl_8040A3D4;
void DCFlushRange(void *, u32);
void GXCopyDisp(s32, s32);
void GXSetColorUpdate(s32);
void GXSetDrawSyncCallback(s32 *);
void GXSetZMode(s32, s32, s32);
void VIFlush();
void VISetBlack(s32);
void VISetNextFrameBuffer(s32);
void VIWaitForRetrace();
void fn_800369C0(s32, s32);
void fn_80038210();
void fn_80047384();
void fn_8004856C();
void fn_80048998();
extern s32 lbl_80407B00;
extern s32 lbl_80407F60;
extern s32 lbl_80407F64;
extern s32 lbl_80407F68;
extern s32 lbl_80407F74;
extern s32 lbl_80407F90;
extern s32 lbl_80407F98;
extern s32 lbl_80407F9C;
extern f32 lbl_804082B0;
extern s32 lbl_80408350;
extern s32 lbl_8040A3EC;
extern s32 lbl_8040ADEC;
void *NuCameraGetProjectionMtx();
s32 PSMTXInverse(s32 *, s32 *);
s32 PSMTXTranspose(s32 *, s32 *);
extern s32 lbl_80340404[];
extern s32 lbl_80340434[];
extern s32 lbl_80340528[];
extern s32 lbl_80340558[];
void GXBegin(s32, s32, u16);
void GXLoadPosMtxImm(s32 *, s32);
void GXSetAlphaCompare(s32, s32, s32, s32, s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetChanMatColor(s32, struct ngc_video_color_s);
void GXSetNumTevStages(u8);
void GXSetNumTexGens(u8);
void GXSetProjection(s32 *, s32);
void GXSetTevOp(s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetVtxDesc(s32, s32);
void GXSetZCompLoc(s32);
void GXSetZMode(s32, s32, s32);
extern s32 lbl_80340464[];
extern s32 lbl_80340494[];
void GXBegin(s32, s32, u16);
void GXLoadPosMtxImm(s32 *, s32);
void GXSetAlphaCompare(s32, s32, s32, s32, s32);
void GXSetAlphaUpdate(s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetChanMatColor(s32, struct ngc_video_color_s);
void GXSetColorUpdate(s32);
void GXSetNumTevStages(u8);
void GXSetNumTexGens(u8);
void GXSetProjection(s32 *, s32);
void GXSetTevOp(s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetVtxDesc(s32, s32);
void GXSetZCompLoc(s32);
void GXSetZMode(s32, s32, s32);
void C_MTXOrtho(s32 *, f32, f32, f32, f32, f32, f32);
void GXInvalidateTexAll(void);
void GXInvalidateVtxCache(void);
void GXSetDispCopyDst(u16, u16);
void GXSetDispCopySrc(u16, u16, u16, u16);
u32 GXSetDispCopyYScale(f32);
void GXSetDrawSync(u16);
void GXSetNumChans(u8);
void GXSetPixelFmt(s32, s32);
void GXSetScissor(u32, u32, u32, u32);
void GXSetViewport(f32, f32, f32, f32, f32, f32);
void GXSetViewportJitter(f32, f32, f32, f32, f32, f32, u32);
u32 VIGetNextField(void);
void fn_800350B8(s32 *, s32 *, s32 *);
extern s32 lbl_80407F8C;
extern u16 lbl_80407F8E;
extern s32 lbl_80408E68;
extern f32 lbl_8040A3D0;
extern s32 lbl_8040A3F4;
extern s32 lbl_8040A3F8;
extern s32 lbl_8040ADAC;
extern s32 lbl_8040ADF4;
u32 GXGetTexBufferSize(u16, u16, s32, u8, u8);
void GXSetCopyClear(struct ngc_video_color_s, u32);
void GXSetDispCopyGamma(s32);
s32 NuMemAlloc(s32, s32 *, s32);
s32 OSGetCurrentThread();
void VIFlush();
u32 VIGetTvFormat(void);
void VISetBlack(s32);
void VISetPostRetraceCallback(s32 *);
void VIWaitForRetrace();
void fn_800350B8(s32 *, s32 *, s32 *);
extern s32 lbl_80407F70;
void C_MTXOrtho(s32 *, f32, f32, f32, f32, f32, f32);
void GXAdjustForOverscan(void *, void *, u16, u16);
void GXCopyDisp(s32, s32);
void GXSetCopyFilter(u8, void *, s32, void *);
void GXSetDispCopyDst(u16, u16);
u32 GXSetDispCopyYScale(f32);
void GXSetDither(s32);
void GXSetFieldMode(u8, s32);
void GXSetPixelFmt(s32, s32);
void GXSetViewport(f32, f32, f32, f32, f32, f32);
void GXSetViewportJitter(f32, f32, f32, f32, f32, f32, u32);
s32 NuMemAlloc(s32, s32 *, s32);
void PSMTXIdentity(s32 *);
void VIConfigure(s32 *);
void VIFlush();
u32 VIGetNextField(void);
void VISetNextFrameBuffer(s32);
void VIWaitForRetrace();
extern s32 lbl_8040ADF0;
void fn_800372E8(s32 a);
void fn_800372F0(s32 arg0);
void fn_80037B74(void);

s32 memset();



s32 memset(s32, s32, s32);

void GXFlush();

s32 memset(s32, s32, s32);

void GXFlush(void);

void GXClearVtxDesc();

void GXClearVtxDesc(void);

void GXFlush();

#define fn_800165B4 ((void (*)(s32, s32))fn_800165B4)
#define fn_80016660 ((void (*)(s32, s32, s32 *))fn_80016660)
#define fn_800166C4 ((void (*)(s32, s32))fn_800166C4)
#undef fn_800165B4
#undef fn_80016660
#undef fn_800166C4

void GXClearVtxDesc();
u32 fn_80037200(void);
u32 fn_8003720C(void);



/* .rodata +0x4C: the nudlist_gen.h overflow check's strings. */
static const char nudlist_gen_file[] = "../nu2api.legogc/nu3d/nudlist_gen.h";
static const char nudlist_overflow[] = "Display list buffer overflow.";

void fn_800376AC(void)
{
    f32 temp_f31;

    temp_f31 = (f32)fn_8003720C() / lbl_80407FA4;
    C_MTXOrtho(lbl_80229370, 0.0f, temp_f31, 0.0f, (f32)fn_80037200() / lbl_80407FA0, 0.0f, 16777215.0f);
    PSMTXIdentity(lbl_802293B0);
    lbl_8040A414 = 0;
    lbl_8040A418 = 0;
}

void fn_8003776C(void)
{
    s32 z = 0;
    lbl_8040A414 = z;
    lbl_8040A418 = z;
}

void fn_8003777C(f32 a, f32 b)
{
    lbl_8040A3FC = a;
    lbl_8040A400 = b;
}

void fn_80037788(u32 v)
{
    u8* b = lbl_8040A404;
    b[0] = v;
    b[1] = v >> 8;
    b[2] = v >> 16;
    b[3] = v >> 24;
}


void fn_800377AC(f32 x, f32 y, f32 z)
{
    *lbl_8040A410->real++ = x;
    *lbl_8040A410->real++ = y;
    *lbl_8040A410->real++ = -z;
    if (*lbl_8040A408 & 4) {
        *lbl_8040A410->word++ = *(u32 *)lbl_8040A404;
    }
    if (*lbl_8040A408 & 2) {
        *lbl_8040A410->real++ = lbl_8040A3FC;
        *lbl_8040A410->real++ = lbl_8040A400;
    }
    lbl_8040A40C++;
}


void fn_80037864(void)
{
    s32 temp_r0_2;
    s8 *temp_r11;
    s8 *temp_r9;
    u32 temp_r0;
    u32 var_r10;
    void *temp_r7;

    var_r10 = 0U;
    temp_r7 = (*(void **)((s8 *)(lbl_8040A408) + (4)));
    (*(u16 *)((s8 *)(temp_r7) + (2))) = (u16)lbl_8040A40C;
    temp_r11 = lbl_8040A410->byte;
    temp_r0 = ((s32)(temp_r11 + 0x1F) & 0xFFFFFFE0) - (u32)temp_r11;
    if (var_r10 < temp_r0) {
        do {
            var_r10 += 1;
            *lbl_8040A410->byte++ = 0;
        } while (var_r10 < temp_r0);
    }
    temp_r0_2 = lbl_8040A410->byte - (u8 *)temp_r7;
    {
        s8 *lbl_8040A408_p = (s8 *)lbl_8040A408;
        (*(s32 *)(lbl_8040A408_p + (8))) = temp_r0_2;
        DCFlushRange((*(void **)(lbl_8040A408_p + (4))), temp_r0_2);
    }
}


void fn_800378F4(f32 farg0)
{
    f32 temp_f31;

    lbl_80407FA0 = farg0;
    temp_f31 = (f32)fn_8003720C() / lbl_80407FA4;
    C_MTXOrtho(lbl_80229370, 0.0f, temp_f31, 0.0f, (f32)fn_80037200() / lbl_80407FA0, 0.0f, 16777215.0f);
}


void fn_800379A0(f32 farg0)
{
    f32 temp_f31;

    lbl_80407FA4 = farg0;
    temp_f31 = (f32)fn_8003720C() / lbl_80407FA4;
    C_MTXOrtho(lbl_80229370, 0.0f, temp_f31, 0.0f, (f32)fn_80037200() / lbl_80407FA0, 0.0f, 16777215.0f);
}
