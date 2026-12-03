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


void fn_80033FA8(s32 i)
{
    if (i != -1) {
        lbl_8021FCB0[i] = 0;
    }
}

void fn_80033FC8(u8* p)
{
    *(s32*)(p + 0xf4) = -1;
    fn_80032CB4(p);
}

s32 fn_80033FF0(s32 i)
{
    return lbl_8021FCB0[i - 1];
}

s32 memset();

void fn_80034008(void)
{
    s32 var_ctr;
    s32 var_r10;

    memset(gInputState, 0, 0x30);
    memset(lbl_802292F0, 0, 0x10);
    var_ctr = 4;
    var_r10 = 0;
    do {
        *(f32 *)((var_r10 + ((s8 *)lbl_80229310))) = 0.0f;
        *(f32 *)((var_r10 + ((s8 *)lbl_80229320))) = 0.0f;
        *(f32 *)((var_r10 + ((s8 *)lbl_80229330))) = 0.0f;
        *(s32 *)((var_r10 + ((s8 *)lbl_80229300))) = 0;
        *(s32 *)((var_r10 + ((s8 *)lbl_80229340))) = 0xFF;
        *(s32 *)((var_r10 + ((s8 *)lbl_80229350))) = 0;
        *(s32 *)((var_r10 + ((s8 *)lbl_80229360))) = 0;
        var_r10 += 4;
        var_ctr -= 1;
    } while (var_ctr != 0);
    *lbl_8040A3C4 = -1;
    lbl_8040A3C8 = -1;
}


/* .rodata +0x50: the pool of asm-only fn_800340E0. */
static const u32 unk_80192430[4] = { 0x3D4CCCCD, 0x3D088889, 0x3C888889, 0 };

void fn_80034A9C(s32 arg0, f32 farg0)
{
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r6;
    s32 temp_r6_2;

    temp_r0 = *(s32 *)((s8 *)lbl_8040A3C4 + arg0 * 4);
    if (temp_r0 != -1) {
        if (farg0 < 0.01f) {
            temp_r6 = temp_r0 * 4;
            temp_r0_2 = lbl_80229300[temp_r0];
            if ((temp_r0_2 != 0) && (temp_r0_2 != 4)) {
                lbl_80229300[temp_r0] = 4;
                lbl_80229310[temp_r0] = 0.0f;
                lbl_80229330[temp_r0] = 0.0f;
                lbl_80229320[temp_r0] = 0.0f;
                lbl_80229340[temp_r0] = 0xFF;
            }
        } else {
            temp_r6_2 = temp_r0 * 4;
            if ((s32)lbl_80229300[temp_r0] == 2) {
                lbl_80229330[temp_r0] = farg0;
                return;
            }
            lbl_80229300[temp_r0] = 1;
            lbl_80229310[temp_r0] = -1.0f;
            lbl_80229330[temp_r0] = farg0;
            lbl_80229320[temp_r0] = farg0;
            lbl_80229340[temp_r0] = 0;
        }
    }
}

s32 fn_80034B98(s32 i)
{
    if (lbl_8040A3C4[i] == -1) {
        return 0;
    }
    return 1;
}


s32 fn_80034BB8(s32 arg0, s32 arg1)
{
    s32 temp_r0;
    s32 var_r30;

    if (arg0 == 2) {
        var_r30 = 0;
        if ((fn_80034BB8(0, arg1) != 0) || (fn_80034BB8(1, arg1) != 0)) {
            var_r30 = 1;
        }
        return var_r30;
    }
    temp_r0 = lbl_8040A3C4[arg0];
    if (temp_r0 == -1) {
        return 0;
    }
    return gInputState[temp_r0].button & *(s32 *)(((s8 *)lbl_801B1CF8) + (arg1 * 4));
}


f32 fn_80034C5C(s32 arg0)
{
    f32 var_f1;
    s32 temp_r11;

    temp_r11 = lbl_8040A3C4[arg0];
    if (temp_r11 == -1) {
        return 0.0f;
    }
    var_f1 = ((f32)(f64)(s8)(u8)gInputState[temp_r11].stickX * 1.25f) / 65.0f;
    if (var_f1 > 1.0f) {
        var_f1 = 1.0f;
    }
    if (var_f1 < -1.0f) {
        var_f1 = -1.0f;
    }
    return var_f1;
}


f32 fn_80034D04(s32 arg0)
{
    f32 var_f1;
    s32 temp_r11;

    temp_r11 = lbl_8040A3C4[arg0];
    if (temp_r11 == -1) {
        return 0.0f;
    }
    var_f1 = ((f32)(f64)(s8)(u8)gInputState[temp_r11].stickY * 1.25f) / 65.0f;
    if (var_f1 > 1.0f) {
        var_f1 = 1.0f;
    }
    if (var_f1 < -1.0f) {
        var_f1 = -1.0f;
    }
    return var_f1;
}


