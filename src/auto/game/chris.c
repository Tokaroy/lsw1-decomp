#include "types.h"
#include "game/levels.h"
#include "game/turret.h"
#include "numath/nuvec.h"
#include "numath/nuvec_ps.h"

struct fn_80140918_s {
    s32 x;
    s32 y;
    s32 z;
};
extern struct fn_80140918_s lbl_801E1774[];

s32 fn_800D875C(s32, s32);
s32 fn_800D99AC();
extern f32 lbl_801AF204[];
extern f32 lbl_801AF208[];
extern f32 lbl_80408E9C;
extern f32 lbl_80409578;
extern s32 lbl_80409AC0;
extern f32 lbl_8040A794;

s32 fn_80140E78(void *);

struct CHRISBUFFER_s {
    void *entries;
    s32 capacity;
    s32 count;
};

struct CHRISLEVELDATA_s {
    u8 pad00000[0x636D0];
    struct CHRISBUFFER_s buffer;
    u8 pad636DC[0x44];
    f32 upperBound;
    f32 lowerBound;
    f32 field63728;
    f32 target;
    f32 current;
    s32 field63734;
};


struct CHRISACTION_s {
    s32 kind;
    f32 value;
};

struct CHRIS43468_s {
    f32 field00[4];
    struct CHRISACTION_s *actions;
    struct CHRISACTION_s *action;
    s32 nextAction;
    s32 actionKind;
    u8 pad20[4];
    f32 remaining;
    u8 pad28[4];
    struct CHRISLEVELDATA_s *data;
};

extern struct CHRISACTION_s lbl_801E17C0[];
extern f32 lbl_802E9B40[4];

void *memset(void *dest, int ch, unsigned int count);

struct MINIKITMESSAGE_s {
    u8 pad00[0x7E];
    s16 field7E;
    s16 field80;
};

f32 NuFmod(f32 dividend, f32 divisor);
extern f32 lbl_803E8394[];

struct CHRISLEVELENTRY_s {
    u8 pad00[0x6C];
    f32 field6C;
};

struct CHRISVALUE_s {
    f32 threshold;
    f32 value;
};

extern f32 lbl_80409B70;

struct CHRISSPLINE_s;

struct CHRISFIGHTER_s {
    struct numtx_s transform;
    u8 pad040[0x20];
    struct nuvec4_s field60;
    u8 pad070[0x10];
    struct nuvec_s field80;
    f32 field8C;
    u8 pad090[0x30];
    s32 pitch;
    s32 yaw;
    u8 pad0C8[8];
    s32 fieldD0;
    struct CHRISSPLINE_s *spline;
    f32 fieldD8;
    f32 fieldDC;
    f32 fieldE0;
    u8 pad0E4[0xC];
    f32 fieldF0;
    f32 fieldF4;
    u8 pad0F8[4];
    s16 fieldFC;
    s16 fieldFE;
    s16 field100;
    u8 pad102[6];
    s32 field108;
    s32 field10C;
    s32 enabled;
    u8 pad114[4];
    s32 field118;
    s32 field11C;
    s32 field120;
    s32 field124;
    u8 pad128[8];
};

struct CHRISWING_s {
    u8 pad000[0x30];
    struct nuvec_s position;
    u8 pad03C[4];
    struct CHRISFIGHTER_s fighters[5];
    struct nuvec_s velocity;
    f32 field63C;
    struct nuvec_s localPosition;
    u8 pad64C[4];
    struct nuvec_s nextPosition;
    u8 pad65C[0xC];
    s32 enabled;
    s32 mode;
    u8 pad670[4];
    s32 field674;
    f32 remainingTime;
    f32 speed;
};

s32 ProcessStarFighter(struct CHRISFIGHTER_s *fighter, struct CHRISBUFFER_s *buffer);
extern struct numtx_s lbl_803E0158;
extern struct nuvec_s lbl_803E0188;

void fn_8002A3A8(struct nugscn_s *scene);

struct CHRISSAVEPROGRESS_s {
    u8 pad0[0x10];
    s16 unk10[0x7F];
    u8 pad10E[2];
    struct {
        u8 pad0[2];
        u8 superkit;
        u8 unk3;
        u8 unk4;
        u8 pad5[3];
    } levels[22];
};

extern struct CHRISSAVEPROGRESS_s lbl_803E0298;
extern u8 gSuperkitTotal[];
extern u8 lbl_8040B0FF;

s32 NuStrCmp(char *a, char *b);
extern char lbl_801E1780[2][16];

struct CHRISPROGRESSCONFIG_s {
    u8 pad0[0x10];
    char *directory;
    char *file;
    u8 pad18[0x33 - 0x18];
    u8 unk33;
    u8 pad34[0x68 - 0x34];
};

extern struct CHRISPROGRESSCONFIG_s lbl_801DC074[];

s32 NuStrICmp(char *, char *);

s32 fn_800135B0(struct nuhspecial_s *);
s32 fn_8005A5F8(s32);

s32 NuSpecialFind(struct nugscn_s *, struct nuhspecial_s *, char *, s32);

struct CHRISVEC4_s {
    struct nuvec_s xyz;
    f32 w;
};

u16 fn_800B9ED4(void);
void fn_80144D64(struct nuvec_s *start, struct nuvec_s *end, s32 mode, f32 value);

s32 fn_8000ABDC(f32 a, f32 b);
void fn_8000E318(struct numtx_s *matrix, s32 angle);
void fn_8000E498(struct numtx_s *matrix, s32 angle);
void fn_8000E608(struct numtx_s *matrix, s32 angle);

extern char str_SourceFile_Chris[];
extern char str_Assert_ChrisSLevel_OutOfMem[];
extern void (*fn_80009948(char *, s32))(char *, ...);

static __inline__ void *AllocSpaceState(void **cursor, void **end, u32 size)
{
    u32 start = ((u32)*cursor + 15) & ~15u;
    *cursor = (void *)(start + size);
    if ((u32)*cursor > (u32)*end) {
        fn_80009948(str_SourceFile_Chris, 0x122B)(str_Assert_ChrisSLevel_OutOfMem);
    }
    return (void *)start;
}

s32 NuStrCpy(char *dest, char *source);
void NuStrCat(char *dest, char *source);
s32 fn_8002A4B0(u32 *buf, u32 *bufend, char *name);
extern char str_Path_LevelsDir[];
extern char lbl_801AF0DC[];
extern char str_Extension_Gsc[];

struct CHRISMINIKITOBJECT_s {
    struct nuhspecial_s special;
    struct numtx_s transform;
    u8 pad4C[0x64 - 0x4C];
    u8 variant;
    u8 pad65[2];
    u8 variantIndex; /* InitMiniKit numbers objects of each variant */
};

struct CHRISMINIRUNNERNAMES_s {
    char *names[6];
};

extern const struct CHRISMINIRUNNERNAMES_s lbl_801AF19C;
extern s32 lbl_8040B0FC;
extern char str_Path_MiniRunnerScript[];
extern char str_Format_MiniRunner[];
struct numtx_s *fn_800133FC(struct nuhspecial_s *);
s32 sprintf(char *, const char *, ...);

extern s32 lbl_804017F8[6];
extern char lbl_801E17A0[6][5];
extern char str_Format_LevelScript[];
extern char lbl_801AF0F4[];

