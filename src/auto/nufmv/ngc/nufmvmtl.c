#include "types.h"
#include "numath/VuMath.h"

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
extern s32 lbl_80408364;
extern s32 lbl_80408368;
extern AIDMACallback lbl_8040AE48;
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

void fn_80048528(s32 a)
{
    lbl_80408314 = a << 1;
}

void fn_80048534(void)
{
    lbl_8040831C = 0;
}

void fn_80048540(s32* p)
{
    lbl_8034C080[p[6]].a = 0;
    lbl_8034C080[p[6]].c = 0;
}


void fn_8004856C(void)
{
    if (lbl_80408310 == 1 || lbl_80408310 == 3) {
        lbl_801BA5C0[0] = 0;
        lbl_801BA5C0[2] = 0;
        lbl_801BA5C0[20] = 0;
        lbl_801BA5C0[18] = 0;
        if (lbl_8040A528 != 0) {
            AXSetVoiceMix(lbl_8040A528, lbl_801BA5C0);
        }
        if (lbl_8040A52C != 0) {
            AXSetVoiceMix(lbl_8040A52C, lbl_801BA5C0 + 18);
        }
    }
}

s32 (*fn_8000995C(s32 *, s32))();
inline s32 NuFmvNgc_Alloc(s32 size)
{
    s32 allocation;
    u32 next;

    allocation = (lbl_8040A564[0] + 0x1F) & 0xFFFFFFE0;
    next = allocation + size;
    lbl_8040A564[0] = next;
    if (next > lbl_8040A560) {
        fn_8000995C((s32 *)"../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0x6B)((s32 *)"NuFmvNgc_Alloc: Buffer not big enough\n");
    }
    return allocation;
}

/* Pool of asm-only fn_8004876C (retail .rodata 0x80194680..0x8019469C). */
static const char unk_80194680[] = "asend_null alloc error !\n";

void fn_800485EC(void)
{
    s32 buf;
    if (lbl_80408368 != 0) {
        buf = fn_8004ADE0(lbl_8040A554);
        if (lbl_80408364 != 0) {
            HVQM4PlayerExBufaSetFree(lbl_8040A554, lbl_80408364);
        }
        lbl_80408364 = buf;
        if (buf != 0 && HVQM4PlayerExControlCheckNormal(lbl_8040A554) != 0) {
            f32 vol = lbl_804082AC;
            if ((lbl_80408350 >= 4 && lbl_80408350 <= 6) || lbl_80408350 == 11) {
                vol = 0.0f;
            }
            if (vol < 1.0f) {
                s16 *samples = fn_8004ADAC(lbl_80408364);
                u32 count = fn_8004ADB4(lbl_80408364) >> 1;
                u32 i;
                for (i = 0; i < count; i++) {
                    samples[i] = (s16)(samples[i] * vol);
                }
            }
            DCFlushRange(fn_8004ADAC(lbl_80408364), fn_8004ADB4(lbl_80408364));
            AIInitDMA((s32)fn_8004ADAC(lbl_80408364), fn_8004ADB4(lbl_80408364));
            return;
        }
        if (lbl_80408368 != 0) {
            AIInitDMA(lbl_8040836C, lbl_80408370);
        }
    }
}



void fn_80048998(void)
{
    s32 error;
    s32 reentry;
    s32 frame;
    s32 player;
    s32 finished;
    s32 one;

    reentry = lbl_80408374;
    if (reentry == 0) {
        one = 1;
        lbl_80408374 = one;
        switch (lbl_8040834C) {
        case 0:
            lbl_8040A548 = reentry;
            break;
        case 1:
            if (fn_8004876C() != 0) {
                lbl_8040834C = 2;
            } else {
                goto stop;
            }
            break;
        case 2:
            if (HVQM4PlayerExCheckExecute(lbl_8040A554) == 0) {
                finished = 1;
            } else {
                if (HVQM4PlayerExViRetrace(lbl_8040A554) != 0) {
                    frame = fn_8004ACF0(lbl_8040A554);
                    if (frame != 0) {
                        fn_8004BE2C(fn_8004ACE0(frame), lbl_8040A544, lbl_8040A54C, lbl_8040A550);
                        HVQM4PlayerExBufvSetBusyFlag(frame, 0);
                        lbl_8040A548 = one;
                    }
                }
                finished = 0;
            }
            if (finished != 0) {
                lbl_8040834C = 3;
            }
            break;
        case 3:
            if ((s32) lbl_80408368 != 0) {
                AIInitDMA(lbl_8040836C, lbl_80408370);
                AIStartDMA();
                AIRegisterDMACallback(lbl_8040AE48);
                fn_80046068();
                AISetDSPSampleRate(0);
            }
            player = lbl_8040A554;
            lbl_8040A554 = reentry;
            HVQM4PlayerExClose(player, &error);
            OSDestroyHeap(lbl_8040A53C);
            lbl_80408350 = reentry;
            if ((s32) lbl_8040A558 != 0) {
stop:
                lbl_8040834C = reentry;
            } else {
                lbl_8040834C = one;
            }
            break;
        }
        lbl_80408374 = 0;
    }
}


void fn_80049A10(void)
{
}


s32 (*fn_80009970(s32 *, s32))();

void fn_80049A14(void) {
    s32 temp_r3;

    if ((s32) lbl_80408368 != 0) {
        temp_r3 = HVQM4PlayerExGetAudioSamples();
        if ((u32) (temp_r3 + 0xFFFF4456) <= 1U) {
            AISetDSPSampleRate(1);
            goto block_8;
        }
        if (temp_r3 == 0x7D1C) {
            AISetDSPSampleRate(0);
            goto block_8;
        }
        if (temp_r3 == 0) {
            fn_80009970((s32 *)"../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0xFD)((s32 *)"no sound data !\n");
            return;
        }
        fn_80009948((s32 *)"../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0x100)((s32 *)"audio samples/sec error ! %d\n", temp_r3);
block_8:
        lbl_80408364 = 0;
        lbl_8040AE48 = AIRegisterDMACallback(fn_800485EC);
        fn_800485EC();
        AIStartDMA();
    }
}

/* Pool of asm-only fn_80048B04, fn_8004901C, fn_80048E48 (retail .rodata 0x801946E8..0x80194B0C). */
static const u32 unk_801946E8[8] = { 0x43300000, 0, 0, 0xBF800000, 0x43300000, 0x80000000, 0x3F800000, 0x3F000000 };
static const char unk_80194708[] = "*** Clearing space for FMV ***\n";
static const char unk_80194728[] = "Transferred %u bytes from %x to ARAM at %x\n";
static const char unk_80194754[] = "Memory checksum = %u\n";
static const char unk_8019476C[] = "*** Restoring space after FMV ***\n";
static const char unk_80194790[] = "Transferred %u bytes to %x from ARAM at %x\n";
static const char unk_801947BC[] = "movies/ntsc/test.h4m";
static const u32 unk_801947D4[2] __attribute__((section(".rodata"))) = { 0x3F800000, 0 };
static const char unk_801947DC[] = "movies\\ntsc\\intro01.h4m";
static const char unk_801947F4[] = "movies\\ntsc\\intro02.h4m";
static const char unk_8019480C[] = "movies\\ntsc\\intro03.h4m";
static const char unk_80194824[] = "movies\\ntsc\\intro04.h4m";
static const char unk_8019483C[] = "movies\\ntsc\\intro05.h4m";
static const char unk_80194854[] = "movies\\ntsc\\intro06.h4m";
static const char unk_8019486C[] = "movies\\ntsc\\intro07.h4m";
static const char unk_80194884[] = "movies\\ntsc\\intro08.h4m";
static const char unk_8019489C[] = "movies\\ntsc\\intro09.h4m";
static const char unk_801948B4[] = "movies\\ntsc\\intro10.h4m";
static const char unk_801948CC[] = "movies\\ntsc\\intro11.h4m";
static const char unk_801948E4[] = "movies\\ntsc\\intro12.h4m";
static const char unk_801948FC[] = "movies\\ntsc\\intro13.h4m";
static const char unk_80194914[] = "movies\\ntsc\\intro14.h4m";
static const char unk_8019492C[] = "movies\\ntsc\\intro15.h4m";
static const char unk_80194944[] = "movies\\ntsc\\midtro09.h4m";
static const char unk_80194960[] = "movies\\ntsc\\outro01.h4m";
static const char unk_80194978[] = "movies\\ntsc\\outro02.h4m";
static const char unk_80194990[] = "movies\\ntsc\\outro03.h4m";
static const char unk_801949A8[] = "movies\\ntsc\\outro04.h4m";
static const char unk_801949C0[] = "movies\\ntsc\\outro05.h4m";
static const char unk_801949D8[] = "movies\\ntsc\\outro06.h4m";
static const char unk_801949F0[] = "movies\\ntsc\\outro07.h4m";
static const char unk_80194A08[] = "movies\\ntsc\\outro08.h4m";
static const char unk_80194A20[] = "movies\\ntsc\\outro09.h4m";
static const char unk_80194A38[] = "movies\\ntsc\\outro10.h4m";
static const char unk_80194A50[] = "movies\\ntsc\\outro11.h4m";
static const char unk_80194A68[] = "movies\\ntsc\\outro12.h4m";
static const char unk_80194A80[] = "movies\\ntsc\\outro13.h4m";
static const char unk_80194A98[] = "movies\\ntsc\\outro14.h4m";
static const char unk_80194AB0[] = "movies\\ntsc\\outro15.h4m";
static const char unk_80194AC8[] = "movies\\ntsc\\wardrobe.h4m";
static const char unk_80194AE4[] = "Failed to create movie mtl %s\n";
static const u32 unk_80194B04[2] __attribute__((section(".rodata"))) = { 0x3F800000, 0x3F19999A };

/* .bss: retail range, address order (tools/bss_promote.py) */
static u8 lbl_802B1260[0x100] __attribute__((section(".bss")));
static u8 lbl_802B1360[0x14] __attribute__((section(".bss")));
