#include "types.h"

extern u8 lbl_802B10C0[];
extern s32 OSSendMessage(void* q, s32 m, s32 f);

struct nufmv_ent_s {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
};

extern struct nufmv_ent_s lbl_8034C080[];

extern s32 lbl_8040831C;

extern s32 lbl_80408314;
s32 OSInitMessageQueue(s32 *, s32 *, s32);
extern s32 lbl_802B10E0[];
extern s32 lbl_8036E580[];
extern s32 lbl_8037E580[];
extern volatile s32 lbl_80408310;
extern s32 *lbl_8040A500;
extern s32 *lbl_8040A504;
extern s32 lbl_8040A51C;
extern s32 lbl_8040A520;
extern s32 lbl_8040AE44;
typedef void (*AIDMACallback)(void);
extern AIDMACallback AIRegisterDMACallback(AIDMACallback callback);
s32 AISetDSPSampleRate(s32);
s32 AIStartDMA();
s32 HVQM4PlayerExGetAudioSamples();
void fn_800485EC(void);
extern s32 lbl_80194624[];
extern s32 lbl_801946B0[];
extern s32 lbl_801946C4[];
extern s32 lbl_80408364;
extern s32 lbl_80408368;
extern AIDMACallback lbl_8040AE48;
extern s32 lbl_80194658[];
extern u32 lbl_8040A560;
extern u32 lbl_8040A564[1];
extern void AXSetVoiceMix(s32 voice, void* mix);
extern s16 lbl_801BA5C0[36];
extern s32 lbl_8040A528;
extern s32 lbl_8040A52C;
extern f32 lbl_804082F8;
extern s32 lbl_80408304;
s32 AIInitDMA(s32, s32);
s32 AISetDSPSampleRate(s32);
s32 AIStartDMA();
s32 HVQM4PlayerExBufvSetBusyFlag(s32, s32);
s32 HVQM4PlayerExCheckExecute(s32);
s32 HVQM4PlayerExClose(s32, s32 *);
s32 HVQM4PlayerExViRetrace(s32);
s32 OSDestroyHeap(s32);
s32 fn_80046068();
s32 fn_8004876C();
s32 fn_8004ACE0(s32);
s32 fn_8004ACF0(s32);
s32 fn_8004BE2C(s32, s32, s32, s32);
extern s32 lbl_8040834C;
extern s32 lbl_80408350;
extern s32 lbl_8040836C;
extern s32 lbl_80408370;
extern s32 lbl_80408374;
extern s32 lbl_8040A53C;
extern s32 lbl_8040A544;
extern s32 lbl_8040A548;
extern s32 lbl_8040A54C;
extern s32 lbl_8040A550;
extern s32 lbl_8040A554;
extern s32 lbl_8040A558;
extern s32 lbl_80408368;
extern s32 lbl_8040A554;
extern s32 lbl_80408364;
extern s32 lbl_80408350;
extern f32 lbl_804082AC;
extern s32 lbl_8040836C;
extern s32 fn_8004ADE0(s32);
extern void HVQM4PlayerExBufaSetFree(s32, s32);
extern s32 HVQM4PlayerExControlCheckNormal(s32);
extern s16 *fn_8004ADAC(s32);
extern u32 fn_8004ADB4(s32);
extern void DCFlushRange(void *, u32);


void fn_80048348(s32* buffer)
{
    s32 next;

    OSInitMessageQueue(lbl_802B10C0, lbl_802B10E0, 8);
    lbl_8040A500 = lbl_8036E580;
    lbl_8040A504 = lbl_8037E580;
    lbl_8040A51C = *buffer;
    next = *buffer + 0x10000;
    *buffer = next;
    lbl_8040A520 = next;
    *buffer += 0x10000;
    lbl_80408310 = 0;
    lbl_8040AE44 = 0;
}

s32 (*fn_80009948(s32 *, s32))();
s32 (*fn_80009970(s32 *, s32))();

s32 (*fn_8000995C(s32 *, s32))();




void fn_800483D0(s32 movie, s32 volume, s32 loop, s32 option)
{
    if (movie >= 0) {
        lbl_80408304 = movie;
        lbl_80408314 = (s32)((f32)volume * lbl_804082F8);
        if (option != 0) {
            if (loop != 0) {
                OSSendMessage(lbl_802B10C0, 4, 1);
            } else {
                OSSendMessage(lbl_802B10C0, 2, 1);
            }
        } else if (loop != 0) {
            OSSendMessage(lbl_802B10C0, 3, 1);
        } else {
            OSSendMessage(lbl_802B10C0, 1, 1);
        }
    }
}

void fn_80048498(void)
{
    OSSendMessage(lbl_802B10C0, 6, 1);
}

void fn_800484C8(void)
{
    OSSendMessage(lbl_802B10C0, 5, 1);
}

void fn_800484F8(void)
{
    OSSendMessage(lbl_802B10C0, 7, 1);
}

/* .bss: retail range, address order (tools/bss_promote.py) */
s32 lbl_802B10E0[0x20 / sizeof(s32)] __attribute__((section(".bss")));