struct ChrisBolt {
    struct numtx_s transform;
    struct CHRISVEC4_s velocity;
    f32 duration;
    u8 pad54[4];
    s32 owner;
    u8 pad5C[4];
};

struct ChrisBoltPool {
    struct ChrisBolt *bolts;
    s32 count;
    s32 next;
};

extern struct numtx_s lbl_80313268;
extern char lbl_801AF364[];
extern char lbl_801AF378[];
extern char lbl_801AF390[];
extern f32 lbl_801AF3A4[];
extern f32 lbl_801AF3A8[];

void fn_8006DCD4(const char *name, void *pos);
void *memset();

static inline struct ChrisBolt *ChrisBolt_Allocate(struct ChrisBoltPool *pool)
{
    struct ChrisBolt *start, *end, *bolt, *base;

    start = pool->bolts + pool->next;
    end = pool->bolts + pool->count;
    for (bolt = start; bolt < end; ++bolt) {
        if (bolt->duration == lbl_801AF3A4[0])
            goto found;
    }
    base = pool->bolts;
    for (bolt = base; bolt < start; ++bolt) {
        if (bolt->duration == lbl_801AF3A4[0])
            goto found;
    }
    return NULL;
found:
    pool->next = bolt - pool->bolts;
    memset(bolt, 0, sizeof(*bolt));
    return bolt;
}

struct ChrisStripMaterial {
    u8 pad0[0xCC];
    s32 fieldCC;
};

struct ChrisPoolNode {
    struct numtx_s transform;
    struct nuvec_s velocity;
    struct ChrisStripMaterial *material;
    f32 radius;
    f32 firstRadius;
    f32 lastRadius;
    u32 colour;
    u32 firstColour;
    u32 lastColour;
    f32 age;
    f32 duration;
    f32 delay;
    u16 flags;
    u8 pad76[2];
    struct ChrisPoolNode *next;
    struct ChrisPoolNode *previous;
};

struct ChrisPool {
    u16 capacity;
    u16 count;
    struct ChrisPoolNode *nodes;
    struct ChrisPoolNode *free;
    struct ChrisPoolNode *head;
    struct ChrisPoolNode *tail;
};

extern struct ChrisPoolNode **lbl_80409A60;

struct ChrisCameraPlayer {
    u8 pad000[0x6C];
    struct nuvec_s position;
    u8 pad078[0x194];
    u32 flags;
};

extern struct ChrisCameraPlayer *gPlayer1Pointer[];
extern char MenuHeader[];
extern f32 lbl_801AF5DC[];
extern f32 lbl_801AF5E0[];
extern f32 lbl_801AF5E4[];
extern f32 lbl_801AF5E8[];
extern f32 lbl_801AF5EC[];
extern f32 lbl_801AF5F0[];
extern f32 lbl_801AF5F4[];
extern f32 lbl_801AF5F8[];
extern f32 lbl_80409B5C;
extern f32 lbl_80409B60;
extern f32 lbl_80409B64;
extern f32 lbl_80409B68;
extern f32 lbl_80409B6C;

void fn_8000DDD0(struct numtx_s *transform, s32 angle);
void fn_8000E540(struct numtx_s *transform, s32 angle);
void NuVec4MtxTransformVU0(struct nuvec4_s *dest, struct nuvec4_s *src, struct numtx_s *transform);
void *fn_80059C44(struct nuvec_s *position, struct nuvec_s *delta, f32 radius, void *context);
void fn_800B02E0(void *camera, f32 amplitude, f32 duration, f32 speed);
void JudderGameCamera(void *camera, s32 mode, s32 flags, f32 duration);
f32 fn_8000C038(void);

struct ChrisSplinePoint {
    struct nuvec_s position;
    f32 value;
};

struct CHRISSPLINE_s {
    struct ChrisSplinePoint points[64];
    s32 count;
    u8 pad404[0x10];
    f32 lengths[64];
    u8 pad514[0xA];
    u16 field51E;
    s32 field520;
    s32 type;
};

extern f32 lbl_801AF3B8[];
extern f32 lbl_801AF3BC[];
extern f32 lbl_801AF3C0[];
extern f32 lbl_801AF3C4[];
extern f32 lbl_801AF3C8[];

extern struct nuvec_s lbl_801D5964;
extern const f32 lbl_801AF080[];
extern s32 lbl_80409A68;

f32 fn_8000CB50(struct nuvec4_s *v);


struct NUTURRETENTRY_s *CreateTurret(struct NUTURRET_s *turrets, char *name, u8 value)
{
    struct nuhspecial_s special;
    struct NUTURRETENTRY_s *entry = NULL;

    if (turrets != NULL && turrets->count < 32 &&
        NuSpecialFind(turrets->scene, &special, name, 1)) {
        entry = &turrets->entries[turrets->count++];
        if (entry != NULL) {
            entry->special = special;
            entry->unk72 = value;
            entry->unk60 = 1.0f;
            entry->unk64 = 70.0f;
            entry->unk68 = 50.0f;
            entry->counter = 1;
        }
    }
    return entry;
}


void fn_801407F8(struct NUTURRET_s *turrets)
{
    struct NUTURRETENTRY_s *entry;
    s32 i;

    if (turrets != NULL) {
        entry = turrets->entries;
        for (i = 0; i < turrets->count; i++, entry++)
            entry->unk6C = fn_8005A5F8(fn_800135B0(&entry->special));
    }
}


struct NUTURRETENTRY_s *FindTurret(struct NUTURRET_s *turrets, char *name)
{
    struct NUTURRETENTRY_s *entry;
    s32 i;

    if (turrets != NULL) {
        entry = turrets->entries;
        for (i = 0; i < turrets->count; i++, entry++) {
            if (NuStrICmp(name, entry->name) == 0)
                return entry;
        }
    }
    return NULL;
}


struct NUTURRETENTRY_s *fn_801408D4(struct NUTURRET_s *turrets, s32 key)
{
    struct NUTURRETENTRY_s *entry;
    s32 i;

    if (turrets != NULL) {
        entry = turrets->entries;
        for (i = 0; i < turrets->count; i++, entry++) {
            if (entry->unk6C == key)
                return entry;
        }
    }
    return NULL;
}


void fn_80140918(struct fn_80140918_s* a)
{
    lbl_801E1774[0] = *a;
}


void fn_8014093C(struct lbl_80409410_s *level)
{
    struct NUTURRET_s *turrets;
    struct NUTURRETENTRY_s *entry;
    struct NUTURRETMASK_s *mask;
    s32 i;

    if (level == NULL)
        return;
    mask = level->unk1B4;
    if (mask == NULL)
        return;
    turrets = level->turrets;
    if (turrets == NULL)
        return;

    mask->turretMask = 0;
    entry = turrets->entries;
    for (i = 0; i < turrets->count; i++, entry++) {
        if (entry->flags & 0x80)
            level->unk1B4->turretMask |= 1u << i;
    }
}


