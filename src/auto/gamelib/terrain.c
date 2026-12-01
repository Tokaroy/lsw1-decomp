#include "types.h"
#include "numath/numath.h"


typedef struct HVQM4AudioNode HVQM4AudioNode;
struct HVQM4AudioNode {
    HVQM4AudioNode* nextFree;
    HVQM4AudioNode* nextSend;
    u32 size;
    void* data;
};

typedef struct {
    HVQM4AudioNode* freeHead;
    HVQM4AudioNode* freeTail;
    HVQM4AudioNode* sendHead;
    HVQM4AudioNode* sendTail;
} HVQM4AudioQueue;

typedef struct HVQM4VideoNode HVQM4VideoNode;
struct HVQM4VideoNode {
    HVQM4VideoNode* nextFree;
    HVQM4VideoNode* prevFree;
    HVQM4VideoNode* nextDisplay;
    u32 size;
    void* data;
    s32 busy;
};

typedef struct {
    HVQM4VideoNode* freeHead;
    HVQM4VideoNode* displayHead;
    HVQM4VideoNode* displayTail;
} HVQM4VideoQueue;

typedef struct HVQM4DvdStream {
    u8 fileInfo[0x34];
    u32 fileLength;
    u8 unk38[4];
    void* buffer;
    u8* ringBuffer;
    u8* readPosition;
    u8* readEnd;
    s32 driveStatus;
    s32 endOffset;
    s32 limitOffset;
    s32 readOffset;
    void* bufferPos;
    s32 nextOffset;
    s32 result;
    s32 seeking;
    void (*onStatusChange)(s32, s32, s32);
    s32 callbackArg0;
    s32 callbackArg1;
} HVQM4DvdStream;

extern s32 lbl_80408388;
s32 DVDGetCommandBlockStatus(const void*);
s32 DVDClose(void*);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);
s32 OSJoinThread(void*, void*);
s32 OSResumeThread(void*);
s32 fn_8004B66C(HVQM4DvdStream*);

typedef struct HVQM4FrameSlot {
    u8 unk00[4];
    s32 ready;
    u32 unk08;
    void* data;
    HVQM4VideoNode* node;
} HVQM4FrameSlot;

typedef struct HVQM4GopHeader {
    u32 prevSize;
    u32 nextSize;
    u32 vidFrames;
    u32 audFrames;
    u32 unk10;
} HVQM4GopHeader;

typedef struct HVQM4PlayerState {
    HVQM4DvdStream* stream;
    u8 unk04[0x18];
    u32 gopCount;
    u8 unk20[0x8];
    s32 usecPerFrame;
    u32 maxFrameSize;
    u8 unk30[0xe];
    u8 flags;
    u8 unk3f;
    u8 hasAudio;
    u8 unk41[3];
    s32 audioSamples;
    u8 seq[4];
    u16 width16;
    u16 height16;
    u8 unk50[4];
    s32 width;
    s32 height;
    s32 audioRate;
    void* work;
    HVQM4VideoQueue* video;
    HVQM4AudioQueue* audio;
    void* sound;
    s32 soundTrack;
    u32 unk74;
    u8 thread[0x318];
    void* stack;
    u32 readSize;
    void* readBuffer;
    volatile s32 started;
    volatile s32 executing;
    s32 buffering;
    s32 control;
    s32 unk3ac;
    s32 unk3b0;
    s32 wait;
    s32 drop;
    volatile s32 exiting;
    u32 interlaced;
    u32 field;
    volatile u64 elapsed;
    u64 nextTime;
    u32 frameTime;
    void (*firstFrameFunc)(struct HVQM4PlayerState*, void*);
    void* firstFrameArg;
    u32 unk3e4;
    HVQM4FrameSlot* slot0;
    HVQM4FrameSlot* slot1;
    HVQM4FrameSlot* slot2;
    u8 unk3f4[0x3c];
    s32 dispNums;
    s32 sendNums;
    s32 missedFrames;
} HVQM4PlayerState;

extern u32 lbl_80408380;
extern volatile s32 lbl_8040837C;
u32 VIGetNextField(void);
s32 HVQM4DecSoundClose(void*);

extern s32 lbl_804083B0;
extern s32 lbl_8040A604;
extern s32 lbl_8040A608;

void HVQM4PlayerExBufvSetBusyFlag(u8* a, s32 b)
{
    *(s32*)(a + 20) = b;
}

void fn_8005A320(s32 a, u8* b, s32 c)
{
    lbl_804083B0 = a;
    lbl_8040A604 = b;
    *(s32*)b = 0;
    lbl_8040A608 = c;
}

void HVQM4PlayerEx1stFrameFunc(u8* a, s32 b, s32 c)
{
    *(s32*)(a + 988) = b;
    *(s32*)(a + 992) = c;
}

s32 HVQM4PlayerExCheckExecute(u8* a)
{
    return *(s32*)(a + 928);
}

s32 HVQM4PlayerExGetMicroSecPerFrame(u8* a)
{
    return *(s32*)(a + 40);
}

s32 HVQM4PlayerExGetAudioSamples(u8* a)
{
    return *(s32*)(a + 68);
}

s32 fn_8004ACE0(u8* a)
{
    return *(s32*)(a + 16);
}

s32 fn_8004ADAC(u8* a)
{
    return *(s32*)(a + 12);
}

s32 fn_8004ADB4(u8* a)
{
    return *(s32*)(a + 8);
}

s32 HVQM4PlayerExControlExit(u8* a)
{
    *(s32*)(a + 956) = 1;
    *(s32*)(a + 944) = 1;
    return 1;
}

s32 fn_8004BCB0(u8* a)
{
    return *(s32*)(a + 84);
}

s32 HVQM4BufaChkSend(void *arg0) {
    s32 interrupts;
    s32 temp_r29;

    interrupts = OSDisableInterrupts();
    temp_r29 = (*(s32 *)((s8 *)(arg0) + (8)));
    OSRestoreInterrupts(interrupts);
    return temp_r29;
}

s32 HVQM4BufaGetSendNums(void *arg0) {
    s32 interrupts;
    s32 var_r31;
    void *var_r9;

    var_r31 = 0;
    interrupts = OSDisableInterrupts();
    var_r9 = (*(void **)((s8 *)(arg0) + (8)));
    if (var_r9 != NULL) {
        do {
            var_r9 = (*(void **)((s8 *)(var_r9) + (4)));
            var_r31 += 1;
        } while (var_r9 != NULL);
    }
    OSRestoreInterrupts(interrupts);
    return var_r31;
}

s32 HVQM4BufvChkDisp(void *arg0) {
    s32 interrupts;
    s32 temp_r29;

    interrupts = OSDisableInterrupts();
    temp_r29 = (*(s32 *)((s8 *)(arg0) + (4)));
    OSRestoreInterrupts(interrupts);
    return temp_r29;
}

s32 HVQM4BufvGetDispNums(void *arg0) {
    s32 interrupts;
    s32 var_r31;
    void *var_r9;

    var_r31 = 0;
    interrupts = OSDisableInterrupts();
    var_r9 = (*(void **)((s8 *)(arg0) + (4)));
    if (var_r9 != NULL) {
        do {
            var_r9 = (*(void **)((s8 *)(var_r9) + (8)));
            var_r31 += 1;
        } while (var_r9 != NULL);
    }
    OSRestoreInterrupts(interrupts);
    return var_r31;
}

void HVQM4BufvSetFree(s32 **arg0, s32 *arg1) {
    s32 interrupts;
    s32 *temp_r11;
    s32 *temp_r9;

    interrupts = OSDisableInterrupts();
    temp_r11 = *arg0;
    if (temp_r11 == NULL) {
        (*(s32 **)((s8 *)(arg1) + (0))) = arg1;
        (*(s32 **)((s8 *)(arg1) + (4))) = arg1;
        *arg0 = arg1;
    } else {
        temp_r9 = (*(s32 **)((s8 *)(temp_r11) + (4)));
        (*(s32 **)((s8 *)(temp_r11) + (4))) = arg1;
        (*(s32 **)((s8 *)(arg1) + (0))) = temp_r11;
        (*(s32 **)((s8 *)(arg1) + (4))) = temp_r9;
        *temp_r9 = arg1;
    }
    OSRestoreInterrupts(interrupts);
}

void HVQM4BufaSetFree(HVQM4AudioQueue*, HVQM4AudioNode*);
HVQM4AudioNode* HVQM4BufaGetSend(HVQM4AudioQueue*);
HVQM4VideoNode* HVQM4BufvGetDisp(HVQM4VideoQueue*);

void HVQM4PlayerExBufaSetFree(HVQM4PlayerState* player, HVQM4AudioNode* node)
{
    HVQM4BufaSetFree(player->audio, node);
}

s32 fn_8004A578(s32, s32 *);
extern s32 lbl_80408378;

s32 HVQM4PlayerExClose(s32 arg0, s32 *arg1) {
    s32 sp8;
    s32 var_r29;

    OSJoinThread((void*)(arg0 + 0x78), &sp8);
    var_r29 = 1;
    if (fn_8004A578(arg0, arg1) == 0) {
        var_r29 = 0;
    }
    if ((s32) lbl_80408378 != 0) {
        if (arg1 != NULL) {
            *arg1 = 0xD;
        }
        var_r29 = 0;
    }
    return var_r29;
}

s32 HVQM4PlayerExStart(s32 arg0) {
    OSResumeThread((void*)(arg0 + 0x78));
    return 1;
}

void fn_80049A10(void*);

s32 fn_8004B088(HVQM4AudioQueue* queue) {
    fn_80049A10(queue);
    return 1;
}


s32 fn_8004B3EC(HVQM4VideoQueue* queue) {
    fn_80049A10(queue);
    return 1;
}

s32 fn_8004BCB8(HVQM4DvdStream* stream)
{
    return DVDGetCommandBlockStatus(stream);
}

s32 fn_8004BC1C(HVQM4DvdStream*);

s32 fn_8004BCD8(void *arg0) {
    s32 (*temp_r0)(s32, s32, s32);
    s32 temp_r3;

    if ((s32) (*(s32 *)((s8 *)(arg0) + (0x64))) == 0) {
        temp_r3 = DVDGetCommandBlockStatus(arg0);
        if (temp_r3 != (s32) (*(s32 *)((s8 *)(arg0) + (0x4C)))) {
            temp_r0 = (*(s32 (**)(s32, s32, s32))((s8 *)(arg0) + (0x6C)));
            (*(s32 *)((s8 *)(arg0) + (0x4C))) = temp_r3;
            if (temp_r0 != NULL) {
                temp_r0((*(s32 *)((s8 *)(arg0) + (0x70))), (*(s32 *)((s8 *)(arg0) + (0x74))), temp_r3);
            }
        }
        return 1;
    }
    return 0;
}

void fn_8004BDD0(void *arg0) {
    s32 (*temp_r0)(s32, s32, s32);
    s32 temp_r3;

    temp_r3 = DVDGetCommandBlockStatus(arg0);
    if (temp_r3 != (s32) (*(s32 *)((s8 *)(arg0) + (0x4C)))) {
        temp_r0 = (*(s32 (**)(s32, s32, s32))((s8 *)(arg0) + (0x6C)));
        (*(s32 *)((s8 *)(arg0) + (0x4C))) = temp_r3;
        if (temp_r0 != NULL) {
            temp_r0((*(s32 *)((s8 *)(arg0) + (0x70))), (*(s32 *)((s8 *)(arg0) + (0x74))), temp_r3);
        }
    }
}

