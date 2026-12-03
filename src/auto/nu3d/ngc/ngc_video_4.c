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
void fn_8003776C(void);



/* .rodata +0x4C: the nudlist_gen.h overflow check's strings. */
static const char nudlist_gen_file[] = "../nu2api.legogc/nu3d/nudlist_gen.h";
static const char nudlist_overflow[] = "Display list buffer overflow.";

void fn_80037A4C(void)
{
    f32 matrix[3][4];
    void *temp_r3;

    temp_r3 = NuCameraGetProjectionMtx();
    (*(f32 *)((s8 *)(lbl_80340404) + (0))) = (f32)(*(f32 *)((s8 *)(temp_r3) + (0)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0x10))) = (f32)(*(f32 *)((s8 *)(temp_r3) + (4)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0x20))) = (f32) - (*(f32 *)((s8 *)(temp_r3) + (8)));
    (*(f32 *)((s8 *)(lbl_80340404) + (4))) = (f32)(*(f32 *)((s8 *)(temp_r3) + (0x10)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0x14))) = (f32)(*(f32 *)((s8 *)(temp_r3) + (0x14)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0x24))) = (f32) - (*(f32 *)((s8 *)(temp_r3) + (0x18)));
    (*(f32 *)((s8 *)(lbl_80340404) + (8))) = (f32)(*(f32 *)((s8 *)(temp_r3) + (0x20)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0x18))) = (f32)(*(f32 *)((s8 *)(temp_r3) + (0x24)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0x28))) = (f32) - (*(f32 *)((s8 *)(temp_r3) + (0x28)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0xC))) = (f32)(*(f32 *)((s8 *)(temp_r3) + (0x30)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0x1C))) = (f32)(*(f32 *)((s8 *)(temp_r3) + (0x34)));
    (*(f32 *)((s8 *)(lbl_80340404) + (0x2C))) = (f32) - (*(f32 *)((s8 *)(temp_r3) + (0x38)));
    PSMTXInverse(lbl_80340404, lbl_80340528);
    PSMTXTranspose(lbl_80340528, lbl_80340558);
    (*(f32 *)((s8 *)(lbl_80340434) + (0))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (0)));
    (*(f32 *)((s8 *)(lbl_80340434) + (0x10))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (0x10)));
    (*(f32 *)((s8 *)(lbl_80340434) + (0x20))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (0x20)));
    (*(f32 *)((s8 *)(lbl_80340434) + (4))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (4)));
    (*(f32 *)((s8 *)(lbl_80340434) + (0x14))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (0x14)));
    (*(f32 *)((s8 *)(lbl_80340434) + (0x24))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (0x24)));
    (*(f32 *)((s8 *)(lbl_80340434) + (8))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (8)));
    (*(f32 *)((s8 *)(lbl_80340434) + (0x18))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (0x18)));
    (*(f32 *)((s8 *)(lbl_80340434) + (0x28))) = (f32)(*(f32 *)((s8 *)(lbl_80340404) + (0x28)));
    (*(f32 *)((s8 *)(lbl_80340434) + (0xC))) = (f32)0.0f;
    (*(f32 *)((s8 *)(lbl_80340434) + (0x1C))) = (f32)0.0f;
    (*(f32 *)((s8 *)(lbl_80340434) + (0x2C))) = (f32)0.0f;
}

void fn_80037B74(void)
{
    lbl_80407FAC = 1;
}


void fn_80037B80(s32 arg0) {
    fn_8003776C();
    if (((s32) lbl_80407FAC != 0) || (arg0 != (s32) lbl_80407FA8)) {
        GXSetProjectionv(arg0);
        lbl_80407FA8 = arg0;
        lbl_80407FAC = 0;
    }
}

s32 fn_80037BD8(f32 farg0, f32 farg1, f32 farg2, f32 fpad3, f32 farg4)
{
    s32 temp_r9;

    temp_r9 = (*lbl_8040ACF0 + 3) & 0xFFFFFFFC;
    *lbl_8040ACF0 = temp_r9 + 0x1C;
    (*(f32 *)((s8 *)(temp_r9) + (4))) = farg0;
    (*(f32 *)((s8 *)(temp_r9) + (0xC))) = farg1;
    (*(f32 *)((s8 *)(temp_r9) + (0))) = (f32)0.0f;
    (*(f32 *)((s8 *)(temp_r9) + (8))) = (f32)0.0f;
    (*(f32 *)((s8 *)(temp_r9) + (0x10))) = (f32)0.0f;
    (*(f32 *)((s8 *)(temp_r9) + (0x14))) = farg2;
    (*(f32 *)((s8 *)(temp_r9) + (0x18))) = farg4;
    return temp_r9;
}