void fn_801409B4(struct ChrisPool **pool, u32 *buf, s32 unused, s32 count)
{
    struct ChrisPool *p;
    struct ChrisPoolNode *nodes;
    s32 n;
    s32 i;
    u32 ptrs;

    p = (struct ChrisPool *)((*buf + 3) & ~3);
    *buf = (u32)p + sizeof(struct ChrisPool);
    *pool = p;
    if (count < 0) {
        count = 0;
    }
    if (count > 0x40) {
        count = 0x40;
    }
    p->capacity = count;
    (*pool)->count = 0;
    n = (*pool)->capacity;
    nodes = (struct ChrisPoolNode *)((*buf + 0x7F) & ~0x7F);
    *buf = (u32)nodes + n * sizeof(struct ChrisPoolNode);
    if (nodes != NULL) {
        for (i = 1; i < n - 1; i++) {
            nodes[i].next = &nodes[i + 1];
            nodes[i].previous = &nodes[i - 1];
        }
        nodes[0].next = &nodes[1];
        nodes[0].previous = &nodes[n - 1];
        nodes[n - 1].previous = &nodes[n - 2];
        nodes[n - 1].next = &nodes[0];
    }
    ptrs = (*buf + 3) & ~3;
    *buf = ptrs + n * 4;
    lbl_80409A60 = (struct ChrisPoolNode **)ptrs;
    (*pool)->nodes = nodes;
    (*pool)->free = (*pool)->nodes;
    (*pool)->head = NULL;
    (*pool)->tail = NULL;
}


s32 LookupRippleEffectIndex(char *name)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (NuStrCmp(lbl_801E1780[i], name) == 0) {
            return i;
        }
    }
    return -1;
}


void fn_801410F4(void *arg0) {
    s32 var_r30;
    void *var_r31;

    var_r30 = 0;
    if (arg0 != NULL) {
        var_r31 = (*(void **)((s8 *)(arg0) + (0xC)));
        if (var_r30 < (s32) (*(u16 *)((s8 *)(arg0) + (2)))) {
            do {
                if (var_r31 != NULL) {
                    fn_80140E78(var_r31);
                    var_r31 = (*(void **)((s8 *)(var_r31) + (0x78)));
                }
                var_r30 += 1;
            } while (var_r30 < (s32) (*(u16 *)((s8 *)(arg0) + (2))));
        }
    }
}


void fn_80141158(struct ChrisPool *pool, const struct numtx_s *transform,
                 const u32 *firstColour, const u32 *lastColour, u16 inputFlags,
                 struct ChrisStripMaterial *material, const struct nuvec_s *inputVelocity,
                 f32 firstRadius, f32 lastRadius, f32 duration, f32 delay)
{
    struct ChrisPoolNode *node;
    u32 first;
    u32 last;
    struct ChrisPoolNode *head;
    struct ChrisPoolNode *free;
    struct ChrisPoolNode *next;
    register u16 flags asm("r6");
    register const struct nuvec_s *velocity asm("r7");
    last = *lastColour;
    node = NULL;
    flags = inputFlags;
    first = *firstColour;
    velocity = inputVelocity;

    if (material != NULL && pool != NULL) {
        u16 capacity;
        register u16 count asm("r9");
        register struct ChrisPoolNode *slot asm("r0");
        head = pool->head;
        capacity = pool->capacity;
        asm("" : "=r"(capacity) : "0"(capacity));
        count = pool->count;
        slot = pool->free;
        if (count < capacity) {
            free = slot;
            {
                struct ChrisPoolNode *first = free->next;
                if (first == free) {
                    next = NULL;
                } else {
                    first->previous = free->previous;
                    free->previous->next = free->next;
                    next = free->next;
                }
            }
            if (head != NULL) {
                free->next = head->next;
                free->next->previous = free;
                free->previous = head;
                head->next = free;
            } else {
                free->next = free;
                free->previous = free;
            }
            ++pool->count;
            pool->free = next;
            pool->head = free;
            if (pool->count == pool->capacity)
                pool->free = NULL;
            node = free;
        }
        if (node == NULL) {
            node = pool->tail;
            pool->head = node;
            pool->tail = node->next;
        } else if (pool->tail == NULL) {
            pool->tail = node;
        }

        if (node != NULL) {
            node->transform = *transform;
            node->material = material;
            if (material->fieldCC == 0)
                ++lbl_80409A68;
            {
                f32 age;
                node->lastRadius = lastRadius;
                age = lbl_801AF080[0];
                asm volatile("" : : : "memory");
                *(volatile f32 *)&node->radius = firstRadius;
                *(volatile u16 *)&node->flags = flags;
                *(volatile u32 *)&node->lastColour = last;
                *(volatile u32 *)&node->colour = first;
                *(volatile f32 *)&node->age = age;
            }
            node->duration = duration;
            node->delay = delay;
            node->firstRadius = firstRadius;
            node->firstColour = first;
            if (velocity != NULL)
                node->velocity = *velocity;
            else
                node->velocity = lbl_801D5964;
        }
    }
}


void InitMiniKit(struct CHRISMINIKIT_s *kit, u32 *cursor, u32 *limit)
{
    char name[0x40];

    if (kit->scene != NULL) {
        s32 index;

        memset(lbl_804017F8, 0, sizeof(lbl_804017F8));
        *cursor = (*cursor + 3) & ~3;
        kit->objects = (struct CHRISMINIKITOBJECT_s *)*cursor;
        for (index = 0; index < 100; index++) {
            u8 previous = kit->count;
            s32 variant;

            for (variant = 0; variant < 6; variant++) {
                sprintf(name, str_Format_LevelScript, lbl_801DC074[kit->level].file,
                        lbl_801E17A0[variant], index);
                if (NuSpecialFind(kit->scene, &kit->objects[kit->count].special, name, 1)) {
                    struct numtx_s *transform = fn_800133FC(&kit->objects[kit->count].special);
                    kit->objects[kit->count].transform = *transform;
                    kit->objects[kit->count].variant = variant;
                    kit->objects[kit->count].variantIndex = lbl_804017F8[variant]++;
                    kit->count++;
                }
            }
            if (previous == kit->count) {
                sprintf(name, lbl_801AF0F4, lbl_801DC074[kit->level].file, index);
                if (NuSpecialFind(kit->scene, &kit->objects[kit->count].special, name, 1)) {
                    struct numtx_s *transform = fn_800133FC(&kit->objects[kit->count].special);
                    kit->objects[kit->count].transform = *transform;
                    kit->objects[kit->count].variant = 3;
                    kit->count++;
                }
            }
        }
        if (kit->count != 0) {
            *cursor += kit->count * sizeof(*kit->objects);
        } else {
            kit->objects = NULL;
        }
    } else {
        kit->level = -1;
    }
}


void fn_80141958(struct CHRISMINIRUNNER_s *runner, u32 *cursor, u32 *end)
{
    char name[0x40];
    struct CHRISMINIRUNNERNAMES_s directions;
    u32 limit;
    s32 i;

    runner->scene = NULL;
    runner->objects = NULL;
    directions = lbl_801AF19C;
    *cursor = (*cursor + 0x3F) & ~0x3F;
    limit = *end;
    runner->scene = (struct nugscn_s *)fn_8002A4B0(cursor, &limit, str_Path_MiniRunnerScript);
    if (runner->scene != NULL) {
        s32 total = lbl_8040B0FC;
        i = 0;
        *cursor = (*cursor + 3) & ~3;
        runner->objects = (struct CHRISMINIKITOBJECT_s *)*cursor;
        if (i < total) {
            do {
                s32 variant;
                s32 number;
                char **direction;

                variant = 0;
                number = i + 1;
                direction = directions.names;

                do {
                    sprintf(name, str_Format_MiniRunner, *direction, number);
                    direction++;
                    if (NuSpecialFind(runner->scene, &runner->objects[i].special, name, 1)) {
                        struct numtx_s *transform = fn_800133FC(&runner->objects[i].special);
                        runner->objects[i].transform = *transform;
                        runner->objects[i].variant = variant;
                        break;
                    }
                    variant++;
                } while (variant < 6);
                i = number;
            } while (i < lbl_8040B0FC);
        }
        *cursor += lbl_8040B0FC * sizeof(*runner->objects);
    }
}