f32 NuCosApprox(s32);
f32 NuSinApprox(s32);
f32 NuFsqrt(f32);

typedef struct nuvec_s terrainvec_s;

typedef struct terrainpoly_s {
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
    f32 min_z;
    f32 max_z;
    terrainvec_s verts[4];
    terrainvec_s normal;
    terrainvec_s normal2;
    u8 unk60;
    u8 unk61;
    u8 flags;
    u8 unk63;
} terrainpoly_s;

typedef struct terrainnode_s {
    terrainvec_s origin;
    u8 pad0c[0x20];
    s32 unk2c;
    s16 index;
    u8 pad32[6];
} terrainnode_s;

typedef struct terrainsphere_s {
    terrainvec_s pos;
    f32 rad;
} terrainsphere_s;

typedef struct terrainwall_s {
    u16 count;
    u8 unk2;
    u8 flags;
    terrainvec_s pts[1];
} terrainwall_s;

typedef struct terrainwallpt_s {
    terrainvec_s pos;
    u8 unk_c;
    u8 unk_d;
    u8 unk_e;
    u8 unk_f;
} terrainwallpt_s;

typedef struct NUTERRAININDEXEDENTRY_s {
    u8 pad00[0x40];
    u32 active;
    u8 pad44[4];
    s16 compactIndex;
    u8 pad4A[2];
    s32 unk4c;
    u8 pad50[0x18];
    s32 *unk68;
} TerrainIndexedEntry;

typedef struct NUTERRAINTRACKEDENTRY_s {
    u32 active;
    s16 index;
    u8 pad06[0x12];
} TerrainTrackedEntry;

typedef struct terrainhdr_s {
    terrainnode_s *nodes;
    u8 pad004[0x64];
    TerrainIndexedEntry *indexedEntries;
    u8 pad06C[0xDC];
    terrainwall_s *walls;
    s16 compactCount;
    u8 pad14E[2];
    s32 remapCount;
    u8 pad154[0x44];
    TerrainTrackedEntry trackedEntries[64];
    u8 pad798[0x1400];
    s16 remapStart;
    s16 remapLength;
    u8 pad1B9C[0x18];
    s16 *remap;
    u8 pad1BB8[0x89E4];
    s32 indexedCount;
} terrainhdr_s;

typedef struct terrainscan_s {
    u8 pad00[4];
    terrainvec_s saved_start;
    terrainvec_s saved_delta;
    terrainvec_s start;
    terrainvec_s delta;
    u8 unk34;
    s8 unk35;
    u8 pad36[6];
    f32 horiz_dist;
    u8 pad40[4];
    f32 rotationX;
    f32 rotationY;
    f32 len;
    f32 rad;
    f32 rad_sq;
    f32 field58;
    f32 unk5c;
    u8 pad60[4];
    f32 unk64;
    f32 field68;
    s16 unk6c;
    u8 pad6e[2];
    terrainvec_s pos;
    terrainvec_s end_pos;
    u8 type;
    u8 pad89;
    s16 unk8a;
    u8 pad8c[4];
    terrainpoly_s *hit_poly;
    terrainpoly_s *poly;
    f32 best_t;
    u8 pad9c[4];
    f32 fieldA0;
    f32 unk_a4;
    terrainvec_s norm;
    terrainvec_s scaledDirection;
    u8 padc0[0x3c];
    terrainvec_s local_verts[4];
    u8 pad12c[0x1c];
    s32 inline_list[1];
} terrainscan_s;

extern terrainscan_s *lbl_8040AE5C;
extern terrainhdr_s *lbl_8040AE4C;
extern s32 *lbl_8040A5F4;
extern s32 lbl_8040A588;
extern s32 lbl_8040A5CC;
extern s32 lbl_8040A5D0;
extern s32 lbl_8040839C;
extern u8 *lbl_804083A0;
extern terrainwallpt_s *lbl_8040A5B4;
extern s32 lbl_8040A5B8;
extern s32 lbl_8040A5BC;
extern s32 lbl_8040A5E8;
extern terrainsphere_s lbl_802B13B4[];

s32 fn_80052590(terrainpoly_s *, f32, f32, f32, f32);
void fn_80052CAC(void);

s32 fn_8000AE18(f32, f32);

void fn_8004F164(void)
{
  lbl_8040AE5C->rotationY = (f32)fn_8000AE18(lbl_8040AE5C->delta.x, lbl_8040AE5C->delta.z);
  lbl_8040AE5C->rotationX = (f32)fn_8000AE18(-lbl_8040AE5C->delta.y, NuFsqrt(lbl_8040AE5C->delta.x * lbl_8040AE5C->delta.x + lbl_8040AE5C->delta.z * lbl_8040AE5C->delta.z));
  lbl_8040AE5C->len = NuFsqrt(lbl_8040AE5C->delta.z * lbl_8040AE5C->delta.z + (lbl_8040AE5C->delta.x * lbl_8040AE5C->delta.x + lbl_8040AE5C->delta.y * lbl_8040AE5C->delta.y));
}

void fn_8004F590(void *arg0)
{
  f32 temp_f11;
  f32 *new_var3;
  f32 temp_f12;
  f32 temp_f13;
  f32 temp_f13_2;
  f32 temp_f1;
  f32 temp_f29;
  f32 *new_var;
  s8 *new_var2;
  f32 temp_f30;
  f32 temp_f31;
  new_var2 = (s8 *) arg0;
  temp_f29 = NuSinApprox((s32) (-(*((f32 *) (((s8 *) lbl_8040AE5C) + 0x44)))));
  temp_f30 = NuCosApprox((s32) (-(*((f32 *) (((s8 *) lbl_8040AE5C) + 0x44)))));
  temp_f31 = NuSinApprox((s32) (-(*((f32 *) (((s8 *) lbl_8040AE5C) + 0x48)))));
  temp_f1 = NuCosApprox((s32) (-(*((f32 *) (((s8 *) lbl_8040AE5C) + 0x48)))));
  temp_f11 = (*((f32 *) (((s8 *) arg0) + 0))) - (*((f32 *) (((s8 *) lbl_8040AE5C) + 0x1C)));
  temp_f12 = *((f32 *) (new_var2 + 4));
  temp_f13 = (*((f32 *) (new_var2 + 8))) - (*((f32 *) (((s8 *) lbl_8040AE5C) + 0x24)));
  new_var3 = (f32 *) (((s8 *) lbl_8040AE5C) + 0x20);
  new_var = (f32 *) (((s8 *) lbl_8040AE5C) + 0x50);
  if (!temp_f11)
  {
  }
  *((f32 *) (((s8 *) arg0) + 0)) = (f32) ((temp_f13 * temp_f31) + (temp_f11 * temp_f1));
  temp_f13_2 = (temp_f13 * temp_f1) - (temp_f11 * temp_f31);
  *((f32 *) (((s8 *) arg0) + 8)) = (f32) ((((temp_f12 + (*new_var)) - (*new_var3)) * temp_f29) + (temp_f13_2 * temp_f30));
  *((f32 *) (((s8 *) arg0) + 4)) = (f32) ((((temp_f12 + (*new_var)) - (*new_var3)) * temp_f30) - (temp_f13_2 * temp_f29));
}

s32 HVQM4PlayerExControlCheckNormal(void *arg0) {
    return (*(s32 *)((s8 *)(arg0) + (0x3A8))) == 0;
}

void HVQM4BufaSetSend(void *arg0, void *arg1) {
    s32 interrupts = OSDisableInterrupts();
    if ((void *) (*(void **)((s8 *)(arg0) + (8))) == NULL) {
        (*(void **)((s8 *)(arg0) + (8))) = arg1;
        (*(void **)((s8 *)(arg0) + (0xC))) = arg1;
    } else {
        (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (0xC)))) + (4))) = arg1;
        (*(void **)((s8 *)(arg0) + (0xC))) = arg1;
    }
    (*(s32 *)((s8 *)(arg1) + (4))) = 0;
    OSRestoreInterrupts(interrupts);
}

void HVQM4BufvSetDisp(void *arg0, void *arg1) {
    s32 interrupts = OSDisableInterrupts();
    if ((void *) (*(void **)((s8 *)(arg0) + (4))) == NULL) {
        (*(void **)((s8 *)(arg0) + (4))) = arg1;
        (*(void **)((s8 *)(arg0) + (8))) = arg1;
    } else {
        (*(void **)((s8 *)((*(void **)((s8 *)(arg0) + (8)))) + (8))) = arg1;
        (*(void **)((s8 *)(arg0) + (8))) = arg1;
    }
    (*(s32 *)((s8 *)(arg1) + (8))) = 0;
    OSRestoreInterrupts(interrupts);
}

HVQM4VideoNode* fn_8004ACF0(HVQM4PlayerState* player)
{
    HVQM4VideoNode* node;
    HVQM4VideoNode* next;

    if (player->buffering) {
        return NULL;
    }
    if (lbl_80408378 != 0) {
        while ((node = HVQM4BufvGetDisp(player->video)) != NULL) {
            node->busy = 0;
        }
    } else {
        node = HVQM4BufvGetDisp(player->video);
        if (node != NULL && player->drop) {
            while ((next = HVQM4BufvGetDisp(player->video)) != NULL) {
                node->busy = 0;
                node = next;
            }
        }
        if (node == NULL) {
            player->missedFrames++;
        }
    }
    return node;
}

HVQM4AudioNode* fn_8004ADE0(HVQM4PlayerState* player)
{
    HVQM4AudioNode* node;
    HVQM4AudioNode* next;

    if (player->buffering || !player->started || player->audio == NULL) {
        return NULL;
    }
    if (lbl_80408378 != 0) {
        while ((node = HVQM4BufaGetSend(player->audio)) != NULL) {
            HVQM4BufaSetFree(player->audio, node);
        }
    } else {
        node = HVQM4BufaGetSend(player->audio);
        if (node != NULL && player->drop) {
            while ((next = HVQM4BufaGetSend(player->audio)) != NULL) {
                HVQM4BufaSetFree(player->audio, node);
                node = next;
            }
        }
    }
    return node;
}

s32 fn_8004A578(s32 state, s32* error)
{
    HVQM4PlayerState* player = (HVQM4PlayerState*)state;
    s32 success = 1;
    s32 interrupts;

    if (player->readBuffer != NULL) {
        fn_80049A10(player->readBuffer);
        player->readBuffer = NULL;
        player->readSize = 0;
    }
    if (player->stream != NULL) {
        if (fn_8004BCB8(player->stream) == -1) {
            if (error != NULL) {
                *error = 12;
            }
            success = 0;
        }
        fn_8004BC1C(player->stream);
        player->stream = NULL;
    }
    if (player->work != NULL) {
        fn_80049A10(player->work);
        player->work = NULL;
    }
    if (player->video != NULL) {
        fn_8004B3EC(player->video);
        player->video = NULL;
    }
    if (player->audio != NULL) {
        fn_8004B088(player->audio);
        player->audio = NULL;
    }
    if (player->sound != NULL) {
        HVQM4DecSoundClose(player->sound);
        player->sound = NULL;
    }
    if (player->stack != NULL) {
        fn_80049A10(player->stack);
        player->stack = NULL;
    }
    fn_80049A10(player);
    interrupts = OSDisableInterrupts();
    if (lbl_8040837C > 0) {
        lbl_8040837C--;
    }
    OSRestoreInterrupts(interrupts);
    return success;
}

