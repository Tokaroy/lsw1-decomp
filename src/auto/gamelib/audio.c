#include "types.h"
#include "numath/VuMath.h"
#include "nu3dx/nu3dx.h"

/* Defined below fn_80066524, which retail .text order puts first. */
void fn_80066494(struct nuvec_s *pos, s32 id);
void fn_80068CB8(s32 index, s32 i);
void fn_80068DE0(s32 index, s32 i);
s32 fn_8006648C(const char *name);

extern s16 lbl_801BB44C[];
extern s16 lbl_801BB452[];
extern s16 lbl_801BB456[];
extern f32 lbl_801BB460[];
extern s32 lbl_80408488;
extern s32 lbl_8040848C;
extern s32 lbl_80408490;
extern s32 lbl_804085C0;
extern f32 lbl_8040870C;














extern s32 fn_800076E4(const char*, const char*, s32);


extern s32 lbl_804086EC, lbl_804086E8, lbl_80408298;
extern void fn_80044BF4(s32);


extern s32 lbl_804086DC;
extern f32 lbl_804086FC;
extern void fn_80044C30(s32, s32);


extern void fn_80044BB8(s32);


/* 0x40-byte sound table entry: `next` chains a name-hash bucket (PauseMenu_HandleEntry1). */
struct AudioNameEntry {
    const char *name;
    signed int bankBit : 15;
    unsigned int flag16 : 1;
    unsigned int flag16_a : 1;
    unsigned int flag17 : 1;
    unsigned int flag18 : 1;
    unsigned int flag19 : 1;
    unsigned int flag20 : 1;
    unsigned int flag21 : 1;
    unsigned int flagRest : 10;
    s32 freq;
    u8 unkC;
    u8 padD[3];
    s16 next;
    s16 unk12;
    s16 linked;
    s16 unk16;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    s32 unk30;
    f32 unk34;
    f32 unk38;
    u8 pad3C[4];
};
extern struct AudioNameEntry lbl_803B6E04[];
extern char lbl_8019854C[], lbl_8019857C[];
extern void (*fn_80009970(char*, s32))();


extern s32 fn_80044C78(s32);


extern s32 fn_8006E37C(s32);
extern s32 fn_8006E394(s32, s32);


s32 fn_8000759C(s32 *, s32, s32);
extern s32 lbl_803D45B8[];


s32 fn_80044F04();
s32 fn_80044F24(s32);
extern s32 lbl_804086E8;


extern s32 lbl_80408298;
extern s32 lbl_804086E8;
extern s32 lbl_804086EC;


extern s32 lbl_80408298;
extern s32 lbl_804086E8;
extern s32 lbl_804086EC;


f32 NuFParGetFloat();
extern f32 lbl_804086E4;


extern s32 lbl_803D45B8[];
extern s32 lbl_803D461C[];


extern f32 lbl_801986F0[];
extern f32 lbl_801BB460[];




void *memset(void *, s32, u32);


extern u32 lbl_803C3B24[];
extern s16 *lbl_8040AEEC;


extern void fn_8006B328(s32 id, void *pos, f32 a, f32 b);
extern f32 lbl_801986C8[];
extern f32 lbl_801986D4[];


extern f32 lbl_801986CC[];


extern f32 lbl_801986D0[];



extern f32 lbl_801986D8[];


extern void fn_80021738(struct nuhspecial_s *, struct nugscn_s *, s32);
extern s32 fn_800130F4(struct nuhspecial_s *);
extern s32 fn_800135B0(struct nuhspecial_s *);


extern s32 fn_8002171C(struct nugscn_s *);
extern char *NuSpecialGetInstAnim(struct nuhspecial_s *);


extern s32 lbl_80399D8C[8];
extern s32 lbl_80399D60[8];
extern s32 lbl_80399D40[8];



struct AudioSceneObject {
    s32 id;
    u8 pad4[0x2d0 - 4];
    s8 group;
    u8 pad2D1[3];
};

struct AudioPath {
    s32 id;
    f32 unk04;
    s32 unk08;
    s32 unk0C;
    f32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 pointCount;
    s32 unk24;
    s32 unk28;
    struct nuvec_s unk2C[8];
    f32 unk8C[8];
    struct nuvec_s unkAC[8];
    s32 unk10C[8];
    s32 unk12C;
    s32 unk130;
    f32 unk134;
    f32 unk138;
    char slotNames[8][16];
    s32 tags[8];
    s32 unk1DC[8];
    s32 unk1FC[8];
    struct nuivec_s offsets[8];
    s16 unk27C[8];
    s16 unk28C[8];
    f32 unk29C;
    char pointNames[8][16];
    s32 pointModes[8];
    s32 pointTypes[8];
    f32 pointTimes[8];
    struct nuvec_s points[8];
    struct nuvec_s unk3E0;
};

struct AudioAnimState {
    struct numtx_s matrix;
    f32 tfactor;
    f32 unk44;
    f32 unk48;
    f32 time;
    u32 playing : 1;
    u32 backwards : 1;
    u32 repeating : 1;
    u32 oscillate : 1;
    u32 unkBit4 : 1;
    u32 padFlags : 27;
    u8 pad54[8];
    u8 animIdx;
    u8 pad5D[3];
};

struct AudioPathSlot {
    struct numtx_s matrix;
    s16 id;
    u8 pad42[2];
    u32 flag0 : 1;
    u32 visible : 1;
    u32 flagRest : 30;
    struct AudioAnimState *animation;
    u8 pad4C[4];
};

extern struct AudioSceneObject lbl_8038E840[64];
extern struct AudioPath lbl_8039B1AC[64];
extern struct AudioPathSlot lbl_80399DAC[64];


extern s32 lbl_8040846C;
extern s32 lbl_8040AECC;



struct AudioInstEntry {
    u8 pad0[0xb4];
    const char *name;
    u8 padB8[0xd0 - 0xb8];
};

struct AudioInstList {
    u8 pad0[0x6c];
    s32 count;
    struct AudioInstEntry *entries;
};

struct AudioInstOwner {
    u8 pad0[0x1a0];
    struct AudioInstList *list;
};


extern char *strcpy(char *, const char *);



extern s32 lbl_804086E0;

struct AudioTrackEntry {
    s32 id;
    s32 fields[4];
};


struct AudioIndexRange {
    s16 start;
    s16 count;
    u16 cur;
    u8 pad6[2];
};
extern struct AudioIndexRange lbl_803C3604[];


extern s16 lbl_803C3924[];



extern s16 lbl_801BB458[];


struct AudioVoice {
    struct nuvec_s pos;
    s32 unkC;
    s32 id;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[2];
    f32 unk20;
    u8 unk24[0x10];
    s32 unk34;
    s32 unk38;
    f32 unk3C;
    s16 unk40;
    s16 unk42;
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    u8 pad4E[3];
    s8 group;
    u8 pad52[2];
};

extern struct AudioVoice lbl_803AC5B8[512];
extern s32 lbl_8038E820[8];
extern s32 lbl_803B6DD8[8];
extern s32 lbl_804085E4;


#include "nucore/nufpar.h"

struct AudioRequestEntry {
    s32 fields[5];
};
struct numem_req_s;

extern s32 fn_80006398(struct nufpar_s *);
extern s32 NuWaterRender(struct nufpar_s *);
extern void NuMemAllocFn(struct numem_req_s *);
extern s32 NuRndrWaterRip(struct AudioRequestEntry *);
extern void NuSoundSetRequestTable(s32, s32);
extern void fn_80044D4C(void);
extern struct nufpcom_s lbl_801BB42C[];
extern struct AudioRequestEntry lbl_803D0724[];
extern s32 lbl_804086C8;



extern void fn_80044B7C(s32);
extern void fn_80044D20(void);
extern void fn_80044D8C(void);
extern f32 lbl_801986EC[];

struct AudioStreamInit {
    s16 values[9];
    s8 pending[2];
    u8 pad14[4];
    f32 fade;
};



extern s32 lbl_8040AEDC;