void LoadMiniKit(struct CHRISMINIKIT_s *kit, s32 level, u32 *cursor, u32 *limit)
{
    char path[0x100];
    u32 limitCopy;

    kit->scene = NULL;
    kit->objects = NULL;
    kit->count = 0;
    kit->level = -1;
    if (level != -1 && lbl_801DC074[level].file != NULL) {
        NuStrCpy(path, str_Path_LevelsDir);
        NuStrCat(path, lbl_801DC074[level].directory);
        NuStrCat(path, lbl_801AF0DC);
        NuStrCat(path, lbl_801DC074[level].file);
        NuStrCat(path, lbl_801AF0DC);
        NuStrCat(path, lbl_801DC074[level].file);
        NuStrCat(path, str_Extension_Gsc);
        *cursor = (*cursor + 0x3f) & ~0x3f;
        limitCopy = *limit;
        kit->scene = (struct nugscn_s *)fn_8002A4B0(cursor, &limitCopy, path);
        if (kit->scene != NULL) {
            kit->level = level;
        }
    }
}


void DebugMenu_HandleEntry4(void)
{
    s32 i;
    struct CHRISPROGRESSCONFIG_s *config = lbl_801DC074;

    for (i = 0; i < 22; i++) {
        lbl_803E0298.levels[i].unk4 = config->unk33;
        lbl_803E0298.levels[i].unk3 = 1;
        config++;
    }
    for (i = 0x7E; i >= 0; i--) {
        lbl_803E0298.unk10[i] = -1;
    }
}


void Progress_SetSuperkitFlags(void)
{
    s32 i;

    for (i = 21; i >= 0; i--) {
        lbl_803E0298.levels[i].superkit = 1;
    }
    gSuperkitTotal[0] = lbl_8040B0FF;
}


void fn_80141CD8(struct lbl_80409410_s *level)
{
    struct nugscn_s *scene = level->miniKit.scene;

    if (scene != NULL) {
        fn_8002A3A8(scene);
        level->miniKit.scene = NULL;
        level->miniKit.objects = NULL;
        level->miniKit.count = 0;
    }
}


void fn_80141D20(struct lbl_80409410_s *level)
{
    struct nugscn_s *scene = level->miniRunner.scene;

    if (scene != NULL) {
        fn_8002A3A8(scene);
        level->miniRunner.scene = NULL;
        level->miniRunner.objects = NULL;
    }
}


/* Retail .rodata 0x801AF01C..0x801AF1F4 (stripped pools / extern-referenced strings). */
static const u32 unk_801AF01C[118] = {
    0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F,
    0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C,
    0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0, 0x43300000, 0x80000000, 0,
    0x3F800000, 0, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x6C657665, 0x6C735C00,
    0x5C000000, 0x2E677363, 0, 0x25735F25, 0x735F252E, 0x32690000, 0x25735F25, 0x2E326900,
    0, 0xBDCCCCCD, 0x3F800000, 0x3FC00000, 0xBF800000, 0x47000000, 0x3D4CCCCD, 0xBDCCCCCD,
    0, 0x46800000, 0x3F800000, 0x47800000, 0x43B60000, 0x40000000, 0x4D4B2D50, 0x69636B75,
    0x70000000, 0, 0x3F800000, 0x25692F25, 0x69000000, 0x46800000, 0x40800000, 0x3E800000,
    0x47800000, 0x44E38000, 0, 0x3F800000, 0x4E656758, 0, 0x506F7358, 0,
    0x4E656759, 0, 0x506F7359, 0, 0x4E65675A, 0, 0x506F735A, 0,
    0, 0, 0, 0, 0, 0, 0x6C657665, 0x6C735C62,
    0x6F6E7573, 0x5C6D696E, 0x695F7275, 0x6E6E6572, 0x5C6D696E, 0x695F7275, 0x6E6E6572, 0x2E677363,
    0, 0x6D696E69, 0x5F72756E, 0x6E65725F, 0x25735F25, 0x2E326900,
};

void GameMsgUpdate_MiniKit(struct MINIKITMESSAGE_s *message)
{
    s32 phase;

    phase = (s32)(NuFmod(lbl_803E8394[0], 4.0f) * 0.25f * 65536.0f);
    message->field80 = phase;
    message->field7E = (s16)(NuSinApprox((phase & 0xFFFF) * 2) * 1820.0f);
}


void fn_80141DEC(void) {
    if ((s32) lbl_80409AC0 != -1) {
        if (lbl_8040A794 > lbl_801AF204[0]) {
            lbl_8040A794 -= lbl_80408E9C;
            return;
        }
        if ((lbl_80409578 == lbl_801AF208[0]) && (fn_800D99AC() == -1)) {
            fn_800D875C(lbl_80409AC0, 0);
        }
    }
}


s32 QuickBolt_Add(struct ChrisBoltPool *pool, struct numtx_s *transform, struct CHRISVEC4_s *velocity,
                  f32 duration, s32 owner, s32 sound)
{
    struct ChrisBolt *bolt = ChrisBolt_Allocate(pool);
    if (bolt != NULL) {
        f32 dy = transform->_31 - lbl_80313268._31;
        f32 dx = transform->_30 - lbl_80313268._30;
        f32 xy = dx * dx + dy * dy;
        f32 dz = transform->_32 - lbl_80313268._32;
        if (dz * dz + xy < lbl_801AF3A8[0]) {
            switch (sound) {
            case -279:
                fn_8006DCD4(lbl_801AF364, &transform->_30);
                break;
            case -277:
            case -276:
                fn_8006DCD4(lbl_801AF378, &transform->_30);
                break;
            case -278:
                fn_8006DCD4(lbl_801AF390, &transform->_30);
                break;
            }
        }

        bolt->duration = duration;
        bolt->transform = *transform;
        fn_8000E318(&bolt->transform, 0x4000);
        bolt->velocity = *velocity;
        bolt->owner = owner;
        return 1;
    }
    return 0;
}


/* Retail .rodata 0x801AF204..0x801AF3B0 (stripped pools / extern-referenced strings). */
static const u32 unk_801AF204[107] = {
    0, 0x3F800000, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D,
    0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74,
    0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x2E465350, 0,
    0, 0x646F6F72, 0x31367200, 0x646F6F72, 0x31360000, 0x646F6F72, 0x31357200, 0x646F6F72,
    0x31350000, 0x646F6F72, 0x31327200, 0x646F6F72, 0x31320000, 0x646F6F72, 0x31317200, 0x646F6F72,
    0x31310000, 0x646F6F72, 0x31307200, 0x646F6F72, 0x31300000, 0x646F6F72, 0x39720000, 0x646F6F72,
    0x39000000, 0x646F6F72, 0x38720000, 0x646F6F72, 0x38000000, 0x646F6F72, 0x37720000, 0x646F6F72,
    0x37000000, 0x646F6F72, 0x36720000, 0x646F6F72, 0x36000000, 0x646F6F72, 0x35720000, 0x646F6F72,
    0x35000000, 0x646F6F72, 0x34720000, 0x646F6F72, 0x34000000, 0x646F6F72, 0x33720000, 0x646F6F72,
    0x33000000, 0x646F6F72, 0x32720000, 0x646F6F72, 0x32000000, 0x646F6F72, 0x31720000, 0x646F6F72,
    0x31000000, 0x3F800000, 0, 0x43300000, 0x80000000, 0x40C00000, 0, 0x3F800000,
    0x446F675F, 0x436C6F6E, 0x65415243, 0x31373047, 0x756E0000, 0x446F675F, 0x44726F69, 0x64466967,
    0x68746572, 0x426C6173, 0x74000000, 0x446F675F, 0x54726946, 0x69676874, 0x65724775, 0x6E730000,
    0, 0x471C4000, 0,
};