s32 fn_8004AEB4(HVQM4PlayerState* player)
{
    HVQM4AudioNode* audio;
    HVQM4VideoNode* video;
    s32 interrupts = OSDisableInterrupts();
    s32 decrementInterrupts;

    if (player->control) {
        if (player->audio != NULL) {
            while ((audio = HVQM4BufaGetSend(player->audio)) != NULL) {
                HVQM4BufaSetFree(player->audio, audio);
            }
        }
        while ((video = HVQM4BufvGetDisp(player->video)) != NULL) {
            video->busy = 0;
        }
        player->buffering = 1;
    }
    player->control = 0;
    OSRestoreInterrupts(interrupts);

    player->drop = 0;
    decrementInterrupts = OSDisableInterrupts();
    if (player->wait > 0) {
        player->wait--;
    }
    OSRestoreInterrupts(decrementInterrupts);
    return 1;
}

s32 fn_8004B8F0(s32, s32, HVQM4DvdStream*);

s32 fn_8004BAB4(HVQM4DvdStream* stream, u32 offset)
{
    s32 status;
    u32 delta;
    u32 block;
    u32 start;
    void (*cb)(s32, s32, s32);
    volatile HVQM4DvdStream* v = stream;

    if (v->result == -1) {
        return 0;
    }
    if (offset == v->limitOffset) {
        return 1;
    }
    if ((u32)v->nextOffset > offset && offset >= (u32)v->limitOffset) {
        delta = offset - v->limitOffset;
        return (fn_8004B8F0(0, delta, stream) ^ delta) == 0;
    } else {
        stream->seeking = 1;
        if (stream->result == 0) {
            do {
                status = DVDGetCommandBlockStatus(stream);
                if (status != stream->driveStatus) {
                    cb = stream->onStatusChange;
                    stream->driveStatus = status;
                    if (cb != NULL) {
                        cb(stream->callbackArg0, stream->callbackArg1, status);
                    }
                }
            } while (stream->result == 0);
        }
        stream->seeking = 0;
        block = offset / 98304;
        start = block * 0x18000;
        v->limitOffset = start;
        v->readOffset = 0;
        v->nextOffset = start;
        *(s32*)((u8*)stream + 0x44) = (s32)stream->ringBuffer + (block * 0x18000) % 2162688;
        if (v->result == 2) {
            v->result = 1;
        }
        delta = offset % 98304;
    }
    return (fn_8004B8F0(0, delta, stream) ^ delta) == 0;
}

void fn_8004BD4C(s32 length, HVQM4DvdStream* stream)
{
    volatile HVQM4DvdStream* state = stream;

    fn_8004BDD0(stream);
    if (stream->result == 0) {
        if (length < 0) {
            stream->result = -1;
        } else if (length == state->readOffset - state->nextOffset) {
            if (lbl_80408388 != 0) {
                stream->result = -1;
            } else {
                state->nextOffset = state->readOffset;
                fn_8004B66C(stream);
            }
        }
    }
}

void HVQM4BufaSetFree(HVQM4AudioQueue* queue, HVQM4AudioNode* node)
{
    s32 interrupts = OSDisableInterrupts();

    if (queue->freeHead == NULL) {
        queue->freeHead = node;
        queue->freeTail = node;
    } else {
        queue->freeTail->nextFree = node;
        queue->freeTail = node;
    }
    node->nextFree = NULL;
    OSRestoreInterrupts(interrupts);
}

HVQM4AudioNode* HVQM4BufaGetFree(HVQM4AudioQueue* queue)
{
    s32 interrupts = OSDisableInterrupts();
    HVQM4AudioNode* node = queue->freeHead;
    HVQM4AudioNode* next;

    if (node != NULL) {
        do {
            next = node->nextFree;
            if (next == NULL) {
                queue->freeTail = next;
            }
            queue->freeHead = next;
        } while (0);
        node->nextFree = NULL;
    }
    OSRestoreInterrupts(interrupts);
    return node;
}

HVQM4AudioNode* HVQM4BufaGetSend(HVQM4AudioQueue* queue)
{
    s32 interrupts = OSDisableInterrupts();
    HVQM4AudioNode* node = queue->sendHead;
    HVQM4AudioNode* next;

    if (node != NULL) {
        do {
            next = node->nextSend;
            if (next == NULL) {
                queue->sendTail = next;
            }
            queue->sendHead = next;
        } while (0);
        node->nextSend = NULL;
    }
    OSRestoreInterrupts(interrupts);
    return node;
}

HVQM4VideoNode* HVQM4BufvGetDisp(HVQM4VideoQueue* queue)
{
    s32 interrupts = OSDisableInterrupts();
    HVQM4VideoNode* node = queue->displayHead;
    HVQM4VideoNode* next;

    if (node != NULL) {
        do {
            next = node->nextDisplay;
            if (next == NULL) {
                queue->displayTail = next;
            }
            queue->displayHead = next;
        } while (0);
        node->nextDisplay = NULL;
    }
    OSRestoreInterrupts(interrupts);
    return node;
}

static inline void unlinkFreeVideoNode(HVQM4VideoNode* node)
{
    node->prevFree->nextFree = node->nextFree;
    node->nextFree->prevFree = node->prevFree;
}

HVQM4VideoNode* HVQM4BufvGetFree(HVQM4VideoQueue* queue)
{
    HVQM4VideoNode* result = NULL;
    s32 interrupts = OSDisableInterrupts();
    HVQM4VideoNode* node = queue->freeHead;

    if (node != NULL) {
        do {
            if (node->busy == 0) {
                result = node;
                if (result == queue->freeHead) {
                    if (result->nextFree == result) {
                        queue->freeHead = NULL;
                    } else {
                        queue->freeHead = result->nextFree;
                        unlinkFreeVideoNode(result);
                    }
                } else {
                    unlinkFreeVideoNode(result);
                }
                node->prevFree = NULL;
                node->nextFree = NULL;
                break;
            }
            node = node->nextFree;
        } while (node != queue->freeHead);
    }
    OSRestoreInterrupts(interrupts);
    return result;
}

s32 fn_8004BC1C(HVQM4DvdStream* stream)
{
    s32 status;
    void (*onStatusChange)(s32, s32, s32);
    HVQM4DvdStream* state;
    u8* fileInfo;
    const void* commandBlock = stream;

    for (;;) {
        status = DVDGetCommandBlockStatus(commandBlock);
        state = stream;
        if (status != state->driveStatus) {
            onStatusChange = state->onStatusChange;
            state->driveStatus = status;
            if (onStatusChange != NULL) {
                onStatusChange(state->callbackArg0, state->callbackArg1, status);
            }
        }
        fileInfo = state->fileInfo;
        if (state->result != 0) {
            break;
        }
        commandBlock = fileInfo;
    }

    DVDClose(fileInfo);
    fn_80049A10(stream->buffer);
    fn_80049A10(stream);
    return lbl_80408388 == 0;
}

void* NuFmvNgc_Alloc(s32);
void* memset();
void DCFlushRange(void*, u32);
s32 DVDOpen(const char*, void*);

HVQM4DvdStream* fn_8004B79C(const char* path, void (*onStatusChange)(s32, s32, s32),
                            s32 callbackArg0, s32 callbackArg1)
{
    HVQM4DvdStream* stream;
    volatile HVQM4DvdStream* state;
    s32 initial = lbl_80408388;
    u8* readBase;
    u32 fileLength;
    s32 status;
    void (*callback)(s32, s32, s32);

    if (initial != 0) {
        return NULL;
    }
    stream = NuFmvNgc_Alloc(0x80);
    if (stream == NULL) {
        return NULL;
    }
    stream->buffer = NuFmvNgc_Alloc(0x210080);
    if (stream->buffer == NULL) {
        goto freeStream;
    }
    stream->ringBuffer = (u8*)(((u32)stream->buffer + 0x40) & ~0x3f);
    memset(stream->ringBuffer, 0, 0x210000);
    DCFlushRange(stream->ringBuffer, 0x210000);
    if (!DVDOpen(path, stream)) {
        goto freeBuffer;
    }
    state = stream;
    stream->driveStatus = initial;
    state->limitOffset = initial;
    readBase = stream->ringBuffer;
    state->readOffset = initial;
    fileLength = stream->fileLength;
    state->nextOffset = initial;
    state->seeking = initial;
    stream->onStatusChange = onStatusChange;
    stream->callbackArg0 = callbackArg0;
    stream->callbackArg1 = callbackArg1;
    stream->readEnd = readBase + 0x210000;
    stream->result = 1;
    stream->endOffset = fileLength;
    stream->readPosition = readBase;
    if (fn_8004B66C(stream)) {
        goto poll;
    }

freeBuffer:
    fn_80049A10(stream->buffer);
freeStream:
    fn_80049A10(stream);
    return NULL;

poll:
    status = DVDGetCommandBlockStatus(stream);
    if (status != stream->driveStatus) {
        callback = stream->onStatusChange;
        stream->driveStatus = status;
        if (callback != NULL) {
            callback(stream->callbackArg0, stream->callbackArg1, status);
        }
    }
    return stream;
}

extern s16 lbl_801BA620[];
extern s16 lbl_801BA820[];
extern s16 lbl_801BAA20[];
extern s16 lbl_801BAC20[];
extern u8 lbl_801BAE20[];

void fn_8004BE2C(u8* src, u32* dst, u32 width, u32 height)
{
    u8* y0 = src;
    u8* u = y0 + width * height;
    u8* v = u + (width >> 1) * (height >> 1);
    u8* y1 = y0 + width;
    u32* out = dst;
    u32* out2 = dst + 4;
    u8* clamp = lbl_801BAE20;
    s16* tabR = lbl_801BA620;
    s16* tabGU = lbl_801BA820;
    s16* tabGV = lbl_801BAA20;
    s16* tabB = lbl_801BAC20;
    u32 y;

    for (y = 0; y < height; y += 2) {
        u32 x;
        for (x = 0; x < width; x += 4) {
            s32 r, g, b;
            u32 p0, p1;
            u32 uval, vval;

            vval = v[0];
            uval = u[0];
            r = tabR[vval] + 0x40;
            g = tabGU[uval] + tabGV[vval] + 0x40;
            b = tabB[uval] + 0x40;

            p1 = y0[1];
            p0 = y0[0];
            out[0] = 0xFF000000 | (clamp[p0 + r] << 16) | 0xFF00 | clamp[p1 + r];
            out[8] = (clamp[p0 + g] << 24) | (clamp[p0 + b] << 16) |
                     (clamp[p1 + g] << 8) | clamp[p1 + b];

            p1 = y1[1];
            p0 = y1[0];
            out[2] = 0xFF000000 | (clamp[p0 + r] << 16) | 0xFF00 | clamp[p1 + r];
            out[10] = (clamp[p0 + g] << 24) | (clamp[p0 + b] << 16) |
                      (clamp[p1 + g] << 8) | clamp[p1 + b];

            vval = v[1];
            uval = u[1];
            v += 2;
            u += 2;
            r = tabR[vval] + 0x40;
            g = tabGU[uval] + tabGV[vval] + 0x40;
            b = tabB[uval] + 0x40;

            p1 = y0[3];
            p0 = y0[2];
            y0 += 4;
            out[1] = 0xFF000000 | (clamp[p0 + r] << 16) | 0xFF00 | clamp[p1 + r];
            out[9] = (clamp[p0 + g] << 24) | (clamp[p0 + b] << 16) |
                     (clamp[p1 + g] << 8) | clamp[p1 + b];

            p1 = y1[3];
            p0 = y1[2];
            y1 += 4;
            out[3] = 0xFF000000 | (clamp[p0 + r] << 16) | 0xFF00 | clamp[p1 + r];
            out[11] = (clamp[p0 + g] << 24) | (clamp[p0 + b] << 16) |
                      (clamp[p1 + g] << 8) | clamp[p1 + b];

            out += 16;
        }
        {
            u32* tmp = out;
            out = out2;
            out2 = tmp;
        }
        y0 = y1;
        y1 += width;
    }
    DCFlushRange(dst, width * height * 4);
}