f32 fn_80034DAC(s32 arg0)
{
    f32 var_f1;
    s32 temp_r11;

    temp_r11 = lbl_8040A3C4[arg0];
    if (temp_r11 == -1) {
        return 0.0f;
    }
    var_f1 = ((f32)(f64)(s8)(u8)gInputState[temp_r11].substickX * 1.25f) / 43.8f;
    if (var_f1 > 1.0f) {
        var_f1 = 1.0f;
    }
    if (var_f1 < -1.0f) {
        var_f1 = -1.0f;
    }
    return var_f1;
}


f32 fn_80034E54(s32 arg0)
{
    f32 var_f1;
    s32 temp_r11;

    temp_r11 = lbl_8040A3C4[arg0];
    if (temp_r11 == -1) {
        return 0.0f;
    }
    var_f1 = ((f32)(f64)(s8)(u8)gInputState[temp_r11].substickY * 1.25f) / 43.8f;
    if (var_f1 > 1.0f) {
        var_f1 = 1.0f;
    }
    if (var_f1 < -1.0f) {
        var_f1 = -1.0f;
    }
    return var_f1;
}


f32 fn_80034EFC(s32 arg0)
{
    s32 temp_r11;

    temp_r11 = lbl_8040A3C4[arg0];
    if (temp_r11 == -1) {
        return 0.0f;
    }
    return (f32)(f64)gInputState[temp_r11].triggerLeft / 255.0f;
}


f32 fn_80034F68(s32 arg0)
{
    s32 temp_r11;

    temp_r11 = lbl_8040A3C4[arg0];
    if (temp_r11 == -1) {
        return 0.0f;
    }
    return (f32)(f64)gInputState[temp_r11].triggerRight / 255.0f;
}


void fn_80034FD4(s32 arg0, f32 farg0, f32 farg1)
{
    s32 temp_r0;
    s32 temp_r11;
    s32 temp_r3;

    temp_r3 = arg0 * 4;
    temp_r11 = *(s32 *)((s8 *)lbl_8040A3C4 + temp_r3);
    if ((temp_r11 != -1) && ((s32)lbl_80407F30 != 0) &&
        ((s32) * (s32 *)((s8 *)&lbl_80407F34 + temp_r3) != 0)) {
        temp_r0 = temp_r11 * 4;
        *(s32 *)((((s8 *)lbl_80229300) + temp_r0)) = 1;
        *(f32 *)((((s8 *)lbl_80229310) + temp_r0)) = farg0;
        *(f32 *)((((s8 *)lbl_80229330) + temp_r0)) = farg1;
        *(f32 *)((((s8 *)lbl_80229320) + temp_r0)) = farg1;
        *(s32 *)((((s8 *)lbl_80229340) + temp_r0)) = 0xFF;
    }
}


void fn_80035050(s32 arg0)
{
    s32 temp_r0;
    s32 temp_r0_2;

    temp_r0 = *(s32 *)((s8 *)lbl_8040A3C4 + arg0 * 4);
    if (temp_r0 != -1) {
        temp_r0_2 = temp_r0 * 4;
        *(s32 *)((((s8 *)lbl_80229300) + temp_r0_2)) = 4;
        *(f32 *)((((s8 *)lbl_80229310) + temp_r0_2)) = 0.0f;
        *(f32 *)((((s8 *)lbl_80229330) + temp_r0_2)) = 0.0f;
        *(f32 *)((((s8 *)lbl_80229320) + temp_r0_2)) = 0.0f;
        *(s32 *)((((s8 *)lbl_80229340) + temp_r0_2)) = 0xFF;
    }
}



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

/* .bss: retail range, address order (tools/bss_promote.py) */
struct ngc_pad_s gInputState[0x30 / sizeof(struct ngc_pad_s)] __attribute__((section(".bss")));
s32 lbl_802292F0[0x10 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_80229300[0x10 / sizeof(s32)] __attribute__((section(".bss")));
f32 lbl_80229310[0x10 / sizeof(f32)] __attribute__((section(".bss")));
f32 lbl_80229320[0x10 / sizeof(f32)] __attribute__((section(".bss")));
f32 lbl_80229330[0x10 / sizeof(f32)] __attribute__((section(".bss")));
s32 lbl_80229340[0x10 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_80229350[0x10 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_80229360[0x10 / sizeof(s32)] __attribute__((section(".bss")));