void CalcSplinePoint(struct CHRISSPLINE_s *spline, struct ChrisSplinePoint *result, f32 along)
{
    struct ChrisSplinePoint first, last, direction;
    struct ChrisSplinePoint constant, linear, quadratic, cubic, scratch;
    struct ChrisSplinePoint *previous, *current, *next, *following;
    const s32 initialCount = spline->count;
    s32 limit = initialCount - 1;
    f32 scaled = along * limit;
    s32 index = (s32)scaled;
    f32 fraction = scaled - index;
    f32 squared;

    /* Extend the curve beyond the first point with its endpoint direction. */
    if (index <= 0) {
        index = 0;
        NuVecSubPS(&direction, &spline->points[0], &spline->points[1]);
        NuVecNorm(&direction.position, &direction.position);
        NuVecScale(&direction.position, &direction.position, lbl_801AF3B8[0]);
        NuVecAddPS(&first, &spline->points[0], &direction);
        previous = &first;
        first.value = spline->points[0].value;
    } else {
        if (index > limit)
            index = initialCount;
        previous = &spline->points[index - 1];
    }

    current = &spline->points[index];
    next = &spline->points[index + 1];
    /* Extend the curve beyond the last point the same way. */
    if (index >= spline->count - 2) {
        register u32 end asm("r11");
        register u32 lastPoint asm("r9");
        register u32 offset asm("r9");
        offset = spline->count * sizeof(*current);
        end = offset + (u32)spline;
        lastPoint = end;
        /* Preserve separate addresses for the two endpoint inputs. */
        asm("" : "=b"(lastPoint), "=b"(end) : "0"(lastPoint), "1"(end));
        lastPoint -= sizeof(*current);
        end -= 2 * sizeof(*current);
        NuVecSubPS(&direction, (struct ChrisSplinePoint *)lastPoint, (struct ChrisSplinePoint *)end);
        NuVecNorm(&direction.position, &direction.position);
        NuVecScale(&direction.position, &direction.position, lbl_801AF3B8[0]);
        NuVecAddPS(&last, (void *)((spline->count << 4) + (u32)spline - 0x10), &direction);
        following = &last;
        last.value = *(f32 *)((u8 *)spline + ((spline->count - 1) << 4) + 0xC);
    } else {
        following = &spline->points[index + 2];
    }

    /* Evaluate the cubic for position and interpolate the fourth component linearly. */
    NuVecAddPS(&constant, current, current);
    NuVecSubPS(&linear, next, previous);
    NuVecScale(&linear.position, &linear.position, fraction);
    NuVecAddPS(&quadratic, previous, previous);
    {
        register struct nuvec_s *dest asm("r3");
        register struct nuvec_s *scaledScratch asm("r30");
        register struct nuvec_s *point asm("r4");
        f32 factor;
        dest = &scratch.position;
        point = &current->position;
        factor = lbl_801AF3BC[0];
        /* Keep the scratch address live across both scale calls. */
        NuVecScale(scaledScratch = dest, point, factor);
        NuVecSubPS(&quadratic, &quadratic, scaledScratch);
    }
    NuVecScale(&scratch.position, &next->position, lbl_801AF3C0[0]);
    NuVecAddPS(&quadratic, &quadratic, &scratch);
    NuVecSubPS(&quadratic, &quadratic, following);
    squared = fraction * fraction;
    NuVecScale(&quadratic.position, &quadratic.position, squared);
    NuVecSubPS(&cubic, current, next);
    NuVecScale(&cubic.position, &cubic.position, lbl_801AF3C4[0]);
    NuVecSubPS(&cubic, &cubic, previous);
    NuVecAddPS(&cubic, &cubic, following);
    NuVecScale(&cubic.position, &cubic.position, squared * fraction);
    NuVecAddPS(result, &constant, &linear);
    NuVecAddPS(result, result, &quadratic);
    NuVecAddPS(result, result, &cubic);
    NuVecScale(&result->position, &result->position, lbl_801AF3C8[0]);
    result->value = fraction * (next->value - current->value) + current->value;
}


/* Retail .rodata 0x801AF3B8..0x801AF3CC (stripped pools / extern-referenced strings). */
static const u32 unk_801AF3B8[5] = {
    0x41200000, 0x40A00000, 0x40800000, 0x40400000, 0x3F000000,
};

f32 fn_80142A10(struct CHRISSPLINE_s *spline)
{
    struct ChrisSplinePoint cur;
    struct ChrisSplinePoint prev;
    struct nuvec4_s delta;
    f32 total;
    s32 i;

    total = 0.0f;
    for (i = 0; i < spline->count; i++) {
        s32 j;
        CalcSplinePoint(spline, &prev, (f32)i / (f32)spline->count);
        for (j = 0; j < 10; j++) {
            CalcSplinePoint(spline, &cur, ((f32)i + (f32)(j + 1) / 10.0f) / (f32)spline->count);
            NuVecSubPS(&delta, &cur, &prev);
            total += fn_8000CB50(&delta);
            prev = cur;
        }
        spline->lengths[i] = total;
    }
    return total;
}


/* Retail .rodata 0x801AF3DC..0x801AF438 (stripped pools / extern-referenced strings). */
static const u32 unk_801AF3DC[23] = {
    0x25732573, 0, 0x6E67635F, 0x6F626A2F, 0x2E2E2F63, 0x68726973, 0x2E630000, 0x546F6F20,
    0x6D616E79, 0x2073706C, 0x696E6573, 0x20696E20, 0x25730000, 0, 0x3F800000, 0x3F800000,
    0, 0x43300000, 0x80000000, 0, 0xBF000000, 0x40000000, 0,
};

void fn_801433C0(void *records, s32 count)
{
    s32 remaining;
    u32 cursor;

    /* Retail walks the 0x50-byte records with its cursor at offset 0x20. */
    remaining = count;
    if (count > 0) {
        cursor = (u32)records + 0x20;
        do {
            *(s16 *)(cursor + 0x22) = 0;
            *(f32 *)(cursor - 0x20) = 80.0f;
            *(f32 *)(cursor - 0x1C) = 55.0f;
            *(f32 *)(cursor - 0x18) = 200.0f;
            *(f32 *)(cursor - 0x14) = 1.0f;
            *(f32 *)(cursor + 0x10) = 0.0f;
            *(f32 *)(cursor + 0x14) = 0.0f;
            *(f32 *)(cursor + 0x18) = 0.0f;
            *(f32 *)(cursor + 0x1C) = 0.0f;
            *(f32 *)(cursor - 0x10) = 0.0f;
            *(f32 *)(cursor - 0xC) = 0.0f;
            *(f32 *)(cursor - 4) = 0.0f;
            *(f32 *)cursor = 0.0f;
            *(f32 *)(cursor + 4) = 0.0f;
            (*(f32 *)((s8 *)(cursor) + (8))) = 0.0f;
            *(f32 *)(cursor + 0xC) = 0.0f;
            (*(f32 *)((s8 *)(cursor) + (-8))) = 200.0f;
            *(s32 *)(cursor + 0x28) = 0xFFFFFF;
            *(s16 *)(cursor + 0x20) = 0;
            *(f32 *)(cursor + 0x2C) = 5.0f;
            cursor += 0x50;
            remaining -= 1;
        } while (remaining != 0);
    }
}