s32 fn_8005241C(terrainvec_s *p, f32 r) {
    f32 sum_r;
    f32 r_sq;
    f32 d_sq;
    f32 dz;
    f32 t;

    if (p->z < -lbl_8040AE5C->rad - r) {
        return 0;
    }
    sum_r = lbl_8040AE5C->rad + r;
    if (p->z > sum_r + lbl_8040AE5C->len) {
        return 0;
    }
    r_sq = sum_r * sum_r;
    d_sq = p->x * p->x + p->y * p->y;
    if (d_sq > r_sq) {
        return 0;
    }
    dz = NuFsqrt(r_sq - d_sq);
    t = p->z - dz;
    if (t < 0.0f || t > lbl_8040AE5C->len) {
        d_sq += p->z * p->z;
        if (d_sq < r_sq) {
            dz = 1.0f / NuFsqrt(d_sq);
            lbl_8040AE5C->type = 20;
            lbl_8040AE5C->best_t = 0.0f;
            lbl_8040AE5C->norm.x = -p->x * dz;
            lbl_8040AE5C->norm.y = -p->y * dz;
            lbl_8040AE5C->norm.z = -p->z * dz;
            return 1;
        }
        return 0;
    }
    d_sq = t / lbl_8040AE5C->len;
    if (d_sq < lbl_8040AE5C->best_t) {
        lbl_8040AE5C->type = 4;
        lbl_8040AE5C->best_t = d_sq;
        lbl_8040AE5C->norm.x = -p->x;
        lbl_8040AE5C->norm.y = -p->y;
        lbl_8040AE5C->norm.z = -dz;
        return 1;
    }
    return 0;
}

s32 fn_80052224(s32 idx) {
    f32 d_sq;
    f32 dz;
    f32 t;

    if (lbl_8040AE5C->local_verts[idx].z < -lbl_8040AE5C->rad) {
        return 0;
    }
    if (lbl_8040AE5C->local_verts[idx].z > lbl_8040AE5C->rad + lbl_8040AE5C->len) {
        return 0;
    }
    d_sq = lbl_8040AE5C->local_verts[idx].x * lbl_8040AE5C->local_verts[idx].x +
           lbl_8040AE5C->local_verts[idx].y * lbl_8040AE5C->local_verts[idx].y;
    if (d_sq > lbl_8040AE5C->rad_sq) {
        return 0;
    }
    dz = NuFsqrt(lbl_8040AE5C->rad_sq - d_sq);
    t = lbl_8040AE5C->local_verts[idx].z - dz;
    if (t < 0.0f || t > lbl_8040AE5C->len) {
        d_sq += lbl_8040AE5C->local_verts[idx].z * lbl_8040AE5C->local_verts[idx].z;
        if (d_sq < lbl_8040AE5C->rad_sq) {
            f32 pen;
            d_sq = NuFsqrt(d_sq);
            pen = d_sq - lbl_8040AE5C->rad;
            if (pen < lbl_8040AE5C->best_t) {
                terrainpoly_s *poly = lbl_8040AE5C->poly;
                dz = (lbl_8040AE5C->pos.x - poly->verts[idx].x) * poly->normal.x +
                     (lbl_8040AE5C->pos.y - poly->verts[idx].y) * poly->normal.y +
                     (lbl_8040AE5C->pos.z - poly->verts[idx].z) * poly->normal.z;
                if (dz > 0.0f) {
                    dz = 1.0f / d_sq;
                    lbl_8040AE5C->best_t = pen;
                    lbl_8040AE5C->type = 19;
                    lbl_8040AE5C->norm.x = -lbl_8040AE5C->local_verts[idx].x * dz;
                    lbl_8040AE5C->norm.y = -lbl_8040AE5C->local_verts[idx].y * dz;
                    lbl_8040AE5C->norm.z = -lbl_8040AE5C->local_verts[idx].z * dz;
                    return 1;
                }
            }
        }
        return 0;
    }
    d_sq = t / lbl_8040AE5C->len;
    if (d_sq < lbl_8040AE5C->best_t) {
        lbl_8040AE5C->type = 3;
        lbl_8040AE5C->best_t = d_sq;
        lbl_8040AE5C->norm.x = -lbl_8040AE5C->local_verts[idx].x;
        lbl_8040AE5C->norm.y = -lbl_8040AE5C->local_verts[idx].y;
        lbl_8040AE5C->norm.z = -dz;
        return 1;
    }
    return 0;
}

void fn_8005592C(void);
extern const f32 lbl_8019510C[];
extern const f32 lbl_80195110[];
extern const f32 lbl_80195114[];

s32 fn_80056A38(u8 *flags)
{
    terrainscan_s *motion;
    f32 scale;
    f32 threshold;
    s32 mode;

    fn_8005592C();
    motion = lbl_8040AE5C;
    mode = motion->type;
    switch (mode) {
        case 0:
            flags[0] = mode;
            lbl_8040AE5C->start.x += lbl_8040AE5C->delta.x;
            lbl_8040AE5C->start.y += lbl_8040AE5C->delta.y;
            lbl_8040AE5C->start.z += lbl_8040AE5C->delta.z;
            return 0;

        case 1:
        case 2:
        case 3:
        case 4:
            motion->best_t -= motion->fieldA0;
            if (motion->best_t < lbl_8019510C[0]) {
                motion->best_t = lbl_8019510C[0];
            }

            threshold = lbl_80195110[0];
            scale = lbl_8040AE5C->best_t;
            lbl_8040AE5C->start.x += lbl_8040AE5C->delta.x * scale;
            lbl_8040AE5C->start.y += lbl_8040AE5C->delta.y * scale;
            lbl_8040AE5C->start.z += lbl_8040AE5C->delta.z * scale;
            if (lbl_8040AE5C->scaledDirection.y < threshold) {
                flags[0] = 0;
            } else {
                flags[0] = 1;
                flags[1] = 1;
                lbl_8040AE5C->start.y += lbl_8040AE5C->norm.y * lbl_80195114[0];
            }
            return 0;

        case 17:
        case 18:
        case 19:
        case 20:
            return 1;
    }
    return 1;
}

extern void (*fn_80009948(char *file, s32 line))(char *, ...);
extern char lbl_80194C94[];
extern char lbl_80194D84[];
extern u8 *lbl_804083A4;
extern u8 *lbl_8040A5F0;

void fn_8005A338(u8 **cursor, u8 **limit)
{
    u8 *end = *limit;
    u8 *secondStart;
    u8 *thirdStart;
    u8 *regionEnd;
    u8 *fourthStart;
    u8 *previous;

    if (lbl_804083A0 == NULL) {
        lbl_804083A0 = *cursor;
    }
    previous = lbl_804083A4;
    secondStart = *cursor + 0xC800;
    *cursor = secondStart;
    if (previous == NULL) {
        lbl_804083A4 = secondStart;
    }
    previous = lbl_8040A5F0;
    thirdStart = secondStart + 0xC800;
    *cursor = thirdStart;
    if (previous == NULL) {
        lbl_8040A5F0 = thirdStart;
    }
    previous = (u8 *)lbl_8040A5B4;
    fourthStart = thirdStart + 0x2000;
    *cursor = fourthStart;
    if (previous == NULL) {
        lbl_8040A5B4 = (terrainwallpt_s *)fourthStart;
    }
    regionEnd = fourthStart + 0x600;
    *cursor = regionEnd;
    if (regionEnd > end) {
        fn_80009948(lbl_80194C94, 0x665)(lbl_80194D84);
    }
}

extern u8 lbl_802B1504[];
extern u8 lbl_802B1565[];
extern u8 lbl_802B1566[];
extern u8 lbl_802B1567[];
extern u8 *lbl_8040A594;
extern s32 lbl_8040A5A0;

void fn_8005592C(void)
{
    s32 mode = lbl_8040AE5C->type;
    terrainpoly_s *source;
    s32 index;
    u8 flag;

    switch (mode) {
        case 1:
        case 2:
        case 3:
        case 4:
            break;

        case 17:
        case 18:
        case 19:
        case 20:
            break;

        case 0:
            return;

        default:
            return;
    }
    if (lbl_8040AE5C->unk6c == -1) {
        return;
    }

    source = lbl_8040AE5C->hit_poly;
    if (source != NULL) {
        flag = source->unk60;
        if (flag != 0) {
            lbl_802B1504[0x60] = flag;
        }
        flag = lbl_8040AE5C->hit_poly->unk61;
        if (flag != 0) {
            lbl_802B1565[0] = flag;
        }
        flag = lbl_8040AE5C->hit_poly->flags;
        if (flag != 0) {
            lbl_802B1566[0] = flag;
        }
        flag = lbl_8040AE5C->hit_poly->unk63;
        if (flag != 0) {
            lbl_802B1567[0] = flag;
        }
    }
    index = lbl_8040AE5C->unk6c;
    lbl_8040A594 = lbl_802B1504;
    lbl_8040A5A0 = index;
}

extern const f32 lbl_801950CC[];
extern u32 lbl_8040AE6C;

void fn_800559FC(void)
{
    terrainscan_s *motion;
    terrainvec_s *direction;
    f32 sinX;
    f32 cosX;
    f32 cosY;
    f32 sinY;
    f32 rotatedZ;
    f32 inverseLength;
    f32 x;
    f32 y;
    f32 z;
    f32 unit;

    fn_8005592C();
    switch ((s32)lbl_8040AE5C->type) {
        case 4:
        case 20:
            lbl_8040AE6C |= 4;
            /* fall through */
        case 2:
        case 3:
        case 18:
        case 19:
            motion = lbl_8040AE5C;
            direction = &motion->norm;
            sinX = NuSinApprox((s32)motion->rotationX);
            rotatedZ = direction->y * sinX
                     + direction->z * NuCosApprox((s32)lbl_8040AE5C->rotationX);
            cosX = NuCosApprox((s32)lbl_8040AE5C->rotationX);
            direction->y = direction->y * cosX
                         - direction->z * NuSinApprox((s32)lbl_8040AE5C->rotationX);
            cosY = NuCosApprox((s32)lbl_8040AE5C->rotationY);
            direction->z = rotatedZ * cosY
                         - motion->norm.x * NuSinApprox((s32)lbl_8040AE5C->rotationY);
            sinY = NuSinApprox((s32)lbl_8040AE5C->rotationY);
            motion->norm.x = rotatedZ * sinY
                                 + motion->norm.x * NuCosApprox((s32)lbl_8040AE5C->rotationY);

            if ((lbl_8040AE5C->type & 0x10) == 0) {
                f32 directionScale = lbl_8040AE5C->field58;
                lbl_8040AE5C->norm.x *= directionScale;
                lbl_8040AE5C->norm.y *= directionScale;
                lbl_8040AE5C->norm.z *= directionScale;
            }
            /* fall through */
        case 1:
        case 17:
            unit = lbl_801950CC[0];
            if (lbl_8040AE5C->unk5c == unit) {
                lbl_8040AE5C->scaledDirection.x = lbl_8040AE5C->norm.x;
                lbl_8040AE5C->scaledDirection.y =
                lbl_8040AE5C->norm.y;
                lbl_8040AE5C->scaledDirection.z = lbl_8040AE5C->norm.z;
                return;
            }
            y = lbl_8040AE5C->norm.y;
            x = lbl_8040AE5C->norm.x;
            z = lbl_8040AE5C->norm.z;
            inverseLength = unit / NuFsqrt(z * z + (x * x + y * y * lbl_8040AE5C->field68));
            lbl_8040AE5C->scaledDirection.x = lbl_8040AE5C->norm.x * inverseLength;
            lbl_8040AE5C->scaledDirection.y =
                lbl_8040AE5C->norm.y * lbl_8040AE5C->unk64 * inverseLength;
            lbl_8040AE5C->scaledDirection.z = lbl_8040AE5C->norm.z * inverseLength;
            return;
    }
}