extern void NuVecSub(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
extern struct nuvec_s lbl_803AADAC;
extern s32 lbl_8040AED8;


extern struct nuvec_s lbl_803B6DF8;
extern s32 lbl_8040AEE8;


struct AudioEntry2EC {
    u8 pad0[0x102];
    s16 unk102;
    u8 pad104[0x2EC - 0x104];
};

extern void fn_80064424(struct AudioEntry2EC *, s16);
extern void **lbl_804083FC;
extern struct AudioEntry2EC *lbl_80408404;

struct AudioEmitter {
    u8 pad0[0x11];
    s8 group;
    s16 unk12;
    s16 unk14;
    u8 pad16[6];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    u8 pad28[0x7c];
    f32 unkA4;
    u8 padA8[0x200];
    s32 unk2A8;
    u8 pad2AC[0x15C];
    s16 unk408;
};


extern f32 NuFsqrt(f32);
extern s32 fn_80027688(void *, void *);

struct AudioCam7114 {
    u8 pad0[0x30];
    struct nuvec_s pos;
};

extern struct AudioCam7114 lbl_80313268;
extern s32 lbl_8040AED0;
extern s32 lbl_8040AED4;

struct AudioScene7114 {
    u8 pad0[0x14];
    void **objs;
};

static inline s32 audio_in_range(struct nuvec_s *pos, f32 maxDist)
{
    f32 dx = pos->x - lbl_80313268.pos.x;
    f32 dy = pos->y - lbl_80313268.pos.y;
    f32 dz = pos->z - lbl_80313268.pos.z;
    if (NuFsqrt(dx * dx + dy * dy + dz * dz) > maxDist)
        return 0;
    return 1;
}


extern char lbl_802BEAA8[][32];
extern struct AudioNameEntry lbl_803C3F24[];
extern s32 lbl_804086D0;


extern void fn_80060120(s32 *, s32, f32, f32, f32);
extern void fn_800644E4(s32, s16, s16);
extern void fn_80064730(s32, s16, s16, s16);
extern void fn_80064860(s32, s16, s16, f32, f32);
extern void fn_80064888(s32, f32);
extern void fn_800648B4(s32, s32, s32, f32);
extern void fn_800648D8(s32, s16);
extern void fn_800648F4(s32, s32);
extern s32 fn_80064A04(u8 *, s32);
extern s32 lbl_803B6DB8[];


extern void fn_8005EB80(s32 *);
extern void fn_8005ECC8(void *);
extern s32 *lbl_804083EC;
extern s32 lbl_804083F0;
extern s32 lbl_804083F4;
extern s32 lbl_804085D8;
extern s32 lbl_8040AEAC;




extern void fn_80044668(s32, ...);
extern s32 lbl_801BB468[];
extern f32 lbl_80408700;

struct AudioStreamState {
    s16 state;
    s16 unk2;
    s16 chan;
    s16 curTrack;
    s16 timer;
    s16 prevTrack;
    s16 pendingFlag;
    s16 waitTimer;
    s16 lastChan;
    u8 pending[2];
    f32 fadeIn;
    f32 fade;
    u8 *obj;
};





extern s32 NuFileClose(char *);
extern void NuStrCat(char *, const char *);
extern void NuStrCatW(char *, const char *, const char *, s32);
extern void NuStrCpy(char *, const char *);
extern void fn_80037E1C(void);
extern void fn_80037FEC(void);
extern s32 fn_8009D320();
extern s32 fn_8009D414(void);
extern char lbl_802B15E4[][64];
extern s32 lbl_804086CC;
extern s32 lbl_80408710;




extern s32 NuRandInt(void);
extern u32 NuRandIntPtr(u32 *);
extern f32 fn_8000C038(void);
extern void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
extern void fn_80044B24(s32, s32, s32, s32, f32, s32, f32, f32);
extern void fn_80044B50(s32, s32, s32, s32, f32, s32, f32, s8, f32);
extern void fn_80044D90(struct nuvec_s *, s32, s32, s32, s32, f32, s32, f32, f32);
extern void fn_80044E0C(struct nuvec_s *, s32, s32, s32, s32, f32, s32, f32, f32);
extern void fn_80044E88(struct nuvec_s *, s32, s32, s32, s32, f32, s32, f32, s8, f32);
extern struct nuvec_s lbl_802B15D8;
extern struct nuvec_s lbl_80313298;
extern f32 lbl_80408284;
extern f32 lbl_80408288;
extern u32 lbl_80408708;


extern f32 fn_8006F28C(void);
extern s32 fn_8006F37C(void);
extern s32 fn_8006F55C(void);
extern u8 fn_8006F71C(void);
extern void fn_8006F7E8(char *, s32);

struct ParticleColorKey {
    f32 time;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct ParticleFloatKey {
    f32 time;
    f32 val;
};

struct ParticleSoundEntry {
    s32 id;
    s32 unk4;
    s32 unk8;
};

struct ParticleDef {
    char name[0x10];
    s8 unk10;
    u8 pad11;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    f32 unk90;
    f32 unk94;
    f32 unk98;
    f32 unk9C;
    f32 unkA0;
    f32 unkA4;
    s16 unkA8;
    u8 unkAA;
    u8 unkAB;
    f32 unkAC;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    struct ParticleColorKey col[8];
    struct ParticleFloatKey arr100[8];
    f32 unk140;
    f32 unk144;
    f32 unk148;
    f32 unk14C;
    struct ParticleFloatKey arr150[8];
    struct ParticleFloatKey arr190[8];
    f32 unk1D0;
    f32 unk1D4;
    struct ParticleFloatKey arr1D8[8];
    struct ParticleFloatKey arr218[8];
    struct ParticleFloatKey arr258[8];
    f32 unk298;
    f32 unk29C;
    f32 unk2A0;
    f32 unk2A4;
    u8 pad2A8[4];
    struct ParticleFloatKey arr2AC[8];
    u8 unk2EC;
    u8 unk2ED;
    u8 unk2EE;
    u8 unk2EF;
    f32 unk2F0;
    f32 unk2F4;
    f32 unk2F8;
    f32 unk2FC;
    f32 unk300;
    f32 unk304;
    struct ParticleFloatKey arr308[8];
    struct ParticleFloatKey arr348[8];
    struct ParticleFloatKey arr388[8];
    s16 unk3C8[8];
    struct ParticleSoundEntry sounds[4];
    s16 unk408;
    s16 unk40A;
    f32 unk40C;
    f32 unk410;
    f32 unk414;
};


extern void fn_8006F7E0(s32);
extern s32 fn_8006F0BC(const char *, s32);
extern void fn_8006F1D8(void);
extern void edobjConvertPathToAnim(s32);
extern s32 lbl_8040AEE0;
extern s32 lbl_8040AEE4;


struct AudioAnimTime {
    f32 time;
    f32 time_offset;
    s32 chunk;
    u8 padC[12];
};

struct AudioAnimChunk {
    u8 pad0[8];
    void **animcurvesets;
};

struct AudioAnimData {
    f32 time;
    u8 pad4[8];
    struct AudioAnimChunk **chunks;
};

extern s32 fn_8005A7A4(struct nuvec_s *, s32 *, s32 *);
extern void NuMtxSetIdentity(struct numtx_s *);
extern void NuMtxTranslate(struct numtx_s *, struct nuvec_s *);
extern void NuVecMtxTransform(struct nuvec_s *, struct nuvec_s *, struct numtx_s *);
extern f32 NuVecDist(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
extern struct nuvec_s *fn_8006EB90(void);
extern void fn_80016944(struct AudioAnimData *, struct AudioAnimTime *, f32);
extern void NuAnimCurveSetApplyToMatrix(void *, struct AudioAnimTime *, struct numtx_s *);
extern void fn_8000E540(struct numtx_s *, s32);
extern void fn_8000E3C0(struct numtx_s *, s32);
extern void fn_8000D134(struct numtx_s *, struct numtx_s *, struct numtx_s *);
extern void fn_80063E64(s32, struct nuvec_s *, s32, struct numtx_s *, struct numtx_s *);
extern s32 fn_80064A28(const char *);
extern struct AudioAnimData *lbl_803AACAC[];
extern u8 lbl_8038E7A0[];
extern struct numtx_s lbl_801B0F08;
extern f32 lbl_804085D0;


void fn_80066524(f32 dt)
{
    struct nuvec_s vec;
    s32 spB0;
    s32 spB4;
    s32 i;
    s32 trig;
    s32 j;
    s32 k;

    trig = fn_8005A7A4(&vec, &spB0, &spB4);
    for (i = 0; i < 64; i++) {
        f32 t = 1.0f;
        struct AudioPathSlot *slot = &lbl_80399DAC[i];

        if (slot->id != -1) {
            struct AudioAnimState *anim = slot->animation;

            NuMtxSetIdentity(&slot->matrix);
            slot->matrix._30 = lbl_8039B1AC[i].unk2C[0].x;
            slot->matrix._31 = lbl_8039B1AC[i].unk2C[0].y;
            slot->matrix._32 = lbl_8039B1AC[i].unk2C[0].z;

            if (anim != NULL && lbl_803AACAC[anim->animIdx] != NULL) {
                struct AudioAnimData *ad;

                switch (lbl_8039B1AC[i].unk12C) {
                case 0:
                    anim->playing = 1;
                    break;
                case 1:
                    anim->playing = 0;
                    if (lbl_8039B1AC[i].unk130 != -1 && lbl_8038E7A0[lbl_8039B1AC[i].unk130] != 0) {
                        anim->playing = 1;
                    }
                    break;
                case 2:
                    anim->oscillate = 0;
                    if (lbl_8039B1AC[i].unk130 != -1 && lbl_8038E7A0[lbl_8039B1AC[i].unk130] != 0 && !anim->playing) {
                        anim->time = 1.0f;
                        anim->playing = 1;
                        anim->backwards = 0;
                        anim->repeating = 0;
                    }
                    break;
                case 3:
                    anim->oscillate = 1;
                    if (lbl_8039B1AC[i].unk130 != -1 && lbl_8038E7A0[lbl_8039B1AC[i].unk130] != 0) {
                        anim->playing = 1;
                    }
                    break;
                case 4: {
                    f32 dist;
                    if (fn_8006EB90() != NULL) {
                        dist = NuVecDist((struct nuvec_s *)&lbl_80399DAC[i].matrix._30, fn_8006EB90(), NULL);
                    } else {
                        dist = 0.0f;
                    }
                    if (dist < lbl_8039B1AC[i].unk134) {
                        anim->playing = 1;
                    } else {
                        anim->playing = 0;
                    }
                    break;
                }
                case 5: {
                    f32 dist;
                    anim->oscillate = 0;
                    if (fn_8006EB90() != NULL) {
                        dist = NuVecDist((struct nuvec_s *)&lbl_80399DAC[i].matrix._30, fn_8006EB90(), NULL);
                    } else {
                        dist = 0.0f;
                    }
                    if (dist < lbl_8039B1AC[i].unk134 && !anim->playing) {
                        anim->time = 1.0f;
                        anim->playing = 1;
                        anim->backwards = 0;
                        anim->repeating = 0;
                    }
                    break;
                }
                case 6: {
                    f32 dist;
                    anim->oscillate = 1;
                    if (fn_8006EB90() != NULL) {
                        dist = NuVecDist((struct nuvec_s *)&lbl_80399DAC[i].matrix._30, fn_8006EB90(), NULL);
                    } else {
                        dist = 0.0f;
                    }
                    if (dist < lbl_8039B1AC[i].unk134) {
                        anim->playing = 1;
                    }
                    break;
                }
                case 7:
                    if (lbl_8039B1AC[i].unk28 == trig) {
                        lbl_8039B1AC[i].unk134 = 10.0f;
                    }
                    if (lbl_8039B1AC[i].unk134 > 0.0f) {
                        lbl_8039B1AC[i].unk134 -= dt;
                        anim->playing = 1;
                    } else {
                        anim->playing = 0;
                    }
                    break;
                case 8:
                    anim->oscillate = 0;
                    if (lbl_8039B1AC[i].unk28 == trig && !anim->playing) {
                        anim->time = 1.0f;
                        anim->playing = 1;
                        anim->repeating = 0;
                        if (lbl_8039B1AC[i].unk138 > 0.0f) {
                            anim->unk44 = lbl_8039B1AC[i].unk138 + 1.0f;
                            anim->repeating = 1;
                        }
                        anim->backwards = 0;
                    }
                    break;
                case 9:
                    anim->oscillate = 1;
                    if (lbl_8039B1AC[i].unk28 == trig) {
                        anim->playing = 1;
                    }
                    break;
                }

                ad = lbl_803AACAC[anim->animIdx];
                if (ad != NULL && anim->playing) {
                    anim->time += dt * anim->tfactor;
                    if (anim->repeating) {
                        if (anim->time >= anim->unk44) {
                            anim->repeating = 0;
                            anim->time -= anim->unk44 - 1.0f;
                        }
                    }
                    if (!anim->repeating) {
                        if (anim->time >= ad->time + anim->unk48) {
                            if (anim->oscillate) {
                                if (anim->unkBit4) {
                                    anim->backwards = !anim->backwards;
                                }
                                anim->time = 1.0f;
                            } else if (!anim->unkBit4 || anim->backwards) {
                                anim->playing = 0;
                                if (lbl_8039B1AC[i].unk130 != -1) {
                                    lbl_8038E7A0[lbl_8039B1AC[i].unk130] = 0;
                                }
                            } else {
                                anim->time = 1.0f;
                                anim->backwards = !anim->backwards;
                            }
                        }
                        if (anim->time > ad->time) {
                            t = ad->time;
                        } else {
                            t = anim->time;
                        }
                    }
                } else {
                    t = anim->time;
                }

                if (anim->backwards) {
                    t = (ad->time + 1.0f) - t;
                }

                {
                    struct AudioAnimTime atime;
                    struct numtx_s mtx;

                    fn_80016944(ad, &atime, t);
                    NuAnimCurveSetApplyToMatrix(ad->chunks[atime.chunk]->animcurvesets[0], &atime, &mtx);
                    anim->matrix = mtx;
                    NuMtxTranslate(&anim->matrix, (struct nuvec_s *)&slot->matrix._30);
                }
            }

            for (k = 0; k < (s32)dt; k++) {
                for (j = 0; j < lbl_8039B1AC[i].unk1C; j++) {
                    if (lbl_8039B1AC[i].tags[j] != -1) {
                        if (lbl_8039B1AC[i].unk1FC[j] == 0 ||
                            (anim != NULL && anim->playing && !(anim->time >= lbl_803AACAC[anim->animIdx]->time))) {
                            struct numtx_s *m;
                            struct nuvec_s pos;
                            struct numtx_s rotMtx;
                            struct numtx_s tmpMtx;
                            s32 rate;

                            m = &slot->matrix;
                            if (anim != NULL) {
                                m = &anim->matrix;
                            }
                            if ((lbl_8040AED0 || lbl_8040AED4) && lbl_8040AED8 == i) {
                                m = &slot->matrix;
                            }
                            NuVecMtxTransform(&pos, (struct nuvec_s *)&lbl_8039B1AC[i].offsets[j], m);
                            tmpMtx = lbl_801B0F08;
                            fn_8000E540(&tmpMtx, lbl_8039B1AC[i].unk27C[j]);
                            fn_8000E3C0(&tmpMtx, lbl_8039B1AC[i].unk28C[j]);
                            fn_8000D134(&rotMtx, &tmpMtx, m);
                            rate = lbl_8039B1AC[i].unk1DC[j];
                            if (rate > 0) {
                                fn_80063E64(lbl_8039B1AC[i].tags[j], &pos, rate, &rotMtx, &lbl_801B0F08);
                            } else if (rate < 0) {
                                s32 absRate = rate < 0 ? -rate : rate;
                                s32 frame = (s32)(lbl_804085D0 + (f32)k);
                                if (frame == (frame / absRate) * absRate) {
                                    fn_80063E64(lbl_8039B1AC[i].tags[j], &pos, 1, &rotMtx, &lbl_801B0F08);
                                }
                            }
                        }
                    } else if (lbl_8039B1AC[i].slotNames[j][0] != '\0') {
                        lbl_8039B1AC[i].tags[j] = fn_80064A28(lbl_8039B1AC[i].slotNames[j]);
                        if (lbl_8039B1AC[i].tags[j] == -1) {
                            fn_80068DE0(i, j);
                            j--;
                        }
                    }
                }
            }

            for (k = 0; k < lbl_8039B1AC[i].pointCount; k++) {
                if (lbl_8039B1AC[i].pointModes[k] != -1) {
                    s32 triggerId = -1;
                    if (lbl_8039B1AC[i].pointTypes[k] == 1) {
                        if ((s32)(lbl_804085D0 + dt) / (s32)lbl_8039B1AC[i].pointTimes[k] >
                            (s32)lbl_804085D0 / (s32)lbl_8039B1AC[i].pointTimes[k]) {
                            triggerId = lbl_8039B1AC[i].pointModes[k];
                        }
                    } else {
                        if (t >= lbl_8039B1AC[i].pointTimes[k] &&
                            lbl_8039B1AC[i].pointTimes[k] > lbl_8039B1AC[i].unk29C) {
                            triggerId = lbl_8039B1AC[i].pointModes[k];
                        }
                        if (lbl_8039B1AC[i].unk08 != 0) {
                            if (t <= lbl_8039B1AC[i].pointTimes[k]) {
                                s32 prev = (s32)lbl_8039B1AC[i].unk29C;
                                s32 absPrev = prev < 0 ? -prev : prev;
                                if (lbl_8039B1AC[i].pointTimes[k] < (f32)absPrev) {
                                    triggerId = lbl_8039B1AC[i].pointModes[k];
                                }
                            }
                        }
                    }
                    if (triggerId != -1) {
                        struct numtx_s *m;
                        struct nuvec_s pos;

                        if (anim != NULL) {
                            m = &anim->matrix;
                        } else {
                            m = &slot->matrix;
                        }
                        if ((lbl_8040AED0 || lbl_8040AED4) && lbl_8040AED8 == i) {
                            m = &slot->matrix;
                        }
                        NuVecMtxTransform(&pos, &lbl_8039B1AC[i].points[k], m);
                        fn_80066494(&pos, triggerId);
                    }
                } else if (lbl_8039B1AC[i].pointNames[k][0] != '\0') {
                    lbl_8039B1AC[i].pointModes[k] = fn_8006648C(lbl_8039B1AC[i].pointNames[k]);
                    if (lbl_8039B1AC[i].pointModes[k] == -1) {
                        fn_80068CB8(i, k);
                        k--;
                    }
                }
            }

            if (lbl_8039B1AC[i].unk08 != 0) {
                lbl_8039B1AC[i].unk29C = -t;
            } else {
                lbl_8039B1AC[i].unk29C = t;
            }
        }
    }
    lbl_804085D0 += dt;
}
void fn_80067114(struct AudioScene7114 *arg0)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        struct AudioPathSlot *slot = &lbl_80399DAC[i];
        if (slot->id != -1) {
            struct AudioAnimState *anim = slot->animation;
            if ((lbl_8040AED0 || lbl_8040AED4) && lbl_8040AED8 == i) {
                slot->visible = fn_80027688(arg0->objs[slot->id], slot);
            } else if (anim != NULL) {
                if (audio_in_range((struct nuvec_s *)&anim->matrix._30, 40.0f)) {
                    slot->visible = fn_80027688(arg0->objs[slot->id], anim);
                }
            } else {
                if (audio_in_range((struct nuvec_s *)&slot->matrix._30, 40.0f)) {
                    slot->visible = fn_80027688(arg0->objs[slot->id], slot);
                }
            }
        }
    }
}
void fn_80067294(f32 bestDist)
{
    struct nuvec_s diff;
    s32 i;
    f32 dist;

    if (lbl_8040AED8 != -1) {
        NuVecSub(&diff, &lbl_803AADAC, (struct nuvec_s *)&lbl_80399DAC[lbl_8040AED8].matrix._30);
        dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        if (dist == 0.0f)
            return;
    }

    lbl_8040AED8 = -1;
    for (i = 0; i < 64; i++) {
        if (lbl_80399DAC[i].id != -1) {
            NuVecSub(&diff, &lbl_803AADAC, (struct nuvec_s *)&lbl_80399DAC[i].matrix._30);
            dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (bestDist < 0.0f || dist < bestDist) {
                lbl_8040AED8 = i;
                bestDist = dist;
            }
        }
    }
}
void fn_80066290(void)
{

}
void fn_80066474(s32 a)
{
    lbl_80408488 = a;
}
void fn_8006647C(s32 a)
{
    lbl_8040848C = a;
}
void fn_80066484(s32 a)
{
    lbl_80408490 = a;
}
s32 fn_8006648C(const char *name)
{
    return -1;
}
void fn_80066494(struct nuvec_s *pos, s32 id)
{

}
void fn_800698B0(s32 a)
{
    lbl_804085C0 = a;
}
void fn_8006DEB0(f32 x)
{
    lbl_8040870C = x;
}
void fn_8006DF18(void)
{

}
s32 fn_8006DF50(void)
{
    return lbl_801BB452[0];
}
s32 fn_8006DF5C(void)
{
    return lbl_801BB456[0];
}
s32 fn_8006E2C0(void)
{
    return lbl_801BB44C[0];
}
void fn_8006E370(f32 x)
{
    lbl_801BB460[0] = x;
}
s32 fn_80069900(const char* name)
{
    s32 i;
    if (lbl_804085C0) {
        for (i = 0; i < *(s32*)((u8*)lbl_804085C0 + 0x20); i++) {
            u8* entries = *(u8**)((u8*)lbl_804085C0 + 0x24);
            if (fn_800076E4(*(const char**)(entries + i * 0x50 + 0x44), name, 0x13) == 0)
                return i;
        }
    }
    return -1;
}
void fn_8006E00C(void)
{
    s32 minimum;
    if (!lbl_804086EC && !lbl_804086E8 && lbl_80408298 != -1 &&
        (u32)((u16)lbl_801BB44C[0] - 11) > 2) {
        minimum = 5;
        fn_80044BF4(lbl_801BB44C[2]);
        if (lbl_801BB44C[0] > 10) return;
        if (lbl_801BB44C[0] >= minimum)
            fn_80044BF4(1 - lbl_801BB44C[2]);
    }
}
void fn_8006DF68(f32 volume)
{
    if (!lbl_804086E8 && !lbl_804086EC) {
        lbl_804086FC = volume;
        if (lbl_801BB44C[0] == 4) {
            s32 index = lbl_801BB44C[3];
            s32* entries = (s32*)lbl_804086DC;
            fn_80044C30(lbl_801BB44C[2], (s32)((f32)entries[index * 5 + 3] * volume));
        }
    }
}
void fn_8006E094(void)
{
    s32 minimum;
    if ((!lbl_804086EC || !lbl_804086E8) && lbl_80408298 != -1 &&
        (u32)((u16)lbl_801BB44C[0] - 11) > 2) {
        minimum = 5;
        fn_80044BB8(lbl_801BB44C[2]);
        if (lbl_801BB44C[0] > 10) return;
        if (lbl_801BB44C[0] >= minimum)
            fn_80044BF4(1 - lbl_801BB44C[2]);
    }
}
s32 fn_8006DDC4(const char* name, s32 length)
{
    struct AudioNameEntry* entry = lbl_803B6E04;
    s32 i;
    for (i = 0; i < 800; i++) {
        if (fn_800076E4(name, (entry++)->name, length) == 0)
            return i;
    }
    (*fn_80009970(lbl_8019854C, 0x3ef))(lbl_8019857C, name);
    return -1;
}
s32 fn_8006CECC(void)
{
    s32 index = 1 - lbl_801BB44C[2];
    u8* pending = (u8*)lbl_801BB44C + 0x12;
    if (pending[index]) {
        pending[index]--;
        return 0;
    }
    if (lbl_804086E8 || lbl_804086EC)
        return 0;
    if (fn_80044C78(index) == 2) return 0;
    return 1;
}
void fn_8006DC1C(s32* list, void (*callback)(s32))
{
    s32 value = *list++;
    while (value != -1) {
        if (value >= 0) {
            s32 linked;
            callback(value);
            linked = lbl_803B6E04[value].linked;
            if (linked != -1) {
                s32 i;
                s32 count = fn_8006E37C(linked);
                for (i = 0; i < count; i++)
                    callback(fn_8006E394(linked, i));
            }
        }
        value = *list++;
    }
}
void fn_8006DBB8(s32 arg0) {
    fn_8000759C(lbl_803D45B8, arg0, 0x64);
}
void fn_8006DEE4(void) {
    if ((s32) lbl_804086E8 == 0) {
        fn_80044F04();
        fn_80044F24(0);
    }
}
void fn_8006E11C(void) {
    if (((s32) lbl_804086EC == 0) && ((s32) lbl_804086E8 == 0) && ((s32) lbl_80408298 != -1) && (((s16) (*(s16 *)((s8 *)(lbl_801BB44C) + (0))) == 0xB) || ((s16) (*(s16 *)((s8 *)(lbl_801BB44C) + (0))) == 0xD))) {
        fn_80044BF4(1 - (*(s16 *)((s8 *)(lbl_801BB44C) + (4))));
    }
}
void fn_8006E184(void) {
    if ((((s32) lbl_804086EC == 0) || ((s32) lbl_804086E8 == 0)) && ((s32) lbl_80408298 != -1) && (((s16) (*(s16 *)((s8 *)(lbl_801BB44C) + (0))) == 0xB) || ((s16) (*(s16 *)((s8 *)(lbl_801BB44C) + (0))) == 0xD))) {
        fn_80044BB8(1 - (*(s16 *)((s8 *)(lbl_801BB44C) + (4))));
    }
}
void fn_8006E3BC(void) {
    /* Retail calls it without loading a parser argument. */
    lbl_804086E4 = ((f32 (*)())NuFParGetFloat)();
}
void fn_8006DBE8(void) {
    fn_8000759C(lbl_803D45B8, lbl_803D461C, 0x64);
}
void fn_8006E328(void)
{
  if (((s16) (*((s16 *) (((s8 *) lbl_801BB44C) + 0)))) == 0xB)
  {
    *((s16 *) (((s8 *) lbl_801BB44C) - -6)) = -1;
  }
  else
  {
    *((s16 *) (((s8 *) lbl_801BB44C) + 2)) = (*((s16 *) (((s8 *) lbl_801BB44C) + 0xA)) = -1);
    *((s16 *) (((s8 *) lbl_801BB44C) + 0xC)) = 0;
  }
  lbl_801BB460[0] = lbl_801986F0[0];
}
void fn_8006DB8C(s32 *arg0) {
    fn_8000759C(arg0, (s32) lbl_803D45B8, 0x64);
}
void fn_8006DB3C(s32 arg0, s32 arg1) {
    s32 var_ctr;
    s32 var_r11;

    var_r11 = 0;
    var_ctr = 0x32;
    do {
        *(s16 *)((var_r11 + arg0)) = *(u16 *)((var_r11 + arg0)) & *(u16 *)((var_r11 + arg1));
        var_r11 += 2;
        var_ctr -= 1;
    } while (var_ctr != 0);
}
void fn_8006DB64(void *arg0) {
    memset(arg0, -1, 0x64);
}
/* Sound id for a name: upper-cased CRC32 (table lbl_803C3B24) whose low byte picks a bucket
 * of lbl_8040AEEC; entries of lbl_803B6E04 chain through `next`. -1 when absent. */
s32 PauseMenu_HandleEntry1(const char *name) {
    u32 hash = 0;
    s32 i = 0;
    s16 id;
    s8 c;
    u8 bucket;

    while (name[i] != 0) {
        u32 top = hash >> 24;
        c = name[i++];
        if ((u32)(c - 'a') <= 'z' - 'a') {
            c -= 0x20;
        }
        top ^= c;
        hash = (hash << 8) ^ lbl_803C3B24[top];
    }
    bucket = hash;
    if (lbl_8040AEEC == NULL) {
        return -1;
    }
    id = lbl_8040AEEC[bucket];
    /* The do-while(0) scopes are what give retail its register allocation (r28 name,
     * r29 table base). */
next:
    do {
        if (id == -1) {
            return -1;
        }
    } while (0);
    do {
        if (fn_800076E4(name, lbl_803B6E04[id].name, 0x20) != 0) {
            id = lbl_803B6E04[id].next;
            goto next;
        }
    } while (0);
    return id;
}
/* Play the sound named `name` at `pos`. */
void fn_8006DCD4(const char *name, void *pos) {
    s32 id = PauseMenu_HandleEntry1(name);
    if (id != -1) {
        fn_8006B328(id, pos, lbl_801986C8[0], lbl_801986C8[0]);
    }
}
void fn_8006DD1C(const char *name, void *pos, f32 a)
{
    s32 id = PauseMenu_HandleEntry1(name);

    if (id != -1)
        fn_8006B328(id, pos, a, lbl_801986CC[0]);
}
void fn_8006DD70(const char *name, void *pos, f32 b)
{
    s32 id = PauseMenu_HandleEntry1(name);

    if (id != -1)
        fn_8006B328(id, pos, lbl_801986D0[0], b);
}
void fn_8006DE5C(s32 id, void *pos) {
    fn_8006B328(id, pos, lbl_801986D4[0], lbl_801986D4[0]);
}
void fn_8006DE88(s32 id, void *pos, f32 a)
{
    fn_8006B328(id, pos, a, lbl_801986D8[0]);
}
s32 fn_8006624C(s32 index, struct nugscn_s *scene)
{
    struct nuhspecial_s special;

    fn_80021738(&special, scene, index);
    if (fn_800130F4(&special))
        return fn_800135B0(&special);
    return -1;
}
s32 fn_80066294(const char *name, struct nugscn_s *scene)
{
    struct nuhspecial_s special;
    s32 i;

    if (scene != NULL) {
        for (i = 0; i < fn_8002171C(scene); i++) {
            fn_80021738(&special, scene, i);
            if (fn_800130F4(&special) &&
                fn_800076E4(NuSpecialGetInstAnim(&special), name, 0x13) == 0)
                return i;
        }
    }
    return -1;
}
void fn_8006638C(s32 index)
{
    if (lbl_80399D8C[index] && lbl_80399D60[index] && !lbl_80399D40[index])
        lbl_80399D40[index] = 1;
}
void fn_800663D8(s32 index)
{
    lbl_80399D40[index] = 0;
}
void fn_80066328(void)
{
    s32 i;

    for (i = 63; i >= 0; i--)
        lbl_8038E840[i].id = -1;

    lbl_8040AECC = 0;
    lbl_8040846C = 0;
    for (i = 0; i < 8; i++) {
        lbl_80399D8C[i] = 0;
        lbl_80399D40[i] = 0;
    }
}
void fn_800663F0(s32 index)
{
    s32 i;

    if (lbl_80399D40[index] != 0)
        lbl_80399D40[index] = 0;
    for (i = 0; i < 64; i++) {
        if (lbl_8038E840[i].group == index) {
            lbl_8038E840[i].id = -1;
            lbl_8040846C--;
        }
    }
    lbl_80399D8C[index] = 0;
    lbl_80399D60[index] = 0;
}
s32 fn_80066498(const char *name, struct AudioInstOwner *owner)
{
    s32 i;
    char pad[16];

    if (owner != NULL) {
        for (i = 0; i < owner->list->count; i++) {
            if (fn_800076E4(owner->list->entries[i].name, name, 0x13) == 0)
                return i;
        }
    }
    return -1;
}
void fn_80068CB8(s32 index, s32 i)
{

    for (; i < lbl_8039B1AC[index].pointCount - 1; i++) {
        lbl_8039B1AC[index].pointModes[i] = lbl_8039B1AC[index].pointModes[i + 1];
        lbl_8039B1AC[index].pointTimes[i] = lbl_8039B1AC[index].pointTimes[i + 1];
        lbl_8039B1AC[index].points[i] = lbl_8039B1AC[index].points[i + 1];
        strcpy(lbl_8039B1AC[index].pointNames[i], lbl_8039B1AC[index].pointNames[i + 1]);

    }
    --lbl_8039B1AC[index].pointCount;
}
void fn_80068DE0(s32 index, s32 i)
{

    for (; i < lbl_8039B1AC[index].unk1C - 1; i++) {
        lbl_8039B1AC[index].tags[i] = lbl_8039B1AC[index].tags[i + 1];
        lbl_8039B1AC[index].unk1DC[i] = lbl_8039B1AC[index].unk1DC[i + 1];
        lbl_8039B1AC[index].unk1FC[i] = lbl_8039B1AC[index].unk1FC[i + 1];
        lbl_8039B1AC[index].offsets[i] = lbl_8039B1AC[index].offsets[i + 1];
        strcpy(lbl_8039B1AC[index].slotNames[i], lbl_8039B1AC[index].slotNames[i + 1]);

    }
    --lbl_8039B1AC[index].unk1C;
}
void fn_8006DF1C(struct AudioTrackEntry *entry)
{
    s32 count;

    lbl_804086E0 = 0;
    lbl_804086DC = (s32)entry;
    if (entry->id != 0) {
        count = 0;
        do {
            entry++;
            count++;
        } while (entry->id != 0);
        lbl_804086E0 = count;
    }
}
s32 fn_8006E37C(s32 index)
{
    return lbl_803C3604[index].count;
}
s32 fn_8006E394(s32 index, s32 offset)
{
    return lbl_803C3924[lbl_803C3604[index].start + offset];
}
void fn_8006E288(s32 value, s32 mode)
{
    u16 current = lbl_801BB44C[0];

    *(s32 *)(lbl_801BB44C + 14) = value;
    if ((u32)(current - 11) > 2)
        return;

    if (mode != 13)
        lbl_801BB44C[0] = 11;
    else
        lbl_801BB44C[0] = mode;
}
s32 fn_8006E2CC(void)
{
    if (lbl_801BB458[0] != 0)
        return 1;
    if (fn_80044C78(0) == 2 || fn_80044C78(1) == 2)
        return 1;
    return 0;
}
void fn_8006B1E0(void)
{
    s32 i;

    for (i = 511; i >= 0; i--)
        lbl_803AC5B8[i].id = -1;

    for (i = 0; i < 8; i++) {
        lbl_8038E820[i] = 0;
        lbl_803B6DD8[i] = 0;
    }
    lbl_804085E4 = 0;
}
void fn_8006C65C(char *name)
{
    s32 *mask;
    s32 index;
    struct nufpar_s *parser = NuFParCreate(name);

    if (parser != NULL) {
        NuFParPushCom(parser, lbl_801BB42C);
        while (fn_80006398(parser)) {
            NuFParGetWord(parser);
            if (parser->word.b[0] != 0)
                NuWaterRender(parser);
        }
        NuMemAllocFn((struct numem_req_s *)parser);
    }
    index = lbl_804086C8;
    lbl_803D0724[index].fields[2] = 0;
    lbl_803D0724[index].fields[1] = 0;
    lbl_803D0724[index].fields[0] = 0;
    lbl_803D0724[index].fields[3] = -1;
    NuRndrWaterRip(lbl_803D0724);
    mask = lbl_803D45B8;
    ((void *(*)())memset)(mask, 0, 0x64);
    if (!lbl_804086E8)
        NuSoundSetRequestTable((s32)mask, 0x32);
    fn_80044D4C();
}
s32 fn_8006DEB8(s32 id)
{
    if (id != -1)
        return lbl_803B6E04[id].flag16;
    return -1;
}
void fn_8006E1EC(void)
{
    s32 state;

    if (lbl_804086E8 == 0) {
        state = lbl_804086EC;
        if (state == 0) {
            fn_80044B7C(0);
            fn_80044B7C(1);
            {
                struct AudioStreamInit *stream = (struct AudioStreamInit *)lbl_801BB44C;
                stream->values[7] = state;
                stream->values[1] = -1;
                stream->values[3] = -1;
                stream->values[2] = state;
                stream->values[5] = -1;
                stream->fade = lbl_801986EC[0];
                stream->values[4] = state;
                stream->values[6] = state;
                stream->pending[0] = 0;
                stream->pending[1] = 0;
                stream->values[0] = state;
            }
        }
    }
    fn_80044D8C();
    fn_80044D20();
    fn_80044D4C();
}
void fn_8006DAC8(u16 *table, s32 id)
{
    s32 bank;
    s32 bankBit;
    s32 bit;
    s32 index;
    u16 *entry;

    if (id < 0)
        return;
    bank = lbl_803B6E04[id].bankBit;
    bankBit = bank;
    if ((u32)bank > 799)
        return;
    index = bank / 16;
    if (index > 49)
        return;
    bit = bankBit & 15;
    entry = &table[index];
    *entry &= 0xffffu - (1u << bit);
}
void fn_800698B8(void)
{
    s32 i;
    s16 none = -1;

    for (i = 0; i < 64; i++) {
        lbl_80399DAC[i].id = none;
        lbl_8039B1AC[i].id = -1;
    }
    lbl_8040AEDC = 0;
}
void fn_80069810(void)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        struct AudioPathSlot *slot = &lbl_80399DAC[i];
        lbl_8039B1AC[i].tags[0] = -1;
        if (slot->id != -1) {
            struct AudioAnimState *anim = slot->animation;
            if (anim != NULL) {
                anim->unk44 = 0.0f;
                anim->repeating = 1;
                anim->time = (f32)lbl_8039B1AC[i].unk24;
                anim->playing = 0;
                anim->backwards = 0;
            }
        }
    }
}
void fn_8006998C(f32 bestDist)
{
    struct nuvec_s diff;
    s32 i;
    f32 dist;

    if (lbl_8040AEE8 != -1 &&
        lbl_803AC5B8[lbl_8040AEE8].id != -1 &&
        lbl_803AC5B8[lbl_8040AEE8].id != 99999) {
        NuVecSub(&diff, &lbl_803B6DF8, (struct nuvec_s *)&lbl_803AC5B8[lbl_8040AEE8]);
        dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        if (dist == 0.0f)
            return;
    }

    lbl_8040AEE8 = -1;
    for (i = 0; i < 512; i++) {
        if (lbl_803AC5B8[i].id != -1 && lbl_803AC5B8[i].id != 99999) {
            NuVecSub(&diff, &lbl_803B6DF8, (struct nuvec_s *)&lbl_803AC5B8[i]);
            dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (bestDist < 0.0f || dist < bestDist) {
                lbl_8040AEE8 = i;
                bestDist = dist;
            }
        }
    }
}
void fn_80069ACC(struct AudioEmitter *arg0)
{
    f32 onTime = 0.0f;
    f32 totalTime = 0.0f;
    s32 i;

    while (totalTime < arg0->unkA4) {
        f32 rem = arg0->unkA4 - totalTime;
        f32 pulse = arg0->unk1C + arg0->unk20;
        if (rem < pulse) {
            onTime += rem;
            totalTime += rem;
        } else {
            onTime += pulse;
            totalTime += pulse;
        }
        rem = arg0->unkA4 - totalTime;
        if (rem < arg0->unk24) {
            totalTime += rem;
        } else {
            totalTime += arg0->unk24;
        }
    }

    arg0->unk12 = (s16)((f32)arg0->unk14 * (onTime / totalTime) * arg0->unkA4);
    if (arg0->unk12 <= 0) {
        arg0->unk12 = 1;
    }
    arg0->unk12 *= (arg0->unk408 + 1);

    for (i = 0; i < 512; i++) {
        s32 id = lbl_803AC5B8[i].id;
        if (id != -1 && id != 99999) {
            if (lbl_804083FC[lbl_80408404[id].unk102] == arg0) {
                fn_80064424(&lbl_80408404[id], arg0->unk12);
            }
        }
    }
}
void fn_8006BA54(s32 arg0)
{
    lbl_803B6E04[arg0].bankBit = -1;
    lbl_803B6E04[arg0].freq = 22050;
    lbl_803B6E04[arg0].name = lbl_802BEAA8[lbl_804086D0];
    lbl_803B6E04[arg0].unkC = 0;
    lbl_803B6E04[arg0].unk18 = 0.0f;
    lbl_803B6E04[arg0].unk12 = 0x3FFF;
    lbl_803B6E04[arg0].unk1C = 0.0f;
    lbl_803B6E04[arg0].unk20 = 0.0f;
    lbl_803B6E04[arg0].linked = -1;
    lbl_803B6E04[arg0].flag16 = 0;
    lbl_803B6E04[arg0].flag16_a = 0;
    lbl_803B6E04[arg0].flag17 = 0;
    lbl_803B6E04[arg0].flag18 = 0;
    lbl_803B6E04[arg0].flag20 = 0;
    lbl_803B6E04[arg0].unk24 = 0.0f;
    lbl_803B6E04[arg0].unk28 = 0.0f;
    lbl_803B6E04[arg0].unk2C = 0.0f;
    lbl_803B6E04[arg0].unk30 = 0;
    lbl_803B6E04[arg0].unk34 = 0.0f;
    lbl_803B6E04[arg0].unk38 = 0.0f;
    lbl_803B6E04[arg0].unk16 = 0;
    lbl_803B6E04[arg0].flag21 = 0;
    lbl_803C3F24[arg0] = lbl_803B6E04[arg0];
}
void fn_8006AD0C(s32 arg0)
{
    s32 i;

    for (i = 0; i < 512; i++) {
        if (lbl_803AC5B8[i].group == arg0) {
            s32 savedId = lbl_803AC5B8[i].id;
            if (savedId == 99999) {
                lbl_803AC5B8[i].id = -1;
                lbl_803AC5B8[i].unkC = fn_80064A04(lbl_803AC5B8[i].unk24, arg0);
                fn_80060120(&lbl_803AC5B8[i].id, lbl_803AC5B8[i].unkC, lbl_803AC5B8[i].pos.x, lbl_803AC5B8[i].pos.y, lbl_803AC5B8[i].pos.z);
                if (lbl_803AC5B8[i].id != -1) {
                    lbl_80408404[lbl_803AC5B8[i].id].pad104[0x175] = 0;
                    fn_800644E4(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk14, lbl_803AC5B8[i].unk16);
                    fn_80064730(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk18, lbl_803AC5B8[i].unk1A, lbl_803AC5B8[i].unk1C);
                    fn_80064888(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk20);
                    fn_800648B4(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk34, lbl_803AC5B8[i].unk38, lbl_803AC5B8[i].unk3C);
                    fn_80064860(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk40, lbl_803AC5B8[i].unk42, lbl_803AC5B8[i].unk44, lbl_803AC5B8[i].unk48);
                    fn_800648D8(lbl_803AC5B8[i].id, lbl_803AC5B8[i].unk4C);
                    fn_800648F4(lbl_803AC5B8[i].id, lbl_803B6DB8[lbl_803AC5B8[i].group]);
                } else {
                    lbl_803AC5B8[i].id = savedId;
                }
            }
        }
    }
    lbl_803B6DD8[arg0] = 1;
}
void fn_8006AE9C(s32 arg0)
{
    s32 i;
    s32 j;
    s32 none = -1;

    lbl_803B6DD8[arg0] = 0;
    for (i = 0; i < 512; i++) {
        if (lbl_803AC5B8[i].id != -1 && lbl_803AC5B8[i].id != 99999) {
            if (lbl_803AC5B8[i].group == arg0) {
                if (lbl_803AC5B8[i].id != -1 && lbl_803AC5B8[i].id != 99999) {
                    fn_8005EB80(&lbl_803AC5B8[i].id);
                    lbl_803AC5B8[i].id = 99999;
                }
            } else if (lbl_803AC5B8[i].unkC > 0) {
                struct AudioEmitter *em = (struct AudioEmitter *)lbl_804083FC[lbl_803AC5B8[i].unkC];
                if (em != NULL && em->group == arg0) {
                    if (lbl_803AC5B8[i].id != -1) {
                        if (lbl_803AC5B8[i].id != 99999) {
                            fn_8005EB80(&lbl_803AC5B8[i].id);
                        }
                        lbl_803AC5B8[i].id = none;
                        lbl_804085E4--;
                    }
                }
            }
        }
    }
    for (i = 1; i < lbl_804083F4; i++) {
        struct AudioEmitter *em = (struct AudioEmitter *)lbl_804083FC[i];
        if (em != NULL && em->group == arg0) {
            for (j = 0; j < lbl_804083F0; j++) {
                if (lbl_80408404[j].unk102 == i) {
                    s32 tmp = j;
                    fn_8005EB80(&tmp);
                }
            }
            fn_8005ECC8(lbl_804083FC[i]);
        }
    }
}
void fn_8006B03C(s32 arg0)
{
    s32 i;
    s32 j;
    s32 sentinel = 99999;
    s32 none = -1;

    lbl_803B6DD8[arg0] = 0;
    lbl_8038E820[arg0] = 0;
    for (i = 0; i < 512; i++) {
        if (lbl_803AC5B8[i].group == arg0) {
            if (lbl_803AC5B8[i].id != -1) {
                if (lbl_803AC5B8[i].id != sentinel) {
                    fn_8005EB80(&lbl_803AC5B8[i].id);
                }
                lbl_803AC5B8[i].id = none;
                lbl_804085E4--;
            }
        }
    }
    for (i = 1; i < lbl_804083F4; i++) {
        struct AudioEmitter *em = (struct AudioEmitter *)lbl_804083FC[i];
        if (em != NULL && em->group == arg0) {
            for (j = 0; j < lbl_804083F0; j++) {
                if (lbl_80408404[j].unk102 == i) {
                    s32 tmp = j;
                    fn_8005EB80(&tmp);
                }
            }
            fn_8005ECC8(lbl_804083FC[i]);
            if (((struct AudioEmitter *)lbl_804083FC[i])->unk2A8 != 0) {
                lbl_8040AEAC--;
                lbl_804083EC[lbl_8040AEAC] = ((struct AudioEmitter *)lbl_804083FC[i])->unk2A8;
                ((struct AudioEmitter *)lbl_804083FC[i])->unk2A8 = 0;
            }
            lbl_804083FC[i] = NULL;
            lbl_804085D8--;
        }
    }
}
void fn_8006D4F0(s32 arg0)
{
    s32 prev;
    s32 old;

    if (!lbl_804086E8 && !lbl_804086EC) {
        lbl_801BB44C[2] = 1 - lbl_801BB44C[2];
        old = lbl_801BB44C[3];
        lbl_801BB44C[3] = lbl_801BB44C[5];
        lbl_801BB44C[5] = old;
        prev = lbl_801BB44C[3];
        fn_80044BB8(lbl_801BB44C[2]);
        if (arg0 == 1) {
            fn_80044C30(lbl_801BB44C[2], (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[prev].fields[2] * lbl_804086FC));
            fn_80044BF4(1 - lbl_801BB44C[2]);
            fn_80044C30(lbl_801BB44C[2], 0);
            lbl_801BB44C[0] = 4;
            *(f32 *)((u8 *)lbl_801BB44C + 0x18) = 1.0f;
        } else {
            if ((u32)((u16)lbl_801BB44C[0] - 5) <= 1) {
                *(f32 *)((u8 *)lbl_801BB44C + 0x18) = 1.0f - *(f32 *)((u8 *)lbl_801BB44C + 0x18);
            } else {
                *(f32 *)((u8 *)lbl_801BB44C + 0x18) = 0.0f;
            }
            fn_80044C30(lbl_801BB44C[2], (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[prev].fields[2] * *(f32 *)((u8 *)lbl_801BB44C + 0x18)));
            lbl_801BB44C[0] = (arg0 == 3) ? 6 : 5;
        }
        fn_80044D4C();
    }
}
void fn_8006C9E0(s32 arg0)
{
    if (!lbl_804086E8 && !lbl_804086EC) {
        if (arg0 >= 0 && arg0 <= lbl_804086E0 - 1 && ((struct AudioStreamState *)lbl_801BB44C)->state == 4 &&
            (((struct AudioStreamState *)lbl_801BB44C)->unk2 != arg0 || ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0)) {
            ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->unk2 = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->timer > 63) {
                s32 chan = 1 - ((struct AudioStreamState *)lbl_801BB44C)->chan;
                s32 one = 1;
                f32 fade = ((struct AudioStreamState *)lbl_801BB44C)->fadeIn;
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
                fn_80044B7C(chan);
                fn_80044668(2, chan, 3, arg0, 6, 0, 10, 12, fade, one);
                fn_80044D4C();
                ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                ((struct AudioStreamState *)lbl_801BB44C)->fadeIn = 0.0f;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 1;
            }
        }
        if (arg0 >= 0 && arg0 <= lbl_804086E0 - 1 && (u32)((u16)((struct AudioStreamState *)lbl_801BB44C)->state - 11) <= 2 &&
            (((struct AudioStreamState *)lbl_801BB44C)->curTrack != arg0 || ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0)) {
            ((struct AudioStreamState *)lbl_801BB44C)->state = 11;
            ((struct AudioStreamState *)lbl_801BB44C)->curTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->unk2 = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->timer > 63) {
                s32 chan;
                f32 fade;
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
                chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
                fade = ((struct AudioStreamState *)lbl_801BB44C)->fadeIn;
                if (!lbl_804086E8 && !lbl_804086EC) {
                    fn_80044B7C(chan);
                    fn_80044668(2, chan, 3, arg0, 6, 0, 10, 12, fade, 1);
                    fn_80044D4C();
                    ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                    ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                }
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                ((struct AudioStreamState *)lbl_801BB44C)->fadeIn = 0.0f;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 1;
            }
        }
    }
}
void fn_8006CC1C(s16 arg0, f32 fade)
{
    if (fade < 0.0f) {
        fade = lbl_801BB460[0];
    }
    if (arg0 >= 0 && arg0 <= lbl_804086E0 - 1 && (u32)((u16)((struct AudioStreamState *)lbl_801BB44C)->state - 11) <= 2) {
        if (((struct AudioStreamState *)lbl_801BB44C)->curTrack != arg0 || ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0) {
            ((struct AudioStreamState *)lbl_801BB44C)->state = 11;
            ((struct AudioStreamState *)lbl_801BB44C)->unk2 = -1;
            ((struct AudioStreamState *)lbl_801BB44C)->curTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->timer > 63) {
                s32 chan;
                s32 vol;
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
                chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
                vol = (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_804086FC);
                if (!lbl_804086E8 && !lbl_804086EC) {
                    fn_80044B7C(chan);
                    fn_80044668(2, chan, 3, arg0, 6, vol, 10, 12, fade, 1);
                    fn_80044D4C();
                    ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                    ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                }
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                ((struct AudioStreamState *)lbl_801BB44C)->fadeIn = 0.0f;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 1;
            }
        }
    } else if (arg0 >= 0 && arg0 <= lbl_804086E0 - 1) {
        s32 chan;
        s32 vol;
        ((struct AudioStreamState *)lbl_801BB44C)->state = 4;
        ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->curTrack = arg0;
        ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
        ((struct AudioStreamState *)lbl_801BB44C)->unk2 = arg0;
        ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
        chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
        vol = (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_804086FC);
        if (!lbl_804086E8 && !lbl_804086EC) {
            fn_80044B7C(chan);
            fn_80044668(2, chan, 3, arg0, 6, vol, 10, 12, fade, 1);
            fn_80044D4C();
            ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
            ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
        }
    }
}
void fn_8006CF50(s16 arg0, s16 arg1, s32 arg2)
{
    if (!lbl_804086E8 && !lbl_804086EC && arg0 >= 0 && arg0 <= lbl_804086E0 - 1) {
        ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = arg0;
        ((struct AudioStreamState *)lbl_801BB44C)->pending[1 - ((struct AudioStreamState *)lbl_801BB44C)->chan] = 6;
        fn_80044BF4(((struct AudioStreamState *)lbl_801BB44C)->chan);
        fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan, (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_80408700));
        if (((struct AudioStreamState *)lbl_801BB44C)->unk2 == arg0 && ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag == 0) {
            fn_80044BB8(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
            fn_80044C30(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan, (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_80408700));
            fn_80044D4C();
        } else {
            s32 chan = 1 - ((struct AudioStreamState *)lbl_801BB44C)->chan;
            s32 vol = (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_80408700);
            if (!lbl_804086E8 && !lbl_804086EC) {
                fn_80044B7C(chan);
                fn_80044668(2, chan, 3, arg0, 6, vol, 0, 1);
                fn_80044D4C();
                ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
            }
        }
        ((struct AudioStreamState *)lbl_801BB44C)->unk2 = -1;
        ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->fade = 1.0f;
        if (arg1 == 13) {
            ((struct AudioStreamState *)lbl_801BB44C)->state = arg1;
        } else {
            if (((struct AudioStreamState *)lbl_801BB44C)->state == 0) {
                ((struct AudioStreamState *)lbl_801BB44C)->state = 12;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->state = 11;
            }
        }
        lbl_801BB468[0] = arg2;
    }
}
void fn_8006D1BC(s32 arg0, s32 arg1)
{
    if (!lbl_804086E8 && !lbl_804086EC && arg0 >= 0 && arg0 <= lbl_804086E0 - 1) {
        ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
        ((struct AudioStreamState *)lbl_801BB44C)->prevTrack = ((struct AudioStreamState *)lbl_801BB44C)->curTrack;
        ((struct AudioStreamState *)lbl_801BB44C)->curTrack = arg0;
        if (((struct AudioStreamState *)lbl_801BB44C)->state == 0 || arg1 == 1 || lbl_80408298 == -1) {
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->unk2 == arg0) {
                ((struct AudioStreamState *)lbl_801BB44C)->chan = 1 - ((struct AudioStreamState *)lbl_801BB44C)->chan;
            }
            fn_80044B7C(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
            if (((struct AudioStreamState *)lbl_801BB44C)->unk2 == arg0 && ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag == 0) {
                fn_80044BB8(((struct AudioStreamState *)lbl_801BB44C)->chan);
                fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan, (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_804086FC));
                fn_80044D4C();
            } else {
                s32 chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
                s32 vol = (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[arg0].fields[2] * lbl_804086FC);
                if (!lbl_804086E8 && !lbl_804086EC) {
                    fn_80044B7C(chan);
                    fn_80044668(2, chan, 3, arg0, 6, vol, 0, 1);
                    fn_80044D4C();
                    ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                    ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                }
            }
            ((struct AudioStreamState *)lbl_801BB44C)->fade = 1.0f;
            ((struct AudioStreamState *)lbl_801BB44C)->state = 4;
        } else {
            ((struct AudioStreamState *)lbl_801BB44C)->chan = 1 - ((struct AudioStreamState *)lbl_801BB44C)->chan;
            ((struct AudioStreamState *)lbl_801BB44C)->pending[((struct AudioStreamState *)lbl_801BB44C)->chan] = 0;
            if (((struct AudioStreamState *)lbl_801BB44C)->unk2 == arg0 && ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag == 0) {
                ((struct AudioStreamState *)lbl_801BB44C)->state = (arg1 == 3) ? 9 : 7;
                fn_80044BB8(((struct AudioStreamState *)lbl_801BB44C)->chan);
                fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan, 0);
                fn_80044D4C();
            } else {
                s32 chan;
                if (arg1 == 3) {
                    ((struct AudioStreamState *)lbl_801BB44C)->state = 10;
                } else {
                    ((struct AudioStreamState *)lbl_801BB44C)->state = 8;
                }
                chan = ((struct AudioStreamState *)lbl_801BB44C)->chan;
                if (!lbl_804086E8 && !lbl_804086EC) {
                    fn_80044B7C(chan);
                    fn_80044668(2, chan, 3, arg0, 6, 0, 0, 1);
                    fn_80044D4C();
                    ((struct AudioStreamState *)lbl_801BB44C)->lastChan = chan;
                    ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                }
            }
            ((struct AudioStreamState *)lbl_801BB44C)->fade = 0.0f;
        }
        ((struct AudioStreamState *)lbl_801BB44C)->unk2 = -1;
        ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag = 0;
    }
}
void fn_8006C748(u32 *arg0, u32 *arg1, char *arg2)
{
    char buf[1024];
    u32 end;
    u32 saved;
    u32 i;
    s32 j;
    s32 count;
    u32 base;
    u32 savedEnd = *arg1;

    base = (*arg0 + 3) & ~3u;
    *arg0 = base;
    lbl_8040AEEC = (s16 *)base;
    *arg0 = base + 0x200;

    for (i = 0; i < 256; i++) {
        u32 crc = i << 24;
        for (j = 0; j < 8; j++) {
            u32 bit = crc >> 31;
            crc <<= 1;
            if (bit) {
                crc ^= 0x04C11DB7;
            }
        }
        lbl_803C3B24[i] = crc;
    }

    for (j = 255; j >= 0; j--) {
        lbl_8040AEEC[j] = -1;
    }

    lbl_804086C8 = 0;
    lbl_804086D0 = 0;
    for (count = 0; count < lbl_804086E0; count++) {
        lbl_803D0724[count] = ((struct AudioRequestEntry *)lbl_804086DC)[count];
        lbl_803D0724[count].fields[3] = count;
        NuStrCpy(lbl_802B15E4[count], (const char *)lbl_803D0724[count].fields[0]);
        NuStrCat(lbl_802B15E4[count], ".wav");
        lbl_803D0724[count].fields[0] = (s32)lbl_802B15E4[count];
        lbl_804086C8++;
        lbl_804086CC++;
    }

    lbl_803D0724[count].fields[1] = 0;
    lbl_803D0724[count].fields[0] = 0;
    lbl_803D0724[count].fields[2] = 0;
    lbl_803D0724[count].fields[3] = -1;

    NuStrCatW(buf, arg2, "fpk", 0x400);
    if (NuFileClose(buf) != 0) {
        fn_80037E1C();
    }
    end = savedEnd;
    saved = *arg0;
    lbl_80408710 = fn_8009D320(buf, arg0, &end);
    while (fn_8009D414() != 0) {
        fn_80037FEC();
    }
    *arg0 = saved;
    fn_8006C65C(arg2);
    {
        u16 *mask = (u16 *)lbl_803D461C;
        ((void *(*)())memset)(mask, 0, 0x64);
    }
    for (j = 0; j < lbl_804086D0; j++) {
        if (lbl_803B6E04[j].flag17) {
            s32 bank = lbl_803B6E04[j].bankBit;
            ((u16 *)lbl_803D461C)[bank >> 4] |= 1 << (bank & 15);
        }
    }
    fn_8000759C(lbl_803D45B8, (s32)lbl_803D461C, 0x64);
}
void fn_8006D69C(f32 dt)
{
    if (dt != 0.0f) {
        switch (((struct AudioStreamState *)lbl_801BB44C)->state) {
        case 8:
        case 10:
            if (fn_80044C78(((struct AudioStreamState *)lbl_801BB44C)->chan) != 2) {
                ((struct AudioStreamState *)lbl_801BB44C)->state = 7;
            }
            break;

        case 5:
        case 6:
        case 7:
        case 9:
            if (((struct AudioStreamState *)lbl_801BB44C)->state == 9 ||
                ((struct AudioStreamState *)lbl_801BB44C)->state == 6) {
                ((struct AudioStreamState *)lbl_801BB44C)->fade += 2.0f * dt;
            } else {
                ((struct AudioStreamState *)lbl_801BB44C)->fade += dt * 0.2f;
            }
            if (((struct AudioStreamState *)lbl_801BB44C)->fade >= 1.0f) {
                ((struct AudioStreamState *)lbl_801BB44C)->fade = 1.0f;
                if ((u32)((u16)((struct AudioStreamState *)lbl_801BB44C)->state - 5) > 1) {
                    fn_80044B7C(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
                } else {
                    fn_80044BF4(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
                }
                ((struct AudioStreamState *)lbl_801BB44C)->state = 4;
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
            }
            {
                s32 vol0 = (s32)(((struct AudioStreamState *)lbl_801BB44C)->fade *
                                 (f32)((struct AudioTrackEntry *)lbl_804086DC)[((struct AudioStreamState *)lbl_801BB44C)->curTrack].fields[2] *
                                 lbl_804086FC);
                s32 vol1 = (s32)((1.0f - ((struct AudioStreamState *)lbl_801BB44C)->fade) *
                                 (f32)((struct AudioTrackEntry *)lbl_804086DC)[((struct AudioStreamState *)lbl_801BB44C)->prevTrack].fields[2] *
                                 lbl_804086FC);
                fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan, vol0);
                fn_80044C30(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan, vol1);
            }
            break;

        case 11:
        case 12:
        case 13:
            if (*(u32 *)(((struct AudioStreamState *)lbl_801BB44C)->obj + 0x88) & 0x40000000) {
                ((struct AudioStreamState *)lbl_801BB44C)->waitTimer = 0;
            } else if (((struct AudioStreamState *)lbl_801BB44C)->waitTimer <= 63) {
                ((struct AudioStreamState *)lbl_801BB44C)->waitTimer++;
            }
            if (((struct AudioStreamState *)lbl_801BB44C)->waitTimer > 8 &&
                ((struct AudioStreamState *)lbl_801BB44C)->curTrack != -1 &&
                ((struct AudioStreamState *)lbl_801BB44C)->state != 13 &&
                fn_80044C78(((struct AudioStreamState *)lbl_801BB44C)->chan) != 2 &&
                ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag == 0) {
                ((struct AudioStreamState *)lbl_801BB44C)->state = 4;
                ((struct AudioStreamState *)lbl_801BB44C)->fade = 1.0f;
                fn_80044B7C(1 - ((struct AudioStreamState *)lbl_801BB44C)->chan);
                fn_80044BB8(((struct AudioStreamState *)lbl_801BB44C)->chan);
                fn_80044C30(((struct AudioStreamState *)lbl_801BB44C)->chan,
                            (s32)((f32)((struct AudioTrackEntry *)lbl_804086DC)[((struct AudioStreamState *)lbl_801BB44C)->curTrack].fields[2] * lbl_804086FC));
                fn_80044D4C();
                ((struct AudioStreamState *)lbl_801BB44C)->timer = 0;
                ((struct AudioStreamState *)lbl_801BB44C)->unk2 = -1;
            }
            if (fn_80044C78(((struct AudioStreamState *)lbl_801BB44C)->lastChan) != 2) {
                if (((struct AudioStreamState *)lbl_801BB44C)->timer <= 127) {
                    ((struct AudioStreamState *)lbl_801BB44C)->timer++;
                }
                if (((struct AudioStreamState *)lbl_801BB44C)->timer > 64 &&
                    ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0) {
                    fn_8006C9E0(((struct AudioStreamState *)lbl_801BB44C)->unk2);
                }
            }
            break;

        case 4:
            if (fn_80044C78(((struct AudioStreamState *)lbl_801BB44C)->lastChan) != 2) {
                if (((struct AudioStreamState *)lbl_801BB44C)->timer <= 127) {
                    ((struct AudioStreamState *)lbl_801BB44C)->timer++;
                }
                if (((struct AudioStreamState *)lbl_801BB44C)->timer > 64 &&
                    ((struct AudioStreamState *)lbl_801BB44C)->pendingFlag != 0) {
                    fn_8006C9E0(((struct AudioStreamState *)lbl_801BB44C)->unk2);
                }
            }
            break;
        }
    }
}
void fn_8006DA58(s32 id)
{
    s32 bank;
    s32 bankBit;
    s32 bit;
    s32 index;
    u16 *table;
    u16 *entry;
    u16 value;

    if (id < 0)
        return;
    bank = lbl_803B6E04[id].bankBit;
    bankBit = bank;
    if ((u32)bank > 799)
        return;
    index = bank / 16;
    if (index > 49)
        return;
    bit = bankBit & 15;
    table = (u16 *)lbl_803D45B8;
    /* Keep the table base first in the indexed halfword accesses. */
    asm("" : "+r"(table));
    entry = &table[index];
    value = *entry;
    /* Schedule the halfword load before materializing the bit mask. */
    asm volatile("" : "+r"(value));
    *entry = value | (1u << bit);
}
void fn_8006B328(s32 id, void *pos_arg, f32 a, f32 b)
{
    struct nuvec_s *pos = (struct nuvec_s *)pos_arg;
    f32 savedMaxDist = 0.0f;
    f32 savedMinDist = 0.0f;
    s8 unkC;
    s16 linked;
    s32 bankBit;
    s32 flag16;
    s32 pitch;
    s32 unk30 = 0;
    f32 unk18;
    f32 unk2C;
    f32 unk34;
    f32 unk38;
    s32 vol;
    s32 volL;
    s32 volR;

    if (id != -1) {
        struct AudioNameEntry *entry = &lbl_803B6E04[id];
        if (!entry->flag18) {
            if (!entry->flag19) {
            unkC = (s8)entry->unkC;
            if (entry->linked != -1) {
                s16 start = lbl_803C3604[entry->linked].start;
                s16 count = lbl_803C3604[entry->linked].count;
                s32 idx;
                if (entry->flag16_a) {
                    idx = (s16)lbl_803C3604[entry->linked].cur++;
                    if ((s16)lbl_803C3604[entry->linked].cur >= count) {
                        lbl_803C3604[entry->linked].cur = 0;
                    }
                } else {
                    u32 r = NuRandIntPtr(&lbl_80408708);
                    lbl_80408708 = r;
                    idx = (r >> 16) % count;
                }
                id = lbl_803C3924[start + idx];
            }

            unk18 = lbl_803B6E04[id].unk18;
            unk2C = lbl_803B6E04[id].unk2C;
            unk30 = lbl_803B6E04[id].unk30;
            unk34 = lbl_803B6E04[id].unk34;
            unk38 = lbl_803B6E04[id].unk38;
            bankBit = lbl_803B6E04[id].bankBit;
            flag16 = lbl_803B6E04[id].flag16;
            pitch = (s32)(((f32)lbl_803B6E04[id].freq * 3763.0f) / 44100.0f);

            if (lbl_803B6E04[id].unk24 != 0.0f || lbl_803B6E04[id].unk28 != 0.0f) {
                savedMaxDist = lbl_80408288;
                savedMinDist = lbl_80408284;
                lbl_80408288 = (lbl_803B6E04[id].unk28 * savedMaxDist) / 15.0f;
                lbl_80408284 = lbl_803B6E04[id].unk24 * savedMinDist * 0.5f;
            }

            if (pos == NULL ||
                !(((pos->x - lbl_80313268.pos.x) * (pos->x - lbl_80313268.pos.x) +
                   (pos->y - lbl_80313268.pos.y) * (pos->y - lbl_80313268.pos.y) +
                   (pos->z - lbl_80313268.pos.z) * (pos->z - lbl_80313268.pos.z)) >
                  lbl_80408288 * lbl_80408288)) {
                if (b != 1.0f) {
                    pitch = (s32)(((f32)lbl_803B6E04[id].freq * b * 3763.0f) / 44100.0f);
                }
                if (a != 1.0f) {
                    if (a > 1.0f) {
                        a = 1.0f;
                    }
                    vol = (s32)((f32)lbl_803B6E04[id].unk12 * a);
                } else {
                    vol = lbl_803B6E04[id].unk12;
                }
                vol = (s32)((f32)vol * lbl_8040870C);
                if (lbl_803B6E04[id].unk1C != 0.0f) {
                    f32 r = fn_8000C038() * lbl_803B6E04[id].unk1C;
                    if (NuRandInt() & 1) {
                        r = r + 1.0f;
                    } else {
                        r = 1.0f - r * 0.5f;
                    }
                    pitch = (s32)((f32)pitch * r);
                    if (lbl_803B6E04[id].flag16) {
                        pitch = -pitch;
                    }
                }
                if (lbl_803B6E04[id].unk20 != 0.0f) {
                    vol = (s32)((f32)vol * (fn_8000C038() * lbl_803B6E04[id].unk20 + 1.0f));
                }
                if ((u32)bankBit <= 0x31FU) {
                    if (pos != NULL) {
                        if (flag16 != 0) {
                            fn_80044D90(pos, bankBit, vol, vol, pitch, unk2C, unk30, unk34, unk38);
                        } else if (unkC != 0) {
                            fn_80044E88(pos, bankBit, vol, vol, pitch, unk2C, unk30, unk34, unkC, unk38);
                        } else {
                            fn_80044E0C(pos, bankBit, vol, vol, pitch, unk2C, unk30, unk34, unk38);
                        }
                    } else {
                        if (unk18 < 0.0f) {
                            volL = vol;
                        } else {
                            volL = (s32)((1.0f - unk18) * (f32)vol);
                        }
                        if (unk18 > 0.0f) {
                            volR = vol;
                        } else {
                            volR = (s32)((unk18 + 1.0f) * (f32)vol);
                        }
                        if (flag16 == 0) {
                            if (unkC != 0) {
                                fn_80044B50(bankBit, volL, volR, pitch, unk2C, unk30, unk34, unkC, unk38);
                            } else {
                                fn_80044B24(bankBit, volL, volR, pitch, unk2C, unk30, unk34, unk38);
                            }
                        } else {
                            lbl_802B15D8 = lbl_80313298;
                            NuVecAdd(&lbl_802B15D8, &lbl_802B15D8, (struct nuvec_s *)((u8 *)&lbl_80313298 - 0x10));
                            fn_80044D90(&lbl_802B15D8, bankBit, volL, volR, pitch, unk2C, unk30, unk34, unk38);
                        }
                    }
                }
            }

            if (lbl_803B6E04[id].unk24 != 0.0f || lbl_803B6E04[id].unk28 != 0.0f) {
                lbl_80408284 = savedMinDist;
                lbl_80408288 = savedMaxDist;
            }
            }
        }
    }
}
void fn_80069C40(struct ParticleDef *p, s32 version, s8 arg2)
{
    struct nuvec_s dummy;
    s32 i;
    s32 val;
    s32 count;
    char buf[16];

    fn_8006F7E8(p->name, 0x10);
    p->unk10 = arg2;
    if (version <= 0x1B) {
        val = fn_8006F55C();
        if (val > 0) {
            p->unk14 = val * 0x3C;
        } else if (val < 0) {
            p->unk14 = 0x3C / -val;
        } else {
            p->unk14 = 0;
        }
    } else {
        p->unk14 = fn_8006F55C();
    }
    p->unk12 = fn_8006F55C();
    if (version <= 0x1B) {
        p->unk18 = (f32)fn_8006F55C() / 60.0f;
        p->unk1C = (f32)fn_8006F55C() / 60.0f;
        p->unk20 = (f32)fn_8006F55C() / 60.0f;
        p->unk24 = (f32)fn_8006F55C() / 60.0f;
        p->unk28 = (f32)fn_8006F55C() / 60.0f;
    } else {
        p->unk18 = fn_8006F28C();
        p->unk1C = fn_8006F28C();
        p->unk20 = fn_8006F28C();
        p->unk24 = fn_8006F28C();
        p->unk28 = fn_8006F28C();
    }
    p->unk2C = fn_8006F71C();
    p->unk2D = fn_8006F71C();
    p->unk2E = fn_8006F71C();
    p->unk2F = fn_8006F71C();
    p->unk30 = fn_8006F28C();
    if (version <= 5) {
        p->unk34 = 0.0f;
        p->unk38 = 25.0f;
    } else {
        p->unk34 = fn_8006F28C();
        p->unk38 = fn_8006F28C();
    }
    if (version <= 9) {
        p->unk3C = 0.0f;
    } else {
        p->unk3C = fn_8006F28C();
    }
    if (version <= 0x16) {
        p->unk40 = 0.0f;
    } else {
        p->unk40 = fn_8006F28C();
    }
    if (version > 0x17) {
        p->unk44 = fn_8006F28C();
    } else {
        p->unk44 = 0.5f;
    }
    if (version <= 6) {
        fn_8006F37C();
        fn_8006F37C();
    }
    p->unk48 = fn_8006F28C();
    p->unk4C = fn_8006F28C();
    p->unk50 = fn_8006F28C();
    p->unk54 = fn_8006F28C();
    if (version <= 0x11) {
        dummy.x = fn_8006F28C();
        dummy.y = fn_8006F28C();
        dummy.z = fn_8006F28C();
    }
    p->unk58 = fn_8006F28C();
    p->unk5C = fn_8006F28C();
    p->unk60 = fn_8006F28C();
    if (version <= 0x11) {
        dummy.x = fn_8006F28C();
        dummy.y = fn_8006F28C();
        dummy.z = fn_8006F28C();
    }
    if ((version == 0x12 || version == 0x13) && p->unk2C == 6) {
        p->unk54 *= 2.0f;
        p->unk60 *= 2.0f;
    }
    if (version > 0x1C) {
        p->unk64 = fn_8006F28C();
        p->unk68 = fn_8006F28C();
        p->unk6C = fn_8006F28C();
    } else {
        p->unk6C = 0.0f;
        p->unk68 = 0.0f;
        p->unk64 = 0.0f;
    }
    p->unk70 = fn_8006F28C();
    p->unk74 = fn_8006F28C();
    p->unk78 = fn_8006F28C();
    p->unk7C = fn_8006F28C();
    p->unk80 = fn_8006F28C();
    p->unk84 = fn_8006F28C();
    p->unk88 = fn_8006F28C();
    p->unk8C = fn_8006F28C();
    p->unk90 = fn_8006F28C();
    p->unk94 = fn_8006F28C();
    p->unk98 = fn_8006F28C();
    p->unk9C = fn_8006F28C();
    p->unkA0 = fn_8006F28C();
    p->unkA4 = fn_8006F28C();
    p->unkA8 = fn_8006F55C();
    p->unkAA = fn_8006F71C();
    p->unkAB = fn_8006F71C();
    p->unkAC = fn_8006F28C();
    p->unkB0 = fn_8006F28C();
    p->unkB4 = fn_8006F28C();
    p->unkB8 = fn_8006F28C();
    p->unkBC = fn_8006F28C();
    if (version > 0x20) {
        for (i = 0; i < 8; i++) {
            p->col[i].time = fn_8006F28C();
            p->col[i].r = fn_8006F71C();
            p->col[i].g = fn_8006F71C();
            p->col[i].b = fn_8006F71C();
            fn_8006F71C();
        }
    } else {
        for (i = 0; i < 8; i++) {
            p->col[i].time = fn_8006F28C();
            p->col[i].r = (s8)fn_8006F28C();
            p->col[i].g = (s8)fn_8006F28C();
            p->col[i].b = (s8)fn_8006F28C();
        }
    }
    for (i = 0; i < 8; i++) {
        p->arr100[i].time = fn_8006F28C();
        p->arr100[i].val = fn_8006F28C();
    }
    if (version <= 0x14) {
        p->unk140 = 0.125f;
        p->unk144 = 0.125f;
    } else {
        p->unk140 = fn_8006F28C();
        p->unk144 = fn_8006F28C();
    }
    p->unk148 = fn_8006F28C();
    p->unk14C = fn_8006F28C();
    for (i = 0; i < 8; i++) {
        p->arr150[i].time = fn_8006F28C();
        p->arr150[i].val = fn_8006F28C();
    }
    for (i = 0; i < 8; i++) {
        p->arr190[i].time = fn_8006F28C();
        p->arr190[i].val = fn_8006F28C();
    }
    p->unk1D0 = fn_8006F28C();
    p->unk1D4 = fn_8006F28C();
    for (i = 0; i < 8; i++) {
        p->arr1D8[i].time = fn_8006F28C();
        p->arr1D8[i].val = fn_8006F28C();
    }
    for (i = 0; i < 8; i++) {
        p->arr218[i].time = fn_8006F28C();
        p->arr218[i].val = fn_8006F28C();
    }
    for (i = 0; i < 8; i++) {
        p->arr258[i].time = fn_8006F28C();
        p->arr258[i].val = fn_8006F28C();
    }
    p->unk298 = fn_8006F28C();
    p->unk29C = fn_8006F28C();
    p->unk2A0 = fn_8006F28C();
    p->unk2A4 = fn_8006F28C();
    if (version > 2) {
        for (i = 0; i < 8; i++) {
            p->arr2AC[i].time = fn_8006F28C();
            p->arr2AC[i].val = fn_8006F28C();
        }
        p->unk2EC = fn_8006F71C();
    } else {
        p->unk2EC = 0;
    }
    if (version > 0x10) {
        p->unk2ED = fn_8006F71C();
    } else {
        p->unk2ED = 0;
    }
    if (p->unk2E == 7) {
        p->unk2ED = 2;
    }
    if (version > 0x1E) {
        p->unk2EE = fn_8006F71C();
    } else {
        p->unk2EE = 3;
    }
    if (version > 0x1F) {
        p->unk2EF = fn_8006F71C();
        p->unk2F0 = fn_8006F28C();
        p->unk2F4 = fn_8006F28C();
        p->unk2F8 = fn_8006F28C();
    } else {
        p->unk2EF = 0;
        p->unk2F0 = 1.0f;
        p->unk2F4 = 1.0f;
        p->unk2F8 = 1.0f;
    }
    if (version > 0x1D) {
        p->unk2FC = fn_8006F28C();
        p->unk300 = fn_8006F28C();
        p->unk304 = fn_8006F28C();
        for (i = 0; i < 8; i++) {
            p->arr308[i].time = fn_8006F28C();
            p->arr308[i].val = fn_8006F28C();
        }
        for (i = 0; i < 8; i++) {
            p->arr348[i].time = fn_8006F28C();
            p->arr348[i].val = fn_8006F28C();
        }
        for (i = 0; i < 8; i++) {
            p->arr388[i].time = fn_8006F28C();
            p->arr388[i].val = fn_8006F28C();
        }
    } else {
        p->unk2FC = 1.0f;
        p->unk300 = 0.1f;
        p->unk304 = 0.0f;
        p->arr308[0].time = 0.0f;
        p->arr308[0].val = 0.0f;
        p->arr308[1].time = 1.0f;
        p->arr308[1].val = 1.0f;
        p->arr348[0].time = 0.0f;
        p->arr348[0].val = 0.0f;
        p->arr348[1].time = 1.0f;
        p->arr348[1].val = 1.0f;
        p->arr388[0].time = 0.0f;
        p->arr388[0].val = 0.0f;
        p->arr388[1].time = 1.0f;
        p->arr388[1].val = 1.0f;
    }
    for (i = 7; i >= 0; i--) {
        p->unk3C8[i] = -1;
    }
    if (version > 0x16) {
        count = fn_8006F37C();
        for (i = 0; i < count; i++) {
            fn_8006F7E8(buf, 0x10);
            p->sounds[i].id = fn_8006DDC4(buf, 0x10);
            p->sounds[i].unk4 = fn_8006F37C();
            p->sounds[i].unk8 = fn_8006F37C();
        }
        for (i = count; i < 4; i++) {
            p->sounds[i].id = -1;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (version > 10) {
                p->sounds[i].id = fn_8006F37C();
                p->sounds[i].unk4 = fn_8006F37C();
                p->sounds[i].unk8 = fn_8006F37C();
            } else {
                p->sounds[i].id = -1;
                p->sounds[i].unk4 = 0;
                p->sounds[i].unk8 = 0;
            }
        }
    }
    if (version > 0xF) {
        p->unk408 = fn_8006F37C();
        p->unk40C = fn_8006F28C();
    } else {
        p->unk408 = 0;
        p->unk40C = 0.0f;
    }
    if (version > 0x18) {
        p->unk40A = fn_8006F37C();
        p->unk414 = fn_8006F28C();
    } else {
        p->unk40A = 5;
        p->unk414 = 0.5f;
    }
    if (version > 0x19) {
        p->unk410 = fn_8006F28C();
    } else {
        p->unk410 = 0.0f;
    }
}
s32 fn_80068F14(const char *path)
{
    char nameBuf[0x14];
    struct nuvec_s vecBuf;
    char slotBuf[0x10];
    s32 version;
    s32 count;
    s32 i;
    s32 j;
    s32 extra;

    fn_8006F7E0(1);
    if (fn_8006F0BC(path, 0) == 0) {
        goto fail;
    }
    version = fn_8006F37C();
    if (version > 0xD) {
        fn_8006F1D8();
    fail:
        return 0;
    }
    count = fn_8006F37C();
    for (i = 0; i < count; i++) {
        s32 id;
        if (version == 1) {
            lbl_8039B1AC[i].id = fn_8006F37C();
        } else {
            fn_8006F7E8(nameBuf, 0x14);
            lbl_8039B1AC[i].id = fn_80069900(nameBuf);
        }
        id = lbl_8039B1AC[i].id;
        if (id != -1) {
            u8 *entries = *(u8 **)((u8 *)lbl_804085C0 + 0x24);
            void *ptr = *(void **)(entries + id * 0x50 + 0x40);
            lbl_80399DAC[i].id = *(s16 *)((u8 *)ptr + 0x40);
        } else {
            lbl_80399DAC[i].id = id;
        }
            lbl_8039B1AC[i].unk04 = fn_8006F28C();
            lbl_8039B1AC[i].unk08 = fn_8006F37C();
            if (version > 5) {
                lbl_8039B1AC[i].unk0C = fn_8006F37C();
            } else {
                lbl_8039B1AC[i].unk0C = 1;
            }
            lbl_8039B1AC[i].unk10 = fn_8006F28C();
            lbl_8039B1AC[i].unk14 = fn_8006F37C();
            if (version > 8) {
                lbl_8039B1AC[i].unk1C = fn_8006F37C();
            } else {
                lbl_8039B1AC[i].unk1C = 0;
            }
            if (version > 9) {
                lbl_8039B1AC[i].pointCount = fn_8006F37C();
            } else {
                lbl_8039B1AC[i].pointCount = 0;
            }
            lbl_8039B1AC[i].unk28 = -1;
            if (version > 5) {
                lbl_8039B1AC[i].unk12C = fn_8006F37C();
                lbl_8039B1AC[i].unk130 = fn_8006F37C();
                lbl_8039B1AC[i].unk134 = fn_8006F28C();
            } else {
                lbl_8039B1AC[i].unk12C = 0;
                lbl_8039B1AC[i].unk130 = -1;
                lbl_8039B1AC[i].unk134 = 0.0f;
            }
            if (version > 7) {
                lbl_8039B1AC[i].unk138 = fn_8006F28C();
            } else {
                lbl_8039B1AC[i].unk138 = 0.0f;
            }
            if (version > 8) {
                extra = 0;
                if (lbl_8039B1AC[i].unk1C > 8) {
                    extra = 8 - lbl_8039B1AC[i].unk1C;
                    lbl_8039B1AC[i].unk1C = 8;
                }
                for (j = 0; j < lbl_8039B1AC[i].unk1C; j++) {
                    fn_8006F7E8(lbl_8039B1AC[i].slotNames[j], 0x10);
                    lbl_8039B1AC[i].tags[j] = -1;
                    lbl_8039B1AC[i].unk1DC[j] = fn_8006F37C();
                    lbl_8039B1AC[i].unk1FC[j] = fn_8006F37C();
                    fn_8006F7E8((char *)&lbl_8039B1AC[i].offsets[j], 0xC);
                    if (version > 0xC) {
                        lbl_8039B1AC[i].unk27C[j] = fn_8006F55C();
                        lbl_8039B1AC[i].unk28C[j] = fn_8006F55C();
                    } else {
                        lbl_8039B1AC[i].unk27C[j] = 0;
                        lbl_8039B1AC[i].unk28C[j] = 0;
                    }
                }
                for (j = 0; j < extra; j++) {
                    fn_8006F7E8(slotBuf, 0x10);
                    fn_8006F37C();
                    fn_8006F37C();
                    fn_8006F7E8((char *)&vecBuf, 0xC);
                    if (version > 0xC) {
                        fn_8006F55C();
                        fn_8006F55C();
                    }
                }
            } else if (version > 6) {
                fn_8006F7E8(lbl_8039B1AC[i].slotNames[0], 0x10);
                lbl_8039B1AC[i].tags[0] = -1;
                lbl_8039B1AC[i].unk1DC[0] = fn_8006F37C();
                lbl_8039B1AC[i].unk1FC[0] = fn_8006F37C();
                if (lbl_8039B1AC[i].slotNames[0][0] != '\0') {
                    lbl_8039B1AC[i].unk1C = 1;
                }
            }
            if (version > 4) {
                lbl_8039B1AC[i].unk24 = fn_8006F37C();
            } else {
                lbl_8039B1AC[i].unk24 = 0;
            }
            extra = 0;
            if (lbl_8039B1AC[i].unk14 > 8) {
                extra = 8 - lbl_8039B1AC[i].unk14;
                lbl_8039B1AC[i].unk14 = 8;
            }
            lbl_8039B1AC[i].unk18 = 0;
            for (j = 0; j < lbl_8039B1AC[i].unk14; j++) {
                fn_8006F7E8((char *)&lbl_8039B1AC[i].unk2C[j], 0xC);
                lbl_8039B1AC[i].unk8C[j] = fn_8006F28C();
                if (version > 2) {
                    fn_8006F7E8((char *)&lbl_8039B1AC[i].unkAC[j], 0xC);
                } else {
                    memset(&lbl_8039B1AC[i].unkAC[j], 0, 0xC);
                }
                if (version > 3) {
                    lbl_8039B1AC[i].unk10C[j] = fn_8006F37C();
                } else if (j < lbl_8039B1AC[i].unk14 - 1) {
                    lbl_8039B1AC[i].unk10C[j] = 2;
                } else {
                    lbl_8039B1AC[i].unk10C[j] = 0;
                }
                lbl_8039B1AC[i].unk18 += lbl_8039B1AC[i].unk10C[j];
            }
            for (j = 0; j < extra; j++) {
                fn_8006F7E8((char *)&vecBuf, 0xC);
                fn_8006F28C();
                if (version > 2) {
                    fn_8006F7E8((char *)&vecBuf, 0xC);
                }
                if (version > 3) {
                    fn_8006F37C();
                }
            }
            extra = 0;
            lbl_8039B1AC[i].unk29C = 0.99f;
            if (lbl_8039B1AC[i].pointCount > 8) {
                extra = 8 - lbl_8039B1AC[i].pointCount;
                lbl_8039B1AC[i].pointCount = 8;
            }
            if (version > 0xA) {
                for (j = 0; j < lbl_8039B1AC[i].pointCount; j++) {
                    fn_8006F7E8(lbl_8039B1AC[i].pointNames[j], 0x10);
                    lbl_8039B1AC[i].pointModes[j] = -1;
                    lbl_8039B1AC[i].pointTypes[j] = fn_8006F37C();
                    lbl_8039B1AC[i].pointTimes[j] = fn_8006F28C();
                    fn_8006F7E8((char *)&lbl_8039B1AC[i].points[j], 0xC);
                }
                for (j = 0; j < extra; j++) {
                    fn_8006F7E8(slotBuf, 0x10);
                    fn_8006F37C();
                    fn_8006F28C();
                    fn_8006F7E8((char *)&vecBuf, 0xC);
                }
            } else if (version == 0xA) {
                for (j = 0; j < lbl_8039B1AC[i].pointCount; j++) {
                    lbl_8039B1AC[i].pointModes[j] = (s32)fn_8006F28C();
                    lbl_8039B1AC[i].pointTypes[j] = 1;
                    lbl_8039B1AC[i].pointTimes[j] = fn_8006F28C();
                    fn_8006F7E8((char *)&lbl_8039B1AC[i].points[j], 0xC);
                }
                for (j = 0; j < extra; j++) {
                    fn_8006F28C();
                    fn_8006F28C();
                    fn_8006F7E8((char *)&vecBuf, 0xC);
                }
            }
            if (version > 0xB) {
                lbl_8039B1AC[i].unk3E0.x = fn_8006F28C();
                lbl_8039B1AC[i].unk3E0.y = fn_8006F28C();
                lbl_8039B1AC[i].unk3E0.z = fn_8006F28C();
            } else {
                lbl_8039B1AC[i].unk3E0.x = 0.0f;
                lbl_8039B1AC[i].unk3E0.y = 0.0f;
                lbl_8039B1AC[i].unk3E0.z = 0.0f;
            }
        }
        fn_8006F1D8();
        for (i = 0; i < count; i++) {
            if (lbl_8039B1AC[i].id != -1) {
                edobjConvertPathToAnim(i);
            }
        }
        {
            s32 k;
            for (k = 0; k < 64; k++) {
                struct AudioPathSlot *slot = &lbl_80399DAC[k];
                lbl_8039B1AC[k].tags[0] = -1;
                if (slot->id != -1) {
                    struct AudioAnimState *anim = slot->animation;
                    if (anim != NULL) {
                        anim->unk44 = 0.0f;
                        anim->repeating = 1;
                        anim->time = (f32)lbl_8039B1AC[k].unk24;
                        anim->playing = 0;
                        anim->backwards = 0;
                    }
                }
            }
        }
        lbl_8040AEDC = count;
        lbl_8040AEE4 = 0;
        lbl_8040AEE0 = 0;
        lbl_8040AED0 = 0;
        lbl_8040AED4 = 0;
        lbl_8040AED8 = -1;
        fn_80067294(1.0f);
        return 1;
}