void fn_80143468(struct CHRIS43468_s *state, struct CHRISLEVELDATA_s *data)
{
    struct CHRISBUFFER_s *buffer;
    s32 capacity;

    if (lbl_80409410->unk198 == 0x56) {
        lbl_802E9B40[0] = 4.0f;
        lbl_802E9B40[1] = 4.0f;
        lbl_802E9B40[2] = 4.0f;
        lbl_802E9B40[3] = 1.0f;
        state->field00[0] = -141.0f;
        state->field00[1] = -121.0f;
        state->field00[2] = -1034.0f;
        state->field00[3] = 1.0f;
        state->actions = NULL;
    } else {
        lbl_802E9B40[0] = 4.0f;
        lbl_802E9B40[1] = 4.0f;
        lbl_802E9B40[2] = 4.0f;
        lbl_802E9B40[3] = 1.0f;
        state->field00[0] = -141.0f;
        state->field00[1] = -121.0f;
        state->field00[2] = -1034.0f;
        state->field00[3] = 1.0f;
        state->actions = lbl_801E17C0;
    }
    buffer = &data->buffer;
    if (buffer != NULL) {
        capacity = buffer->capacity;
        if (capacity != 0) {
            memset(buffer->entries, 0, capacity * 0x60);
            buffer->count = 0;
        }
    }
    state->action = 0;
    state->actionKind = 4;
    state->nextAction = 0;
    state->data = data;
    data->target = 1.0f;
    data->current = 1.0f;
}


void fn_801435B8(struct CHRISFIGHTER_s *fighter, struct nuvec_s *direction,
                 s32 fixedBank, f32 weight)
{
    struct CHRISVEC4_s localDirection, axis;
    struct nuvec_s *local = &localDirection.xyz;
    struct nuvec_s *rotation;
    struct CHRISVEC4_s *axisPtr;
    s32 yaw, pitch;
    s16 turn;
    f32 zero, one, limit, bank;

    NuVecInvMtxRotate(local, direction, &fighter->transform);
    yaw = (s16)fn_8000ABDC(localDirection.xyz.x, localDirection.xyz.z);
    fighter->yaw = yaw;
    NuVecRotateY(local, local, -yaw);
    pitch = (s16)fn_8000ABDC(localDirection.xyz.y, localDirection.xyz.z);
    fighter->pitch = pitch;
    fn_8000E498(&fighter->transform, yaw);
    fn_8000E318(&fighter->transform, -pitch);

    if (fixedBank) {
        fn_8000E608(&fighter->transform, 0x200);
        return;
    }

    axisPtr = &axis;
    rotation = &axisPtr->xyz;
    yaw = (s16)fn_8000ABDC(direction->x, direction->z);
    NuVecRotateY(rotation, direction, -yaw);
    pitch = (s16)fn_8000ABDC(axis.xyz.y, axis.xyz.z);

    one = 1.0f;
    zero = 0.0f;
    axis.xyz.x = one;
    axisPtr->xyz.y = zero;
    axisPtr->xyz.z = zero;
    axisPtr->w = zero;
    NuVecRotateZ(rotation, rotation, (s16)fighter->field8C + 0x4000);
    NuVecRotateX(rotation, rotation, -pitch);
    NuVecRotateY(rotation, rotation, yaw);
    NuVecInvMtxRotate(rotation, rotation, &fighter->transform);

    turn = (s16)fn_8000ABDC(axis.xyz.x, axis.xyz.y);
    if ((f32)turn > lbl_80408E9C * 24000.0f) {
        turn = (s16)(lbl_80408E9C * 24000.0f);
    }
    if ((f32)turn < lbl_80408E9C * -24000.0f) {
        turn = (s16)(lbl_80408E9C * -24000.0f);
    }
    bank = turn;
    if (weight > 2.0f) {
        bank = zero;
    } else if (weight > one) {
        bank *= 2.0f - weight;
    }
    fn_8000E608(&fighter->transform, -(s16)bank);
}


void fn_80143828(struct CHRISFIGHTER_s *fighter, struct CHRISSPLINE_s *spline)
{
    struct nuvec4_s dir;
    struct nuvec4_s *v;
    struct nuvec_s *direction;

    if (spline->count != 0) {
        NuMtxSetIdentity(&fighter->transform);
        *(struct ChrisSplinePoint *)&fighter->transform._30 = spline->points[0];
        direction = (struct nuvec_s *)&dir;
        NuVecSubPS(direction, &spline->points[1], &spline->points[0]);
        fn_801435B8(fighter, direction, 0, 1.0f);
        v = &fighter->field60;
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        v->w = 0.0f;
        *(struct ChrisSplinePoint *)&fighter->field80 = spline->points[0];
        fighter->enabled = 1;
        fighter->field10C = 1;
        fighter->fieldD0 = 0;
        fighter->spline = spline;
        fighter->fieldD8 = 0.0f;
        fighter->field118 = 0;
        fighter->field11C = 0;
        fighter->field120 = 0;
        fighter->fieldDC = 0.0f;
        fighter->fieldE0 = 0.0f;
        if (spline->type == 0x57) {
            fighter->fieldFE = -0x114;
        } else if (spline->type == 0x56) {
            fighter->fieldFE = -0x116;
        } else if (spline->type == 0x36) {
            fighter->fieldFE = -0x115;
        } else if (spline->type == 0x55) {
            fighter->fieldFE = -0x117;
        } else if (spline->type == 0x54) {
            fighter->fieldFE = -0x117;
        } else {
            fighter->fieldFE = spline->type;
        }
        fighter->fieldFC = 1;
        fighter->fieldF0 = 1.0f;
        fighter->fieldF4 = 50.0f;
        fighter->field108 = spline->field520;
        fighter->field100 = spline->field51E;
        fighter->field124 = 1;
        switch (spline->type) {
        case 0x54:
        case 0x55:
            fighter->fieldF0 = 1.0f;
            fighter->fieldF4 = 22.5f;
            break;
        case 0x56:
            fighter->fieldF0 = 1.0f;
            fighter->fieldF4 = 22.5f;
            break;
        case 0x36:
            fighter->fieldF4 = 50.0f;
            fighter->fieldF0 = 2.0f;
            break;
        case 0x57:
            fighter->fieldF0 = 1.0f;
            fighter->fieldF4 = 22.5f;
            break;
        case -0x11E:
            fighter->fieldF0 = 1.0f;
            fighter->fieldF4 = 33.0f;
            break;
        }
    }
}