typedef struct NUTERRAINPLANARADJUSTMENT_s {
    struct nuvec_s vector;
    f32 fieldC;
    f32 limit;
} TerrainPlanarAdjustment;

extern TerrainPlanarAdjustment *lbl_8040A5C0;

void fn_80058F04(const struct nuvec_s *axis, struct nuvec_s *offset)
{
    TerrainPlanarAdjustment *adjustment = lbl_8040A5C0;
    f32 vectorZ = adjustment->vector.z;
    f32 vectorX = adjustment->vector.x;
    f32 axisX = axis->x;
    f32 axisZ = axis->z;
    f32 limit = adjustment->limit;
    f32 along = vectorX * axisX + vectorZ * axisZ;
    f32 across = vectorX * axisZ - vectorZ * axisX;
    f32 lower;
    f32 acrossScale;
    f32 acrossLimit;

    if (along > limit) {
        along = limit;
    }
    lower = -limit;
    if (along < lower) {
        along = lower;
    }
    acrossScale = 0.2f;
    acrossLimit = limit * acrossScale;
    if (across > acrossLimit) {
        across = acrossLimit;
    }
    acrossLimit = lower * acrossScale;
    if (across < acrossLimit) {
        across = acrossLimit;
    }

    offset->x -= (along * axisX + across * axisZ) - vectorX;
    offset->z -= (along * axis->z - across * axis->x) - adjustment->vector.z;
    adjustment->vector.x = along * axis->x + across * axis->z;
    adjustment->vector.z = along * axis->z - across * axis->x;
}

s32 fn_8005A160(s32 index)
{
    s32 i;
    s32 remapIndex;

    if (index < 0 || index >= lbl_8040AE4C->indexedCount ||
        lbl_8040AE4C->indexedEntries[index].active == 0) {
        return 0;
    }

    lbl_8040AE4C->compactCount--;
    lbl_8040AE4C->remapCount--;
    lbl_8040AE4C->indexedEntries[
        lbl_8040AE4C->nodes[lbl_8040AE4C->compactCount].index].compactIndex =
        lbl_8040AE4C->indexedEntries[index].compactIndex;
    lbl_8040AE4C->nodes[lbl_8040AE4C->indexedEntries[index].compactIndex] =
        lbl_8040AE4C->nodes[lbl_8040AE4C->compactCount];
    lbl_8040AE4C->nodes[lbl_8040AE4C->compactCount].unk2c = -1;
    lbl_8040AE4C->indexedEntries[index].active = 0;

    for (i = 0, remapIndex = lbl_8040AE4C->remapStart;
         i < lbl_8040AE4C->remapLength;
         i++, remapIndex++) {
        if (lbl_8040AE4C->remap[remapIndex] == lbl_8040AE4C->compactCount) {
            lbl_8040AE4C->remap[remapIndex] = lbl_8040AE4C->remap[lbl_8040AE4C->remapCount];
            break;
        }
    }

    lbl_8040AE4C->remapLength--;
    for (i = 0; i < 64; i++) {
        if (lbl_8040AE4C->trackedEntries[i].index == index) {
            lbl_8040AE4C->trackedEntries[i].active = 0;
        }
    }
    return 1;
}

typedef struct TerrainFileChunk {
    s16 chunk_count;
    u16 version;
    s32 data_word_count;
    struct nuvec_s origin;
    s16 chunk_type;
    u16 field_0x16;
    u8 pad_0x18[0x14];
    s32 field_0x2c;
    u8 pad_0x30[2];
    u16 field_0x32;
} TerrainFileChunk;

typedef struct TerrainGroup {
    struct nuvec_s origin;
    void *data;
    u8 pad_0x10[0x18];
    s32 field_0x28;
    s32 chunk_type;
    u16 field_0x30;
    u16 field_0x32;
    u8 pad_0x34[4];
} TerrainGroup;

typedef struct TerrainSpatialNode {
    u16 point_count;
    u16 pad_0x02;
    struct nuvec_s points[1];
} TerrainSpatialNode;

typedef struct TerrSet {
    TerrainGroup *groups;
    u8 pad_0x04[0x144];
    TerrainSpatialNode *spatial_nodes;
    u16 pad_0x14c;
    u16 file_version;
} TerrSet;

extern void (*fn_80009970(char *file, s32 line))(char *, ...);
extern s32 NuFileLoadBuffer(char *path, void *buf, s32 max_size);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern char lbl_80194CC4[];
extern char lbl_80194CD4[];
extern char lbl_80194CDC[];
extern char lbl_80194CF0[];
extern char lbl_80194CF8[];
extern void *lbl_8040A5EC;

s32 ReadTerrain(char *base_path, s32 first_group, s16 **buffer, TerrSet *terrain)
{
    char path[100];
    register s32 loaded asm("r29");
    s16 *file_start;
    TerrainFileChunk *chunks;
    s32 group_count;
    s32 i;
    TerrainSpatialNode *node;

    loaded = 0;
    lbl_8040A5EC = (void *)loaded;
    fn_80009970(lbl_80194C94, 0x5D1)(lbl_80194CC4, buffer);

    strcpy(path, base_path);
    strcat(path, lbl_80194CD4);
    loaded = NuFileLoadBuffer(path, *buffer, 0x7FFFFFFF);
    fn_80009970(lbl_80194C94, 0x5D9)(lbl_80194CDC, path, loaded);
    if (loaded == 0) {
        strcpy(path, base_path);
        strcat(path, lbl_80194CF0);
        loaded = NuFileLoadBuffer(path, *buffer, 0x7FFFFFFF);
        fn_80009970(lbl_80194C94, 0x5F6)(lbl_80194CDC, path, loaded);
        if (loaded == 0) {
            return -1;
        }
    }

    file_start = *buffer;
    group_count = 0;
    chunks = (TerrainFileChunk *)(file_start + *(s32 *)file_start);
    *buffer = file_start + 2;

    for (i = 0; i < chunks[0].chunk_count; i++) {
        if (chunks[i].field_0x16 == 0x1CA) {
            fn_80009970(lbl_80194C94, 0x606)(lbl_80194CF8, path);
        }
    }

    terrain->file_version = chunks[0].version;
    terrain->spatial_nodes = NULL;

    for (i = 0; i < chunks[0].chunk_count; i++) {
        if (chunks[i].chunk_type <= 1) {
            if (chunks[i].chunk_type >= 0) {
                goto chunk_group;
            }
            goto chunk_next;
        } else if (chunks[i].chunk_type == 2) {
            goto chunk_spatial;
        } else if (chunks[i].chunk_type == 3) {
            goto chunk_crash;
        }
        goto chunk_next;
chunk_group:
        group_count++;
        terrain->groups[first_group].field_0x32 = chunks[i].field_0x32;
        terrain->groups[first_group].chunk_type = chunks[i].chunk_type;
        terrain->groups[first_group].field_0x30 = chunks[i].field_0x16;
        terrain->groups[first_group].origin.x = chunks[i].origin.x;
        terrain->groups[first_group].origin.y = chunks[i].origin.y;
        terrain->groups[first_group].origin.z = chunks[i].origin.z;
        terrain->groups[first_group].data = *buffer;
        terrain->groups[first_group].field_0x28 = chunks[i].field_0x2c;
        first_group++;
        goto chunk_next;
chunk_spatial:
        if (*(s32 *)(*buffer) == 0x12345678) {
            *(TerrainSpatialNode **)(*buffer) = terrain->spatial_nodes;
            terrain->spatial_nodes = (TerrainSpatialNode *)((u8 *)(*buffer) + 4);
            terrain->spatial_nodes->point_count--;
        }
        goto chunk_next;
chunk_crash:
        lbl_8040A5EC = *buffer;
chunk_next:
        *buffer += chunks[i].data_word_count;
    }

    node = terrain->spatial_nodes;
    while (node != NULL) {
        s32 idx;
        for (idx = 0; idx < node->point_count; idx += 16) {
            if (node->points[idx].y != 2147483648.0f) {
                if (idx + 15 < node->point_count) {
                    f32 min_x = node->points[idx].x;
                    f32 max_x = min_x;
                    f32 min_z = node->points[idx].z;
                    f32 max_z = min_z;
                    s32 j;
                    for (j = idx + 1; j <= idx + 16; j++) {
                        if (node->points[j].x < min_x) {
                            min_x = node->points[j].x;
                        }
                        if (node->points[j].x > max_x) {
                            max_x = node->points[j].x;
                        }
                        if (node->points[j].z < min_z) {
                            min_z = node->points[j].z;
                        }
                        if (node->points[j].z > max_z) {
                            max_z = node->points[j].z;
                        }
                    }
                    node->points[idx].y = min_x;
                    node->points[idx + 1].y = max_x;
                    node->points[idx + 2].y = min_z;
                    node->points[idx + 3].y = max_z;
                } else {
                    node->points[idx].y = 2147483648.0f;
                }
            }
        }
        node = ((TerrainSpatialNode **)node)[-1];
    }

    return group_count;
}