/* Retail .rodata 0x801AF49C..0x801AF574 (stripped pools / extern-referenced strings). */
static const u32 unk_801AF49C[54] = {
    0x3F000000, 0, 0x3F781062, 0x42480000, 0x3F800000, 0x446F675F, 0x436C6F6E, 0x65415243,
    0x31373045, 0x6E674C70, 0, 0x446F675F, 0x44726F69, 0x64466967, 0x68746572, 0x456E674C,
    0x70000000, 0x446F675F, 0x54726946, 0x69676874, 0x6572456E, 0x674C7000, 0x4570335F, 0x315F5072,
    0x6F746F58, 0x57696E67, 0x4D697373, 0x696C6500, 0x43D98000, 0x40000000, 0x3F800000, 0,
    0, 0x43300000, 0x80000000, 0x477FFF00, 0x3F800080, 0x47000000, 0x40800000, 0xC1200000,
    0x49742400, 0xC0000000, 0x3F000000, 0x3E800000, 0x3E4CCCCD, 0x42960000, 0x41200000, 0x471C4000,
    0x40200000, 0x3F933333, 0x3F800000, 0xC0A00000, 0, 0x40000000,
};

void ProcessWing(struct CHRISWING_s *wing, struct CHRISBUFFER_s *buffer)
{
    struct nuvec_s step;
    struct CHRISFIGHTER_s *fighter;
    s32 mode, count;
    u32 enabledAddress;
    s32 result = 0;

    if (wing->enabled == 0) {
        return;
    }

    mode = wing->mode;
    if (mode <= 1) {
        if (mode >= 0) {
            struct nuvec_s *velocity = &wing->velocity;
            struct nuvec_s *position = &wing->position;
            struct nuvec_s *stepVec;
            f32 time, localZ;

            if (mode == 0) {
                NuVecSub(velocity, &lbl_803E0188, position);
                wing->field63C = 1.0f;
                NuVecNorm(velocity, velocity);
                NuVecScale(velocity, velocity, wing->speed);
            }
            stepVec = &step;
            NuVecScale(stepVec, velocity, lbl_80408E9C);
            NuVecAddPS(position, position, stepVec);
            NuVecInvMtxTransform(&wing->localPosition, position, &lbl_803E0158);
            time = wing->remainingTime - lbl_80408E9C;
            wing->remainingTime = time;
            if (time < 0.0f ||
                (((localZ = wing->localPosition.z) > 800.0f) && wing->mode == 1) ||
                (localZ < 0.0f && wing->mode == 0)) {
                wing->enabled = 0;
            }
        }
    }

    fighter = wing->fighters;
    /* The enabled-field cursor advances independently of the fighter argument. */
    enabledAddress = (u32)&fighter->enabled;
    count = sizeof(wing->fighters) / sizeof(*fighter);
    do {
        s32 enabled = *(s32 *)enabledAddress;

        enabledAddress += sizeof(*fighter);
        if (enabled != 0) {
            result |= ProcessStarFighter(fighter, buffer);
        }
        fighter++;
        count--;
    } while (count != 0);
    if (result == 0) {
        wing->field674 = 1;
    }
    if (wing->field674 != 0) {
        struct nuvec_s *stepVec = &step;

        NuVecScale(stepVec, &wing->velocity, lbl_80408E9C);
        NuVecAddPS(&wing->nextPosition, &wing->position, stepVec);
    }
}


/* Retail .rodata 0x801AF580..0x801AF5C4 (stripped pools / extern-referenced strings). */
static const u32 unk_801AF580[17] = {
    0xC30D0000, 0xC2F20000, 0xC4814000, 0, 0xC4B61CCD, 0x43A34000, 0xC3C50000, 0x3F8CCCCD,
    0x3F800000, 0x43D98000, 0x4303199A, 0x42BDF470, 0x426DCC7A, 0x43440000, 0x426CCCCD, 0x41200000,
    0x40400000,
};

void ProcessSpaceLevelActionList(struct CHRIS43468_s *state)
{
    struct CHRISVEC4_s from, to, rotated, transformed;
    struct CHRISVEC4_s *fromPtr, *toPtr;
    struct CHRISVEC4_s *rotatedPtr, *transformedPtr;
    struct CHRISACTION_s *actions;
    s32 advanced = 0;
    f32 one, time, first, second;

    actions = state->actions;
    if (actions == NULL) {
        return;
    }
    if (state->actionKind == 4) {
        advanced = 1;
        state->action = &actions[state->nextAction++];
        state->actionKind = state->action->kind;
        if (state->actionKind == 3) {
            state->action = actions;
            state->nextAction = 1;
            state->actionKind = actions[0].kind;
        }
    }
    if (advanced) {
        switch (state->actionKind) {
        case 0:
            state->remaining = state->action->value;
            break;
        case 1:
            toPtr = &to;
            toPtr->xyz = lbl_803E0188;
            fromPtr = &from;
            fromPtr->xyz.x = 0.0f;
            fromPtr->xyz.y = 0.0f;
            fromPtr->xyz.z = 300.0f;
            fromPtr->w = 1.0f;
            /* The matrix immediately precedes lbl_803E0188 in the retail layout. */
            NuVecMtxTransform(&fromPtr->xyz, &fromPtr->xyz,
                              (struct numtx_s *)((u32)&lbl_803E0188 - 0x30));
            fn_80144D64(&fromPtr->xyz, &toPtr->xyz, 1, state->action->value);
            state->actionKind = 4;
            break;
        case 2:
            first = -10.0f;
            second = -5.0f;
            one = 1.0f;
            rotatedPtr = &rotated;
            rotatedPtr->xyz.x = first;
            rotatedPtr->xyz.y = second;
            rotatedPtr->xyz.z = first;
            rotatedPtr->w = one;
            NuVecRotateZ(&rotatedPtr->xyz, &rotatedPtr->xyz, fn_800B9ED4());
            NuVecMtxTransform(&rotatedPtr->xyz, &rotatedPtr->xyz, &lbl_803E0158);
            transformedPtr = &transformed;
            transformedPtr->xyz.x = 0.0f;
            transformedPtr->xyz.y = 0.0f;
            transformedPtr->xyz.z = 400.0f;
            transformedPtr->w = one;
            NuVecMtxTransform(&transformedPtr->xyz, &transformedPtr->xyz, &lbl_803E0158);
            fn_80144D64(&rotatedPtr->xyz, &transformedPtr->xyz, 0, state->action->value);
            state->actionKind = 4;
            break;
        }
    }

    if (state->actionKind == 0) {
        time = state->remaining - lbl_80408E9C;
        state->remaining = time;
        if (time <= 0.0f) {
            state->actionKind = 4;
        }
    }
}