void fn_8004F240(terrainpoly_s *poly)
{
    volatile f32 distBefore[4];
    volatile f32 distAfter[4];
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;
    f32 rotZ;

    sinX = NuSinApprox((s32)(-lbl_8040AE5C->rotationX));
    cosX = NuCosApprox((s32)(-lbl_8040AE5C->rotationX));
    sinY = NuSinApprox((s32)(-lbl_8040AE5C->rotationY));
    cosY = NuCosApprox((s32)(-lbl_8040AE5C->rotationY));

    distBefore[0] =
        (poly->verts[0].x - lbl_8040AE5C->pos.x) * (poly->verts[0].x - lbl_8040AE5C->pos.x) +
        (poly->verts[0].y - lbl_8040AE5C->pos.y) * (poly->verts[0].y - lbl_8040AE5C->pos.y) +
        (poly->verts[0].z - lbl_8040AE5C->pos.z) * (poly->verts[0].z - lbl_8040AE5C->pos.z);

    distBefore[1] =
        (poly->verts[1].x - lbl_8040AE5C->pos.x) * (poly->verts[1].x - lbl_8040AE5C->pos.x) +
        (poly->verts[1].y - lbl_8040AE5C->pos.y) * (poly->verts[1].y - lbl_8040AE5C->pos.y) +
        (poly->verts[1].z - lbl_8040AE5C->pos.z) * (poly->verts[1].z - lbl_8040AE5C->pos.z);

    distBefore[2] =
        (poly->verts[2].x - lbl_8040AE5C->pos.x) * (poly->verts[2].x - lbl_8040AE5C->pos.x) +
        (poly->verts[2].y - lbl_8040AE5C->pos.y) * (poly->verts[2].y - lbl_8040AE5C->pos.y) +
        (poly->verts[2].z - lbl_8040AE5C->pos.z) * (poly->verts[2].z - lbl_8040AE5C->pos.z);

    distBefore[3] =
        (poly->verts[3].x - lbl_8040AE5C->pos.x) * (poly->verts[3].x - lbl_8040AE5C->pos.x) +
        (poly->verts[3].y - lbl_8040AE5C->pos.y) * (poly->verts[3].y - lbl_8040AE5C->pos.y) +
        (poly->verts[3].z - lbl_8040AE5C->pos.z) * (poly->verts[3].z - lbl_8040AE5C->pos.z);

    {
        f32 px = lbl_8040AE5C->pos.x;
        f32 pz = lbl_8040AE5C->pos.z;
        f32 py = lbl_8040AE5C->pos.y;
        f32 dx0 = poly->verts[0].x - px;
        f32 dz0 = poly->verts[0].z - pz;
        f32 dx1, dz1, dx2, dz2;

        lbl_8040AE5C->local_verts[0].x = dz0 * sinY + dx0 * cosY;
        rotZ = dz0 * cosY - dx0 * sinY;
        lbl_8040AE5C->local_verts[0].y = (poly->verts[0].y - py) * cosX - rotZ * sinX;
        lbl_8040AE5C->local_verts[0].z = (poly->verts[0].y - py) * sinX + rotZ * cosX;

        dx1 = poly->verts[1].x - px;
        dz1 = poly->verts[1].z - pz;
        lbl_8040AE5C->local_verts[1].x = dz1 * sinY + dx1 * cosY;
        rotZ = dz1 * cosY - dx1 * sinY;
        lbl_8040AE5C->local_verts[1].y = (poly->verts[1].y - py) * cosX - rotZ * sinX;
        lbl_8040AE5C->local_verts[1].z = (poly->verts[1].y - py) * sinX + rotZ * cosX;

        dx2 = poly->verts[2].x - px;
        dz2 = poly->verts[2].z - pz;
        lbl_8040AE5C->local_verts[2].x = dz2 * sinY + dx2 * cosY;
        rotZ = dz2 * cosY - dx2 * sinY;
        lbl_8040AE5C->local_verts[2].y = (poly->verts[2].y - py) * cosX - rotZ * sinX;
        lbl_8040AE5C->local_verts[2].z = (poly->verts[2].y - py) * sinX + rotZ * cosX;

        if (poly->normal2.y < 65536.0f) {
            f32 dx3 = poly->verts[3].x - px;
            f32 dz3 = poly->verts[3].z - pz;
            lbl_8040AE5C->local_verts[3].x = dz3 * sinY + dx3 * cosY;
            rotZ = dz3 * cosY - dx3 * sinY;
            lbl_8040AE5C->local_verts[3].y = (poly->verts[3].y - py) * cosX - rotZ * sinX;
            lbl_8040AE5C->local_verts[3].z = (poly->verts[3].y - py) * sinX + rotZ * cosX;
        }
    }

    distAfter[0] = lbl_8040AE5C->local_verts[0].x * lbl_8040AE5C->local_verts[0].x +
                   lbl_8040AE5C->local_verts[0].y * lbl_8040AE5C->local_verts[0].y +
                   lbl_8040AE5C->local_verts[0].z * lbl_8040AE5C->local_verts[0].z;
    distAfter[1] = lbl_8040AE5C->local_verts[1].x * lbl_8040AE5C->local_verts[1].x +
                   lbl_8040AE5C->local_verts[1].y * lbl_8040AE5C->local_verts[1].y +
                   lbl_8040AE5C->local_verts[1].z * lbl_8040AE5C->local_verts[1].z;
    distAfter[2] = lbl_8040AE5C->local_verts[2].x * lbl_8040AE5C->local_verts[2].x +
                   lbl_8040AE5C->local_verts[2].y * lbl_8040AE5C->local_verts[2].y +
                   lbl_8040AE5C->local_verts[2].z * lbl_8040AE5C->local_verts[2].z;
    distAfter[3] = lbl_8040AE5C->local_verts[3].x * lbl_8040AE5C->local_verts[3].x +
                   lbl_8040AE5C->local_verts[3].y * lbl_8040AE5C->local_verts[3].y +
                   lbl_8040AE5C->local_verts[3].z * lbl_8040AE5C->local_verts[3].z;
}

extern s32 lbl_8040AE54;
extern s32 lbl_8040AE58;
extern void fn_8002782C(s32 color, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1);

void fn_8004DB9C(terrainpoly_s *poly, s32 nodeIdx)
{
    s8 colLo = (s8)(nodeIdx & ~0x7F);
    s8 colHi = (s8)(nodeIdx << 6);
    s32 i;
    f32 scale;

    lbl_8040AE54++;
    if (lbl_8040AE58 > 0 && lbl_8040AE54 != lbl_8040AE58) {
        return;
    }

    if (!(poly->normal2.y > 65535.0f)) {
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[2].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[2].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[2].z;
            f32 t = (f32)i;
            fn_8002782C(
                (colHi << 8) + colLo,
                t * (poly->verts[1].x - poly->verts[0].x) + ax,
                t * (poly->verts[1].y - poly->verts[0].y) + ay,
                t * (poly->verts[1].z - poly->verts[0].z) + az,
                t * (poly->verts[3].x - poly->verts[2].x) + bx,
                t * (poly->verts[3].y - poly->verts[2].y) + by,
                t * (poly->verts[3].z - poly->verts[2].z) + bz);
        }
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[1].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[1].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[1].z;
            f32 t = (f32)i;
            fn_8002782C(
                (colHi << 8) + colLo,
                t * (poly->verts[2].x - poly->verts[0].x) + ax,
                t * (poly->verts[2].y - poly->verts[0].y) + ay,
                t * (poly->verts[2].z - poly->verts[0].z) + az,
                t * (poly->verts[3].x - poly->verts[1].x) + bx,
                t * (poly->verts[3].y - poly->verts[1].y) + by,
                t * (poly->verts[3].z - poly->verts[1].z) + bz);
        }
    }

    scale = 0.4f;
    fn_8002782C(
        0xFF,
        lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[0].x,
        lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[0].y,
        lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[0].z,
        poly->normal.x * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[0].x),
        poly->normal.y * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[0].y),
        poly->normal.z * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[0].z));

    if (poly->normal2.y < 65536.0f) {
        fn_8002782C(
            0xFF,
            lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[3].x,
            lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[3].y,
            lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[3].z,
            poly->normal2.x * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.x + poly->verts[3].x),
            poly->normal2.y * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.y + poly->verts[3].y),
            poly->normal2.z * scale + (lbl_8040AE4C->nodes[nodeIdx].origin.z + poly->verts[3].z));
    }
}

extern void NuVec4MtxTransformVU0(struct nuvec4_s *dst, struct nuvec4_s *src, struct numtx_s *m);