void fn_8014564C(void)
{
    struct numtx_s transform;
    struct nuvec_s position, *origin;
    struct nuvec4_s delta, *rotated;
    s32 i;
    register f32 negative asm("fr28");
    register f32 positive asm("fr29");
    f32 nearest;
    f32 zero;
    f32 timer;

    nearest = lbl_801AF5DC[0];

    if (gPlayer1Pointer[0]->flags & 0x01000000) {
        position = gPlayer1Pointer[0]->position;
        origin = &position;
    } else {
        position = gPlayer1Pointer[1]->position;
        origin = &position;
    }
    fn_8000DDD0(&transform, 0x2000);
    i = 0;
    rotated = &delta;
    fn_8000E540(&transform, 0x2000);
    {
        f32 one;
        zero = lbl_801AF5E8[0];
        one = lbl_801AF5E0[0];
        negative = lbl_801AF5E4[0];
        /* Keep the zero and negative loads ordered as in the retail setup. */
        asm("" : "=f"(zero) : "0"(zero), "f"(negative));
        positive = lbl_801AF5DC[0];
        delta.w = one;
    }
    do {
        switch (i) {
        case 0:
        case 6:
            delta.x = negative;
            goto xAxis;
        case 1:
        case 7:
            delta.x = positive;
xAxis:
            delta.y = zero;
            delta.z = zero;
            break;
        case 2:
        case 8:
            delta.y = negative;
            goto yAxis;
        case 3:
        case 9:
            delta.y = positive;
yAxis:
            delta.x = zero;
            delta.z = zero;
            break;
        case 4:
        case 10:
            delta.z = negative;
            goto zAxis;
        case 5:
        case 11:
            delta.z = positive;
zAxis:
            delta.x = zero;
            delta.y = zero;
            break;
        }
        if (i > 5)
            NuVec4MtxTransformVU0(&delta, &delta, &transform);
        if (fn_80059C44(origin, (struct nuvec_s *)rotated, lbl_801AF5EC[0], NULL) != NULL) {
            delta.x = NuFsqrt(delta.z * delta.z + (delta.x * delta.x + delta.y * delta.y));
            if (delta.x < nearest)
                nearest = delta.x;
        }
        i++;
    } while (i <= 11);
    if (nearest < lbl_801AF5DC[0]) {
        f32 amplitude;
        register f32 speed asm("fr3");
        zero = lbl_801AF5E0[0];
        zero -= nearest / lbl_801AF5DC[0];
        amplitude = zero * lbl_80409B68 + lbl_80409B6C;
        speed = zero * lbl_80409B60 + lbl_80409B64;
        fn_800B02E0(MenuHeader, amplitude, lbl_801AF5F0[0], speed);
    }
    timer = lbl_80409B5C - lbl_80408E9C;
    lbl_80409B5C = timer;
    if (timer < lbl_801AF5E8[0]) {
        JudderGameCamera(MenuHeader, 2, 0, lbl_801AF5F0[0]);
        lbl_80409B5C = fn_8000C038() * lbl_801AF5F4[0] + lbl_801AF5F8[0];
    }
}


/* Retail .rodata 0x801AF5DC..0x801AF628 (stripped pools / extern-referenced strings). */
static const u32 unk_801AF5DC[19] = {
    0x420C0000, 0x3F800000, 0xC20C0000, 0, 0x3F000000, 0x3E4CCCCD, 0x41200000, 0x40400000,
    0x646F6F72, 0x5F746F5F, 0x63000000, 0x646F6F72, 0x5F746F5F, 0x62000000, 0, 0xBF800000,
    0x43D98000, 0x43440000, 0,
};

void fn_80145F18(struct lbl_80409410_s *level, const struct CHRISVALUE_s *entry)
{
    f32 threshold = entry->threshold;
    struct CHRISLEVELDATA_s *data = level->unk1984;
    f32 target, current, value;

    if (threshold != 0.0f) {
        do {
            if (data->lowerBound < threshold && data->upperBound >= threshold) {
                data->target = entry->value;
            }
            threshold = (++entry)->threshold;
        } while (threshold != 0.0f);
    }
    target = data->target;
    current = data->current;
    if (target > current) {
        f32 next = (lbl_80408E9C * lbl_80409B70) + current;
        data->current = next;
        if (next > target) {
            data->current = target;
        }
    } else if (target < current) {
        f32 next = current - lbl_80408E9C * lbl_80409B70;
        data->current = next;
        if (next < target) {
            data->current = target;
        }
    }
    level->unk2DC[0]->field6C = data->current * 20.0f;
    if (level->unk198 == 0x56) {
        value = level->unk2DC[0]->field6C;
        if (value != 0.0f) {
            data->field63728 = value / 11.0f;
        }
    }
}


/* Retail .rodata 0x801AF634..0x801AF65C (stripped pools / extern-referenced strings). */
static const u32 unk_801AF634[10] = {
    0x43656E74, 0x72650000, 0x4F757420, 0x6F66206D, 0x656D2066, 0x6F722043, 0x68726973, 0x2053204C,
    0x6576656C, 0,
};

void fn_80146018(struct lbl_80409410_s *level)
{
    struct CHRISLEVELDATA_s *data;
    f32 entry;

    level->unk1980 = 1;
    switch (level->unk198) {
    case 0x56:
        data = AllocSpaceState(&level->creditBuffer, &level->creditBufferEnd, 0x63F40);
        level->unk1984 = data;
        data->buffer.entries = (u8 *)data + 0x5D6D0;
        data->buffer.capacity = 0x100;
        level->unk1984->field63728 = 1.0f;
        if (level->unk198 == 0x56) {
            entry = level->unk2DC[0]->field6C;
            if (entry != 0.0f) {
                level->unk1984->field63728 = entry / 11.0f;
            }
        }
        level->unk1984->field63734 = 0;
        break;
    case 0x1B:
    case 0x1C:
    case 0x1D:
        level->unk198C = AllocSpaceState(&level->creditBuffer, &level->creditBufferEnd, 0xB020);
        break;
    default:
        level->unk1980 = 0;
        break;
    }
}

extern struct nuvec_s lbl_801D597C;

struct nuvtx_tc1_s {
    struct nuvec_s pnt, nrm;
    s32 diffuse;
    f32 tc[2];
};

extern s32 NuRndrTriStrip3dClip(struct nuvtx_tc1_s *, s32, struct numtx_s *, s32);

struct chris_quad_s {
    struct numtx_s mtx;
    u8 pad40[0xC];
    s32 mtl;
    f32 radius;
    u8 pad54[8];
    u8 r, g, b, a;
};

s32 fn_80140E78(void *arg0)
{
    struct chris_quad_s *q = (struct chris_quad_s *)arg0;
    struct nuvtx_tc1_s v[4];
    struct nuvec_s corners[4];
    struct nuvec_s dir;
    struct numtx_s mtx;
    s32 i;
    s32 col;

    dir = lbl_801D597C;
    dir.x = 0.0f;
    dir.y = q->radius;
    dir.z = 0.0f;
    for (i = 0; i < 4; i++) {
        f32 t;
        corners[i].x = dir.x;
        corners[i].y = dir.y;
        corners[i].z = dir.z;
        t = dir.x;
        dir.x = -dir.y;
        dir.y = t;
    }

    v[0].pnt = corners[0];
    v[1].pnt = corners[1];
    v[2].pnt = corners[3];
    v[3].pnt = corners[2];

    v[0].tc[0] = 1.0f;
    v[0].tc[1] = 0.0f;
    v[1].tc[0] = 0.0f;
    v[1].tc[1] = 0.0f;
    v[2].tc[0] = 1.0f;
    v[2].tc[1] = 1.0f;
    v[3].tc[0] = 1.0f;
    v[3].tc[1] = 0.0f;

    col = (q->a << 25) | (q->b << 16) | (q->g << 8) | q->r;
    v[0].diffuse = col;
    v[1].diffuse = col;
    v[2].diffuse = col;
    v[3].diffuse = col;

    mtx = q->mtx;
    return NuRndrTriStrip3dClip(v, 4, &mtx, q->mtl);
}