void fn_8004DE90(terrainpoly_s *poly, s32 nodeIdx)
{
    struct nuvec4_s v[4];
    struct nuvec4_s n;
    s8 colLo = (s8)(nodeIdx & ~0xF);
    s8 colHi = (s8)(nodeIdx << 4);
    s32 color;
    s32 i;
    s32 *unk68;

    unk68 = lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].unk68;
    if (unk68 != NULL && !(*unk68 & 2)) {
        return;
    }

    color = 0xFF0000;
    v[0].x = poly->verts[0].x;
    v[0].y = poly->verts[0].y;
    v[0].z = poly->verts[0].z;
    v[0].w = 0.0f;
    v[1].x = poly->verts[1].x;
    v[1].y = poly->verts[1].y;
    v[1].z = poly->verts[1].z;
    v[1].w = 0.0f;
    v[2].x = poly->verts[2].x;
    v[2].y = poly->verts[2].y;
    v[2].z = poly->verts[2].z;
    v[2].w = 0.0f;
    v[3].x = poly->verts[3].x;
    v[3].y = poly->verts[3].y;
    v[3].z = poly->verts[3].z;
    v[3].w = 0.0f;
    n.x = poly->normal.x * 0.4f;
    n.y = poly->normal.y * 0.4f;
    n.z = poly->normal.z * 0.4f;
    n.w = 0.0f;

    if (poly->flags & 0x80) {
        color = 0xFFFF;
    }

    if (lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].unk4c < 0) {
        NuVec4MtxTransformVU0(&v[0], &v[0], (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
        NuVec4MtxTransformVU0(&v[1], &v[1], (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
        NuVec4MtxTransformVU0(&v[2], &v[2], (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
        NuVec4MtxTransformVU0(&v[3], &v[3], (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
        NuVec4MtxTransformVU0(&n, &n, (struct numtx_s *)lbl_8040AE4C->indexedEntries[lbl_8040AE4C->nodes[nodeIdx].index].active);
    }

    if (poly->normal2.y > 65535.0f) {
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[1].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[1].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[1].z;
            f32 t = (f32)i;
            fn_8002782C(
                color,
                ax,
                ay,
                az,
                t * (v[2].x - v[1].x) + bx,
                t * (v[2].y - v[1].y) + by,
                t * (v[2].z - v[1].z) + bz);
        }
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[1].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[1].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[1].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z;
            f32 t = (f32)i;
            fn_8002782C(
                color,
                ax,
                ay,
                az,
                t * (v[2].x - v[0].x) + bx,
                t * (v[2].y - v[0].y) + by,
                t * (v[2].z - v[0].z) + bz);
        }
    } else {
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[2].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[2].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[2].z;
            f32 t = (f32)i;
            fn_8002782C(
                color,
                t * (v[1].x - v[0].x) + ax,
                t * (v[1].y - v[0].y) + ay,
                t * (v[1].z - v[0].z) + az,
                t * (v[3].x - v[2].x) + bx,
                t * (v[3].y - v[2].y) + by,
                t * (v[3].z - v[2].z) + bz);
        }
        for (i = 0; i <= 1; i++) {
            f32 ax = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x;
            f32 ay = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y;
            f32 az = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z;
            f32 bx = lbl_8040AE4C->nodes[nodeIdx].origin.x + v[1].x;
            f32 by = lbl_8040AE4C->nodes[nodeIdx].origin.y + v[1].y;
            f32 bz = lbl_8040AE4C->nodes[nodeIdx].origin.z + v[1].z;
            f32 t = (f32)i;
            fn_8002782C(
                color,
                t * (v[2].x - v[0].x) + ax,
                t * (v[2].y - v[0].y) + ay,
                t * (v[2].z - v[0].z) + az,
                t * (v[3].x - v[1].x) + bx,
                t * (v[3].y - v[1].y) + by,
                t * (v[3].z - v[1].z) + bz);
        }
    }

    fn_8002782C(
        (colHi << 8) + colLo,
        lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x,
        lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y,
        lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z,
        lbl_8040AE4C->nodes[nodeIdx].origin.x + v[0].x + n.x,
        lbl_8040AE4C->nodes[nodeIdx].origin.y + v[0].y + n.y,
        lbl_8040AE4C->nodes[nodeIdx].origin.z + v[0].z + n.z);
}

typedef struct TerrainSkinBone_s {
    struct numtx_s m;
    struct nuvec4_s scale;
    struct nuvec4_s offset;
} TerrainSkinBone;

typedef struct TerrainSkin_s {
    struct numtx_s *m0;
    TerrainSkinBone *m1;
    struct nuvec4_s (*table)[11];
    f32 length;
    u8 pad10[8];
    s16 flags;
    s16 mirrored;
} TerrainSkin;

struct nuvec_s fn_8004E434(TerrainSkin *skin, struct nuvec_s *pos, s32 mode, f32 t)
{
    struct nuvec4_s v;
    struct nuvec4_s v2;
    struct nuvec_s out;
    struct numtx_s mtx;

    switch (mode) {
    case 1:
        v.x = pos->x;
        v.y = pos->y;
        v.z = pos->z;
        v.w = 1.0f;
        NuVec4MtxTransformVU0(&v, &v, skin->m0);
        out.x = v.x;
        out.y = v.y;
        out.z = v.z;
        return out;
    case 0:
    default:
        if (t < 0.0f) {
            t = pos->z / skin->length;
        }
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }

        v2.x = pos->x;
        v2.y = pos->y;
        v.x = pos->x;
        v.y = pos->y;
        if (skin->table != NULL) {
            t = (f32)(s32)(t * 8.0f + 0.5f) / 8.0f;
        } else {
            t = (f32)(s32)(t * 10.0f + 0.5f) / 10.0f;
        }

        v2.z = pos->z - skin->length * t;
        v.z = v2.z;
        v2.w = 1.0f;
        v.w = 1.0f;

        if (skin->table != NULL) {
            s32 idx = (s32)(t * 8.0f);
            mtx._00 = skin->table[0][idx].x;
            mtx._01 = skin->table[0][idx].y;
            mtx._02 = skin->table[0][idx].z;
            mtx._03 = skin->table[0][idx].w;
            mtx._10 = skin->table[1][idx].x;
            mtx._11 = skin->table[1][idx].y;
            mtx._12 = skin->table[1][idx].z;
            mtx._13 = skin->table[1][idx].w;
            mtx._20 = skin->table[2][idx].x;
            mtx._21 = skin->table[2][idx].y;
            mtx._22 = skin->table[2][idx].z;
            mtx._23 = skin->table[2][idx].w;
            mtx._30 = skin->table[3][idx].x;
            mtx._31 = skin->table[3][idx].y;
            mtx._32 = skin->table[3][idx].z;
            mtx._33 = skin->table[3][idx].w;
        } else {
            f32 invT = 1.0f - t;
            s32 ang = (s32)(t * 32768.0f);
            mtx._00 = (skin->m0->_00 * invT + skin->m1->m._00 * t) * (NuSinApprox(ang) * skin->m1->scale.x + 1.0f);
            mtx._01 = (skin->m0->_01 * invT + skin->m1->m._01 * t) * (NuSinApprox(ang) * skin->m1->scale.x + 1.0f);
            mtx._02 = (skin->m0->_02 * invT + skin->m1->m._02 * t) * (NuSinApprox(ang) * skin->m1->scale.x + 1.0f);
            mtx._03 = (skin->m0->_03 * invT + skin->m1->m._03 * t) * (NuSinApprox(ang) * skin->m1->scale.x + 1.0f);
            mtx._10 = (skin->m0->_10 * invT + skin->m1->m._10 * t) * (NuSinApprox(ang) * skin->m1->scale.y + 1.0f);
            mtx._11 = (skin->m0->_11 * invT + skin->m1->m._11 * t) * (NuSinApprox(ang) * skin->m1->scale.y + 1.0f);
            mtx._12 = (skin->m0->_12 * invT + skin->m1->m._12 * t) * (NuSinApprox(ang) * skin->m1->scale.y + 1.0f);
            mtx._13 = (skin->m0->_13 * invT + skin->m1->m._13 * t) * (NuSinApprox(ang) * skin->m1->scale.y + 1.0f);
            mtx._20 = (skin->m0->_20 * invT + skin->m1->m._20 * t) * (NuSinApprox(ang) * skin->m1->scale.z + 1.0f);
            mtx._21 = (skin->m0->_21 * invT + skin->m1->m._21 * t) * (NuSinApprox(ang) * skin->m1->scale.z + 1.0f);
            mtx._22 = (skin->m0->_22 * invT + skin->m1->m._22 * t) * (NuSinApprox(ang) * skin->m1->scale.z + 1.0f);
            mtx._23 = (skin->m0->_23 * invT + skin->m1->m._23 * t) * (NuSinApprox(ang) * skin->m1->scale.z + 1.0f);
            mtx._30 = NuSinApprox(ang) * skin->m1->offset.x + (skin->m0->_30 * invT + skin->m1->m._30 * t);
            mtx._31 = NuSinApprox(ang) * skin->m1->offset.y + (skin->m0->_31 * invT + skin->m1->m._31 * t);
            mtx._32 = NuSinApprox(ang) * skin->m1->offset.z + (skin->m0->_32 * invT + skin->m1->m._32 * t);
            mtx._33 = skin->m0->_33 * invT + skin->m1->m._33 * t;
        }
        NuVec4MtxTransformVU0(&v, &v, &mtx);
        break;
    }

    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    return out;
}

extern s32 lbl_801BAFA0[][4];

typedef struct TerrainSkinGroup_s {
    u8 pad00[0xC];
    void *data;
    u8 pad10[0x1C];
    s32 chunk_type;
} TerrainSkinGroup;

typedef struct TerrainBatch_s {
    s16 marker;
    s16 shape_count;
    f32 min_x;
    f32 max_x;
    f32 min_z;
    f32 max_z;
} TerrainBatch;

static inline struct nuvec_s terrain_cross(struct nuvec_s *a, struct nuvec_s *b)
{
    struct nuvec_s r;
    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    return r;
}

void SkinPlatform(TerrainSkinGroup *group, u8 *buffer, TerrainSkin *info)
{
    TerrainBatch *in;
    TerrainBatch *out;
    struct nuvec_s minB;
    struct nuvec_s maxB;
    struct nuvec_s minP;
    struct nuvec_s maxP;
    struct nuvec_s e1;
    struct nuvec_s e2;
    struct nuvec_s unused1;
    struct nuvec_s unused2;
    s32 count;
    terrainpoly_s *src;
    terrainpoly_s *dst;
    s32 v;
    f32 invLen;

    if (lbl_8040AE4C == NULL || (u32)group->chunk_type > 1U) {
        return;
    }

    in = (TerrainBatch *)group->data;
    out = (TerrainBatch *)buffer;
    while (!(in->marker & 0x8000)) {
        out->marker = in->marker;
        src = (terrainpoly_s *)(in + 1);
        dst = (terrainpoly_s *)(out + 1);
        out->shape_count = in->shape_count;
        count = in->shape_count;
        minB.x = minB.y = minB.z = 123456792.0f;
        maxB.x = maxB.y = maxB.z = -123456792.0f;
        while (count > 0) {
            v = 3;
            if (src->normal2.y > 65535.0f) {
                v = 2;
            }
            *dst = *src;
            minP.x = minP.y = minP.z = 123456792.0f;
            maxP.x = maxP.y = maxP.z = -123456792.0f;
            for (; v >= 0; v--) {
                dst->verts[v] = fn_8004E434(info, &src->verts[lbl_801BAFA0[info->mirrored][v]], info->flags, -1.0f);
                dst->verts[v].x -= info->m0->_30;
                dst->verts[v].y -= info->m0->_31;
                dst->verts[v].z -= info->m0->_32;
                if (dst->verts[v].x < minB.x) minB.x = dst->verts[v].x;
                if (dst->verts[v].x > maxB.x) maxB.x = dst->verts[v].x;
                if (dst->verts[v].y < minB.y) minB.y = dst->verts[v].y;
                if (dst->verts[v].y > maxB.y) maxB.y = dst->verts[v].y;
                if (dst->verts[v].z < minB.z) minB.z = dst->verts[v].z;
                if (dst->verts[v].z > maxB.z) maxB.z = dst->verts[v].z;
                if (dst->verts[v].x < minP.x) minP.x = dst->verts[v].x;
                if (dst->verts[v].x > maxP.x) maxP.x = dst->verts[v].x;
                if (dst->verts[v].y < minP.y) minP.y = dst->verts[v].y;
                if (dst->verts[v].y > maxP.y) maxP.y = dst->verts[v].y;
                if (dst->verts[v].z < minP.z) minP.z = dst->verts[v].z;
                if (dst->verts[v].z > maxP.z) maxP.z = dst->verts[v].z;
            }
            dst->min_x = minP.x - 0.05f;
            dst->min_y = minP.y - 0.05f;
            dst->min_z = minP.z - 0.05f;
            dst->max_x = maxP.x + 0.05f;
            dst->max_y = maxP.y + 0.05f;
            dst->max_z = maxP.z + 0.05f;
            if (src->normal2.y < 65535.0f) {
                e1.x = dst->verts[1].x - dst->verts[3].x;
                e1.y = dst->verts[1].y - dst->verts[3].y;
                e1.z = dst->verts[1].z - dst->verts[3].z;
                e2.x = dst->verts[2].x - dst->verts[3].x;
                e2.y = dst->verts[2].y - dst->verts[3].y;
                e2.z = dst->verts[2].z - dst->verts[3].z;
                dst->normal2 = terrain_cross(&e1, &e2);
                invLen = 1.0f / NuFsqrt(dst->normal2.z * dst->normal2.z + (dst->normal2.x * dst->normal2.x + dst->normal2.y * dst->normal2.y));
                dst->normal2.x *= invLen;
                dst->normal2.y *= invLen;
                dst->normal2.z *= invLen;
            }
            e1.x = dst->verts[2].x - dst->verts[0].x;
            e1.y = dst->verts[2].y - dst->verts[0].y;
            e1.z = dst->verts[2].z - dst->verts[0].z;
            e2.x = dst->verts[1].x - dst->verts[0].x;
            e2.y = dst->verts[1].y - dst->verts[0].y;
            e2.z = dst->verts[1].z - dst->verts[0].z;
            dst->normal = terrain_cross(&e1, &e2);
            invLen = 1.0f / NuFsqrt(dst->normal.z * dst->normal.z + (dst->normal.x * dst->normal.x + dst->normal.y * dst->normal.y));
            dst->normal.x *= invLen;
            dst->normal.y *= invLen;
            dst->normal.z *= invLen;
            src++;
            dst++;
            count--;
        }
        in = (TerrainBatch *)src;
        out->min_x = minB.x - 0.05f;
        out->max_x = maxB.x + 0.05f;
        out->min_z = minB.z - 0.05f;
        out->max_z = maxB.z + 0.05f;
        out = (TerrainBatch *)dst;
    }

    out->shape_count = out->marker = -1;
    group->data = buffer;
}

typedef struct HVQM4RecHeader {
    u16 type;
    u16 format;
    u32 size;
} HVQM4RecHeader;

extern void VIWaitForRetrace(void);
extern s32 fn_80049DC0(HVQM4PlayerState* player, u32 format, void* data);
extern s32 HVQM4DecSoundDecode(void* sound, HVQM4RecHeader* rec, u32 samples, const u8* src, s32 track, void* dst);

s32 fn_80049F24(HVQM4PlayerState* player, HVQM4GopHeader* gop)
{
    u32 totalRecords;
    u32 i;
    HVQM4RecHeader rec;

    if (player->exiting != 0) {
        player->unk3b0 = 1;
    }

    if (player->control == 4) {
        player->unk3b0 = 1;
    } else if (player->control == 3) {
        player->unk3b0 = 1;
    } else if (player->control == 2) {
        player->unk3b0 = 1;
    } else {
        player->unk3b0 = 0;
    }

    totalRecords = gop->vidFrames + gop->audFrames;
    for (i = 0; i < totalRecords; ) {
        u32 size;
        s32 ok;
        void* buf;

        i++;
        if (lbl_80408378 != 0) {
            return 0;
        }
        if (fn_8004B8F0((s32)&rec, sizeof(rec), player->stream) <= 0) {
            return 0;
        }

        size = rec.size;
        if (size > player->readSize) {
            u32 newSize = (size + 0x7FFF) & ~0x7FFF;
            if (player->readBuffer != NULL) {
                fn_80049A10(player->readBuffer);
                player->readBuffer = NULL;
                player->readSize = 0;
            }
            player->readBuffer = NuFmvNgc_Alloc(newSize);
            if (player->readBuffer == NULL) {
                ok = 0;
            } else {
                player->readSize = newSize;
                ok = 1;
            }
        } else {
            ok = 1;
        }
        if (!ok) {
            return 0;
        }

        buf = player->readBuffer;
        if (fn_8004B8F0((s32)buf, size, player->stream) <= 0) {
            return 0;
        }

        {
            u16 type = rec.type;
            u16 format = rec.format;
            if (type == 1) {
                HVQM4VideoNode* vnode;
                while ((vnode = HVQM4BufvGetFree(player->video)) == NULL) {
                    player->buffering = 0;
                    if (player->executing != 0) {
                        if (player->elapsed == 0 && fn_8004BCD8(player->stream) == 0) {
                            player->elapsed = 1;
                            player->started = 1;
                            if (player->firstFrameFunc != NULL) {
                                player->firstFrameFunc(player, player->firstFrameArg);
                            }
                        }
                    }
                }
                HVQM4BufvSetFree((s32**)player->video, (s32*)player->slot1->node);
                player->slot1->node = vnode;
                player->slot1->data = vnode->data;
                if (fn_80049DC0(player, format, buf) == 0) {
                    return 0;
                }
                if (player->slot1->ready == 1) {
                    player->slot1->ready = 0;
                    player->slot1->node->busy = 1;
                    HVQM4BufvSetDisp(player->video, player->slot1->node);
                } else if (player->slot0->ready == 1) {
                    player->slot0->ready = 0;
                    player->slot0->node->busy = 1;
                    HVQM4BufvSetDisp(player->video, player->slot0->node);
                } else if (player->slot0->ready == 0 && player->slot1->ready == 0 && player->slot2->ready == 1) {
                    player->slot2->ready = 0;
                    player->slot2->node->busy = 1;
                    HVQM4BufvSetDisp(player->video, player->slot2->node);
                }
            } else if (type == 0) {
                HVQM4AudioNode* anode;
                while ((anode = HVQM4BufaGetFree(player->audio)) == NULL) {
                    if (lbl_80408378 != 0) {
                        goto skip_audio;
                    }
                    VIWaitForRetrace();
                }
                {
                    u32 samples = *(u32*)buf;
                    anode->size = samples * 4;
                    HVQM4DecSoundDecode(player->sound, &rec, samples, (u8*)buf + 4, player->soundTrack, anode->data);
                    HVQM4BufaSetSend(player->audio, anode);
                }
            skip_audio:;
            }
        }

        if (i > 3 && (i & 1) == 0 && player->unk3b0 != 0) {
            break;
        }
        if ((i & 1) == 0) {
            if (player->unk3ac == 0 && player->control == 1) {
                s32 irq = OSDisableInterrupts();
                player->wait++;
                OSRestoreInterrupts(irq);
                while (player->wait > 0) {
                    if (lbl_80408378 != 0 || player->exiting != 0) {
                        player->wait = 0;
                        break;
                    }
                    VIWaitForRetrace();
                }
            }
            player->unk3ac = 0;
        }
    }

    return 1;
}

s32 fn_8004A2AC(HVQM4PlayerState* player)
{
    HVQM4GopHeader gop;
    u32 gopIndex;
    u32 gopCount;

    player->elapsed = 0;
    player->frameTime = player->usecPerFrame;
    player->nextTime = 0;
    player->exiting = 0;
    gopCount = player->gopCount;

    for (gopIndex = 0; gopIndex < gopCount && player->exiting == 0 && lbl_80408378 == 0;) {
        u32 pos = fn_8004BCB0((u8*)player->stream);
        if (fn_8004B8F0((s32)&gop, sizeof(gop), player->stream) <= 0) {
            break;
        }
        {
            u32 prevPos = pos - gop.prevSize;
            u32 nextPos = (pos + gop.nextSize) + sizeof(gop);
            u32 control = player->control;

            if (fn_80049F24(player, &gop) == 0) {
                break;
            }
            switch (control) {
            case 4:
                if (gopIndex != 0) {
                    gopIndex--;
                    fn_8004BAB4(player->stream, prevPos);
                } else {
                    player->control = 2;
                    fn_8004BAB4(player->stream, pos);
                }
                break;

            case 3:
                if (gopIndex + 1 == gopCount) {
                    player->control = 2;
                    fn_8004BAB4(player->stream, pos);
                } else {
                    fn_8004BAB4(player->stream, nextPos);
                    gopIndex++;
                }
                break;

            case 2:
                fn_8004BAB4(player->stream, pos);
                {
                    s32 irq = OSDisableInterrupts();
                    player->wait++;
                    OSRestoreInterrupts(irq);
                }
                while (player->wait > 0) {
                    if (lbl_80408378 != 0 || player->exiting != 0) {
                        player->wait = 0;
                        break;
                    }
                    VIWaitForRetrace();
                }
                break;

            default:
                gopIndex++;
                fn_8004BAB4(player->stream, nextPos);
                break;
            }
        }
    }

    if (player->slot1->ready == 1) {
        player->slot1->ready = 0;
        player->slot1->node->busy = 1;
        HVQM4BufvSetDisp(player->video, player->slot1->node);
    } else if (player->slot0->ready == 1) {
        player->slot0->ready = 0;
        player->slot0->node->busy = 1;
        HVQM4BufvSetDisp(player->video, player->slot0->node);
    } else if (player->slot0->ready == 0 && player->slot1->ready == 0 && player->slot2->ready == 1) {
        player->slot2->ready = 0;
        player->slot2->node->busy = 1;
        HVQM4BufvSetDisp(player->video, player->slot2->node);
    }

    player->dispNums = HVQM4BufvGetDispNums(player->video);
    if (player->audio == NULL) {
        player->sendNums = 0;
    } else {
        player->sendNums = HVQM4BufaGetSendNums(player->audio);
    }
    player->buffering = 0;
    if (player->started != 0) {
        while (HVQM4BufvChkDisp(player->video) != 0) {
        }
        if (player->audio != NULL) {
            while (HVQM4BufaChkSend(player->audio) != 0) {
            }
        }
    }
    player->executing = 0;
    player->started = 0;
    return 0;
}

extern void fn_8004F164(void);
extern void fn_800533F8(void);
extern void fn_800559FC(void);
extern void fn_80055C64(void *, void *, void *);
extern s32 lbl_8040A5C4;

s32 fn_80058FD8(void)
{
    terrainvec_s dir;
    s32 sp18[4];
    s32 sp28;
    s32 mode;

    switch (lbl_8040AE5C->type) {
    case 0:
        return 1;
    default:
        if (lbl_8040AE5C->scaledDirection.y >= 0.707f || lbl_8040AE5C->scaledDirection.y < -0.8f) {
            return 1;
        }
        mode = 0;
        break;
    case 2:
    case 3:
        mode = 1;
        if (lbl_8040AE5C->scaledDirection.y < 0.5f) {
            mode = 0;
        }
        break;
    }

    dir.x = NuCosApprox((s32)lbl_8040A5C0->fieldC);
    dir.y = 0.0f;
    dir.z = -NuSinApprox((s32)lbl_8040A5C0->fieldC);

    lbl_8040AE5C->saved_start.x = lbl_8040AE5C->start.x;
    lbl_8040AE5C->saved_start.y = lbl_8040AE5C->start.y;
    lbl_8040AE5C->saved_start.z = lbl_8040AE5C->start.z;
    lbl_8040AE5C->saved_delta.x = lbl_8040AE5C->delta.x;
    lbl_8040AE5C->saved_delta.y = lbl_8040AE5C->delta.y;
    lbl_8040AE5C->saved_delta.z = lbl_8040AE5C->delta.z;
    lbl_8040AE5C->delta.y = 0.0f;

    if (mode == 1) {
        lbl_8040AE5C->delta.x = lbl_8040AE5C->norm.x * lbl_8040A5C0->limit * 0.15f;
        lbl_8040AE5C->delta.z = lbl_8040AE5C->norm.z * lbl_8040A5C0->limit * 0.15f;
        lbl_8040A5C0->vector.x += lbl_8040AE5C->norm.x * lbl_8040A5C0->limit * 0.05f;
        lbl_8040A5C0->vector.z += lbl_8040AE5C->norm.z * lbl_8040A5C0->limit * 0.05f;
    } else {
        f32 d = dir.x * lbl_8040AE5C->scaledDirection.x + dir.z * lbl_8040AE5C->scaledDirection.z;
        f32 s;
        if (d == 0.0f) {
            d = (lbl_8040A5C0->vector.x * dir.x + lbl_8040A5C0->vector.z * dir.z) / lbl_8040A5C0->limit;
            if (d == 0.0f) {
                return 1;
            }
        }
        if (d < 0.0f) {
            s = -NuFsqrt(-d);
        } else {
            s = NuFsqrt(d);
        }
        lbl_8040AE5C->delta.x = s * dir.x * lbl_8040A5C0->limit + lbl_8040A5C0->vector.x;
        lbl_8040AE5C->delta.z = s * dir.z * lbl_8040A5C0->limit + lbl_8040A5C0->vector.z;
    }

    do {
        fn_8004F164();
        fn_800533F8();
        fn_800559FC();
        fn_80055C64(sp18, sp18, &sp28);
        lbl_8040A5C4--;
    } while (lbl_8040A5C4 > 0 && lbl_8040AE5C->type != 0);

    if (lbl_8040AE5C->type == 0) {
        lbl_8040AE5C->start.x += lbl_8040AE5C->delta.x;
        lbl_8040AE5C->start.y += lbl_8040AE5C->delta.y;
        lbl_8040AE5C->start.z += lbl_8040AE5C->delta.z;
    }
    lbl_8040A5C0->vector.x += lbl_8040AE5C->saved_start.x - lbl_8040AE5C->start.x;
    lbl_8040A5C0->vector.z += lbl_8040AE5C->saved_start.z - lbl_8040AE5C->start.z;
    lbl_8040AE5C->type = 1;
    lbl_8040AE5C->delta.x = lbl_8040AE5C->saved_delta.x;
    lbl_8040AE5C->delta.y = lbl_8040AE5C->saved_delta.y;
    lbl_8040AE5C->delta.z = lbl_8040AE5C->saved_delta.z;
    fn_80058F04(&dir, &lbl_8040AE5C->start);
    return 0;
}
