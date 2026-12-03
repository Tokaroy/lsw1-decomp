#include "types.h"
#include "numath/VuMath.h"

#include "game/levels.h"

#include "numath/numath.h"

/* 0x10 bytes and up of a character animation record (OpenSaga CHARACTERANIM_s). */
struct socksys_anim_rec_s {
    u8 pad0[0x10];
    f32 blend_out_time;
    f32 playback_rate;
};

/* 0x54-byte character model (OpenSaga CHARACTERMODEL_s): per-animation tables. */
struct socksys_model_s {
    u8 pad0[0x8];
    struct socksys_anim_rec_s** anims;
    void** anim_data;
    u8 pad10[0x54 - 0x10];
};

/* Character system behind lbl_80408DF0 (OpenSaga apicharsys). */
struct socksys_a_s {
    s32 character_count;
    u8 pad4[4];
    s32 anim_capacity;
    u8 padC[0x18 - 0xC];
    struct socksys_model_s* models;
    s16* ids;
};

struct socksys_item_s {
    u8 pad0[0x20];
    f32 f20;
    f32 values[4];
};

struct socksys_list_s {
    u8 pad0[8];
    struct socksys_item_s** items;
    s32* present;
};

/* Sock (camera rail) node state; fn_80095558 initialises it and fn_80095630 picks the
 * sub-record whose id matches. */
struct socksys_b_s {
    f32 f0;
    f32 f4;
    u8 pad8[0x10 - 0x8];
    f32 f10;
    f32 f14;
    u8 pad18[0x3c - 0x18];
    u8 b3c;
    u8 flag;
    s16 s3e;
    s16 s40;
    s16 s42;
    s16 s44;
    s16 s46;
    u8 pad48[0x4c - 0x48];
    u8 b4c;
    u8 b4d;
    u8 b4e;
    u8 pad4f[0x52 - 0x4f];
    s16 s52;
};

/* 0x14-byte effect records (lbl_80409410->unk1B8): fn_800958F8 spawns record idx. */
struct socksys_fx_item_s {
    s32 id;
    u8 pad4[0x14 - 0x4];
};

struct socksys_fx_s {
    u8 pad0[4];
    s32 count;
    struct socksys_fx_item_s *items;
};

extern struct socksys_a_s* lbl_80408DF0;

extern s32 lbl_80408DE4;

extern s32 lbl_8040AF38;

extern f32 lbl_8019DFB8[];

extern u32 NuRandInt(void);

extern f32 lbl_8019DFC4[];

extern f32 lbl_8019DFC8[];

extern f32 lbl_8019DFCC[];

extern f32 lbl_8019DFD0[];

struct socksys_anim_s {
    f32 time;
    u8 unknown04[0x42];
    s16 index;
};

extern f32 fn_8000C038(void);

extern f32 fn_800215F0(void*);

extern f32 lbl_8019DFB4[];

struct relation_object {
    u32 word0;
    u8 pad04[0x20c - 4];
    union {
        s32 flags;
        struct {
            u32 occupied : 1;
            u32 : 31;
        };
    };
    u8 pad210[0x81];
    u8 index;
};

struct relation_pool { s32 stride; struct relation_object* objects; u64 masks[64]; };

extern u64 __ashldi3();

extern void* memset();

s32 memset(s32, s32, s32);

s32 NuStrICmp(s32, s32);


void fn_80093D84(void *, void *, void *, void *, void *, f32, s32);

void fn_80093D84(void *, void *, void *, void *, void *, f32, s32);

extern void fn_80063E14(s32 *, s32, void *, s32);

extern f32 lbl_8019DFB0[];

extern f32 lbl_8019DF68[];

extern f32 lbl_8019DF6C[];

extern f32 lbl_8019DF70[];

extern f32 lbl_8019DF74[];

extern f32 lbl_8040AF3C;

f32 NuFsqrt(f32);

f32 fn_8000ED40(f32);

struct socksys_speed_s {
    u8 unknown00[0x78];
    struct nuvec_s velocity;
    u8 unknown84[0x22c - 0x84];
    f32 speed;
    f32 horizontal_speed;
};

extern void *fn_8008F0C8(u32 *, u32 *, u32);

struct socksys_table_s {
    s32 stride;
    void *items;
    u8 unknown08[0x218 - 8];
};

extern f32 lbl_8019DFBC[];

struct socksys_id_s {
    u8 id;
    u8 unknown01;
};

extern void fn_80063E40(s32, void *, s32, s16, s16);

struct socksys_joint_list_s {
    u8 unknown00[0x7e];
    u8 count;
};

struct socksys_joints_s {
    u8 unknown00[4];
    struct socksys_joint_list_s *list;
};

extern void fn_80063F80(s32, const struct nuvec_s *, const struct nuvec_s *, s32, s32, s32);

struct socksys_anim_range_s {
    u8 unknown00[0xc];
    f32 end;
    f32 start;
};

struct socksys_anim_ranges_s {
    u8 unknown00[8];
    struct socksys_anim_range_s **ranges;
};

extern f32 lbl_8019DFAC[];

struct socksys_anim_state_s {
    s16 index;
    u8 unknown02;
    u8 unknown03;
    s32 unknown04;
    void **definitions;
    void **data;
    void **names;
    u8 unknown14[0x40];
};

#include "numath/numath.h"

struct nudlist_hgobj_s;

struct socksys_pois_s {
    u8 unknown00[4];
    struct nudlist_hgobj_s *hierarchy;
    u8 unknown08[0x14 - 8];
    s32 present[16];
};

extern void fn_8002B49C(struct nudlist_hgobj_s *, s32, struct numtx_s *, struct numtx_s *, struct numtx_s *);

struct socksys_offset_anim_s {
    u8 unknown00[0x34];
    struct nuvec_s offset;
};

struct socksys_offset_anims_s {
    u8 unknown00[8];
    struct socksys_offset_anim_s **anims;
};

struct socksys_motion_s {
    u8 unknown00[8];
    f32 time;
    u8 unknown0c[0x4e - 0xc];
    s16 anim;
    u8 unknown50[0x60 - 0x50];
    struct socksys_offset_anims_s *animations;
    u8 unknown64[0xc8 - 0x64];
    struct numtx_s basis;
    u8 unknown108[0x248 - 0x108];
    struct nuvec_s last_position;
    u8 unknown254[0x260 - 0x254];
    f32 last_time;
    u8 unknown264[0x270 - 0x264];
    struct nuvec_s motion;
};

extern f32 lbl_8019DF90[];

extern f32 lbl_8019DF94[];

struct socksys_named_anim_s {
    const char *name;
    s16 index;
    u8 unknown06[0x40 - 6];
};

struct socksys_named_anims_s {
    u8 unknown00[0x10];
    struct socksys_named_anim_s *anims;
};

struct socksys_rotation_s {
    u16 x;
    u16 y;
};

struct socksys_segment_s {
    u8 pad00[0x60];
    struct nuvec_s start;
    struct nuvec_s end;
    u8 pad78[8];
};

struct socksys_rail_s {
    struct nugspline_s *camera;
    u8 pad04[0x10];
    struct nugspline_s *midpoint;
    u8 pad18[0x14];
    u16 segment_count;
    u8 pad2e;
    u8 flag2f;
    struct socksys_segment_s *segments;
    struct socksys_rotation_s *camera_rotations;
    struct socksys_rotation_s *midpoint_rotations;
    u8 pad3c[0xd8 - 0x3c];
    u32 overlapExclusionMask[1];
    u8 padDC[0x104 - 0xdc];
};

struct socksys_rails_s {
    struct socksys_rail_s *rails;
};

struct socksys_position_s {
    u8 pad00;
    s8 rail;
    s16 segment;
    f32 fraction;
    struct nuvec_s rail_point;
    struct nuvec_s camera_point;
    struct socksys_rotation_s camera_rotation;
    struct socksys_rotation_s midpoint_rotation;
    s16 next_segment;
    u8 flag2a;
    u8 flag2b;
    f32 segment_position;
    f32 normalized_position;
    u32 rail_mask;
};

extern struct nuvec_s lbl_802C4EDC;

extern struct nuvec_s lbl_802C4EE8;

static inline s32 socksys_rotation_delta(u16 from, u16 to)
{
    s32 delta = to - from;
    if (delta > 0x8000) {
        delta -= 0x10000;
    } else if (delta < -0x8000) {
        delta += 0x10000;
    }
    return delta;
}

static inline void socksys_point_on_segment(struct nuvec_s *out, struct nugspline_s *spline,
                                            s32 first, s32 next, f32 fraction)
{
    struct nuvec_s *from = (struct nuvec_s *)(spline->pts + first * spline->ptsize);
    struct nuvec_s *to = (struct nuvec_s *)(spline->pts + next * spline->ptsize);
    out->x = (to->x - from->x) * fraction + from->x;
    out->y = (to->y - from->y) * fraction + from->y;
    out->z = (to->z - from->z) * fraction + from->z;
}

extern struct nuvec_s lbl_803D9A4C;

extern struct socksys_position_s lbl_803D996C[];

extern struct socksys_position_s *const lbl_8019E17C[];


extern s32 lbl_80408E3C;

extern struct socksys_position_s *lbl_8040AF4C;

extern s32 lbl_8040AF50;

struct socksys_pair_s {
    s32 a;
    s32 b;
};

extern struct socksys_pair_s lbl_8040AF44;

f32 fn_80097948(struct socksys_rails_s *system, struct nuvec_s *pos,
                struct socksys_position_s *entry, s32 rail, s32 segment);

static inline void socksys_segment_endpoints(struct socksys_rail_s *rail,
                                            struct socksys_position_s *position,
                                            struct nuvec_s **from, struct nuvec_s **to)
{
    if (rail->midpoint != NULL) {
        struct nugspline_s *spline = rail->midpoint;
        *from = (struct nuvec_s *)(spline->pts + position->segment * spline->ptsize);
        *to = (struct nuvec_s *)(spline->pts + position->next_segment * spline->ptsize);
    } else {
        struct socksys_segment_s *points = &rail->segments[position->segment];
        *from = &points->start;
        *to = &points->end;
    }
}

s32 fn_800055EC(s32);

s32 fn_80038628(s32, s32 *, s32 *, s32);

void Menu_InitDefinitions(void);

s32 fn_8011A83C(s32 *, char ***);

s32 NuInitHardware();

s32 NuCameraCreate(void);

void fn_800D9784(void);

void fn_8009E174(void);

void fn_8011E864(void);

void fn_8011EB70(void *);

s32 fn_80027348(void);

extern s32 lbl_80408E58;

extern s32 lbl_8040AF54;

extern s32 lbl_8040AF58;

extern s32 lbl_80408F68;

extern s32 lbl_80408F8C;

extern s32 lbl_80407E08;

extern s32 lbl_804093AC;

extern s32 lbl_80408E68;

extern u8 lbl_803D9A58[];

extern s32 lbl_8040AF5C;

extern f32 lbl_8019E5A8[];

extern f32 lbl_8019E5AC[];

extern f32 lbl_8019E5B0[];

extern f32 lbl_8019E5B4[];

extern f32 lbl_8019E5B8[];

extern f32 lbl_80408E98;

extern f32 lbl_80408E9C;

extern f32 lbl_80408EA0;

extern f32 lbl_8040835C;

/* Forward declarations for retail .text order */
f32 AnimDuration(s32 character, s32 anim, f32 start, f32 end, s32 subtract_blend);

void fn_80094F90(s32 a);

s32 fn_80094F98(void);

void fn_80094FA0(struct socksys_speed_s *object);

struct socksys_table_s *fn_80095038(s32 stride, u32 *current, u32 *end);

struct relation_object *fn_800950D0(struct relation_pool *pool);

void fn_80095128(struct relation_pool* pool, struct relation_object* object);

void fn_800951FC(void *arg0);

void fn_80095234(struct socksys_anim_state_s *state);

s32 fn_800952D8(s32 idx);

s16 FindAnimIX(struct socksys_named_anims_s *list, const char *name);

s32 fn_8009536C(struct socksys_joints_s *object, s16 *out, u32 selection);

void fn_800953D4(struct socksys_pois_s *object, struct numtx_s *basis, struct numtx_s *joints, struct nuvec_s *positions, struct numtx_s *matrices);

f32 fn_80095510(struct socksys_anim_ranges_s *list, s32 first, s32 second);

void fn_80095558(struct socksys_b_s *o, s32 id);

void fn_800955A8(struct socksys_list_s* list, struct socksys_anim_s* anim);

struct socksys_b_s *fn_80095630(struct socksys_b_s *o, s32 id, s32 a, s32 b);

f32 fn_80095688(struct socksys_list_s* l, s32 idx);

s16 fn_800956C0(struct socksys_b_s* o);

f32 fn_800956DC(struct socksys_list_s *list, s32 item, s32 component);

f32* fn_80095724(struct socksys_list_s* l, s32 idx);

s32 ParticlesPerFrame(f32 rate, f32 time);

s32 fn_800957E0(f32 rate, f32 time);

void fn_80095874(s32 a);

s32 FindGameDebris(void *arg0, s32 arg1);

s32 fn_800958F8(struct socksys_fx_s *l, s32 idx, void *pos);

s32 fn_8009595C(struct socksys_fx_s *effects, s32 index, f32 x, f32 y, f32 z);

s32 fn_800959D4(struct socksys_fx_s *effects, s32 index, void *position, s32 count, s32 a, s32 b);

s32 fn_80095A44(struct socksys_fx_s *effects, s32 index, const struct nuvec_s *position, s32 count, const struct nuvec_s *direction);

s32 fn_80095AF8(struct socksys_id_s *entries, s32 id, s32 *out);

void fn_80095B58(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, f32 farg0);

void fn_80095B7C(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, f32 farg0);

void fn_8009758C(struct socksys_rails_s *system, struct socksys_position_s *position);

void fn_80098190(struct socksys_rails_s *system, struct nuvec_s *pos, s32 rail, s32 segment, struct socksys_position_s *out);

void MoveSockPosition(struct socksys_rails_s *system, const struct socksys_position_s *source, f32 distance, struct socksys_position_s *position);

void fn_80098B70(struct socksys_rails_s *system, struct socksys_position_s *position, s32 rail_id, s32 segment, f32 fraction);

void fn_8009CAB4(s32 arg0, s32 arg1);

s32 fn_8009CAEC(const struct socksys_rail_s *rail, s32 index);

f32 fn_8009CB2C(s32 *arg0, void *arg1);

void fn_8009CB88(s32 *arg0, s32 arg1);

void fn_8009CBC4(s32 *arg0, s32 arg1);

void fn_8009CC00(s32 argc, char **argv);
struct socksys_anim_rec_full_s {
    u8 pad0[8];
    u16 flags;
    u8 padA[0xA];
    f32 playback_rate;
    f32 ref_speed;
    f32 max_rate;
};
struct socksys_model_full_s {
    u8 pad0[8];
    struct socksys_anim_rec_full_s **anims;
    void **anim_data;
};

/* Pool of asm-only fn_80095BA0, fn_80096824, fn_800962B4 (retail .rodata 0x8019E0A0..0x8019E168). */
static const char unk_8019E0A0[] = "../gameapi.legogc/camera/socksys/ngc_obj/../socksys.c";
static const char unk_8019E0D8[] = "Not enough memory to create SOCK system. Eejit.";
static const u32 unk_8019E108[9] = { 0x252E3269, 0, 0x2573252E, 0x32690000, 0x3F800000, 0x40A00000, 0x3F000000, 0x3E800000, 0x3F000000 };
static const char unk_8019E12C[] = "Buffer too small to generate SOCK information.";
static const u32 unk_8019E15C[3] = { 0, 0x3E800000, 0x3F000000 };

/* Retail .rodata 0x8019E024..0x8019E0A0 (stripped/unmatched pool). */
static const u32 unk_8019E024[31] = {
    0x736F636B, 0x5F63616D, 0x5F000000, 0x736F636B, 0x5F615F00, 0x736F636B, 0x5F625F00, 0x736F636B,
    0x5F635F00, 0x736F636B, 0x5F645F00, 0x736F636B, 0x5F6D6964, 0x5F000000, 0x736F636B, 0x5F6C6566,
    0x745F0000, 0x736F636B, 0x5F726967, 0x68745F00, 0x736F636B, 0x5F6C6F6F, 0x6B5F0000, 0x736F636B,
    0x5F6C6174, 0x6572616C, 0x5F000000, 0x736F636B, 0x5F747261, 0x636B696E, 0x5F000000,
};

void fn_8009758C(struct socksys_rails_s *system, struct socksys_position_s *position)
{
    if (system != NULL) {
        struct socksys_rail_s *rail = &system->rails[position->rail];
        s32 segment = position->segment;
        s32 next = position->next_segment;

        socksys_point_on_segment(&lbl_802C4EE8, rail->camera, segment, next, position->fraction);

        position->camera_rotation.x = (s32)(rail->camera_rotations[segment].x +
            (f32)socksys_rotation_delta(rail->camera_rotations[segment].x, rail->camera_rotations[next].x)
                * position->fraction);
        position->camera_rotation.y = (s32)(rail->camera_rotations[segment].y +
            (f32)socksys_rotation_delta(rail->camera_rotations[segment].y, rail->camera_rotations[next].y)
                * position->fraction);
        position->midpoint_rotation.x = (s32)(rail->midpoint_rotations[segment].x +
            (f32)socksys_rotation_delta(rail->midpoint_rotations[segment].x, rail->midpoint_rotations[next].x)
                * position->fraction);
        position->midpoint_rotation.y = (s32)(rail->midpoint_rotations[segment].y +
            (f32)socksys_rotation_delta(rail->midpoint_rotations[segment].y, rail->midpoint_rotations[next].y)
                * position->fraction);

        position->segment_position = (f32)position->segment + position->fraction;
        position->normalized_position = position->segment_position /
            (rail->flag2f ? (f32)(rail->segment_count + 1) : (f32)(s32)rail->segment_count);
    }
}

/* Pool of asm-only fn_80097948 (retail .rodata 0x8019E170..0x8019E178). */
static const u32 unk_8019E170[2] __attribute__((section(".rodata"))) = { 0, 0x49742400 };

void fn_80098190(struct socksys_rails_s *system, struct nuvec_s *pos, s32 rail, s32 segment,
                 struct socksys_position_s *out)
{
    s32 retried = 0;
    s32 forced;
    s32 current;
    s32 count;
    s32 tries;
    s32 i;
    s32 blocked;
    u32 mask;
    struct socksys_position_s *best;
    struct socksys_position_s *entry;
    f32 best_dist;
    f32 dist;

    if (system == NULL) {
        out->rail = -1;
        out->segment = -1;
        out->flag2b = retried;
        return;
    }
    forced = lbl_80408E3C;
    lbl_80408E3C = -1;
    ((void *(*)())memset)(lbl_8019E17C[0], 0, 0xE0);
    lbl_803D9A4C = *pos;
    current = rail;
    count = 0;
    best = NULL;
    best_dist = 1.0e+06f;
    tries = 0x20;
    if (forced != -1) {
        rail = forced;
        segment = -1;
        tries = 1;
    }
    if (rail == -1) {
        rail = 0;
        segment = -1;
    }
retry:
    blocked = 0;
    mask = 0;
    for (i = 0; i < tries; i++) {
        if (!(*(u16 *)((u8 *)&system->rails[rail] + 0x64) & 0x200)) {
            if (forced == -1 && !retried && current != -1 && rail != current &&
                fn_8009CAEC(&system->rails[current], rail)) {
                blocked = 1;
            } else {
                entry = &lbl_803D996C[count];
                dist = fn_80097948(system, pos, entry, rail, segment);
                if (entry->rail != -1) {
                    entry->rail_point = lbl_802C4EDC;
                    entry->camera_point = lbl_802C4EE8;
                    if (best == NULL || dist < best_dist) {
                        best_dist = dist;
                        best = entry;
                    }
                    mask |= 1 << rail;
                    count++;
                    if (count == 4) {
                        break;
                    }
                }
            }
        }
        rail = (rail + 1) % 32;
        segment = -1;
    }
    if (best != NULL) {
        *out = *best;
        out->rail_mask = mask;
        out->flag2b = 0;
        if (retried) {
            out->flag2b = 1;
        }
    } else if (blocked) {
        retried = 1;
        rail = 0;
        segment = -1;
        forced = -1;
        count = 0;
        tries = 0x20;
        goto retry;
    } else {
        out->rail = -1;
        out->segment = -1;
        out->flag2b = 0;
    }
    out->flag2a = count;
    lbl_8040AF4C = best;
    lbl_8040AF50 = count;
    lbl_8040AF44 = *(struct socksys_pair_s *)out;
}

/* Pool of asm-only fn_80098190 (retail .rodata 0x8019E17C..0x8019E180). */
static const u32 unk_8019E17C[1] __attribute__((section(".rodata"))) = { 0 };

void MoveSockPosition(struct socksys_rails_s *system, const struct socksys_position_s *source,
                      f32 distance, struct socksys_position_s *position)
{
    *position = *source;
    if (system != NULL && position->rail != -1 && distance != 0.0f) {
        s32 direction = 1;
        s32 limit;
        struct socksys_rail_s *rail;
        struct nuvec_s *point;

        if (!(distance > 0.0f)) {
            direction = 2;
            distance = -distance;
        }
        rail = &system->rails[position->rail];
        point = &position->rail_point;
        if (rail->flag2f) {
            limit = rail->segment_count + 1;
        } else {
            limit = rail->segment_count;
        }

    next_segment:
        {
            struct nuvec_s *from;
            struct nuvec_s *to;
            struct nuvec_s *target;
            f32 remaining;
            position->next_segment = position->segment + 1;

            if (position->next_segment == limit && rail->flag2f) {
                position->next_segment = 0;
            }

            socksys_segment_endpoints(rail, position, &from, &to);

            target = from;
            if (direction == 1) {
                target = to;
            }
            remaining = NuVecDist(point, target, NULL);
            if (distance > remaining) {
                distance -= remaining;
                *point = *target;
                position->fraction = 0.0f;
                if (direction == 1) {
                    if (rail->flag2f) {
                        position->segment++;
                        if (position->segment == limit) {
                            position->segment = 0;
                        }
                    } else if (position->segment < limit) {
                        position->segment++;
                    } else {
                        goto finished;
                    }
                } else {
                    if (rail->flag2f) {
                        position->segment--;
                        if (position->segment == -1) {
                            position->segment = rail->segment_count;
                        }
                    } else if (position->segment > 0) {
                        position->segment--;
                    } else {
                        goto finished;
                    }
                }
                goto next_segment;
            }

            if (remaining > 0.0f && distance > 0.0f) {
                f32 fraction = distance / remaining;
                f32 from_distance;
                point->x += (target->x - point->x) * fraction;
                point->y += (target->y - point->y) * fraction;
                point->z += (target->z - point->z) * fraction;

                socksys_segment_endpoints(rail, position, &from, &to);
                from_distance = NuVecDist(from, point, NULL);
                position->fraction = from_distance / NuVecDist(from, to, NULL);
            } else {
                position->fraction = 0.0f;
            }
        }
    finished:
        fn_8009758C(system, position);
        position->camera_point = lbl_802C4EE8;
    }
}

/* Pool of asm-only fn_80098858 (retail .rodata 0x8019E184..0x8019E198). */
static const u32 unk_8019E184[5] = { 0x3F800000, 0, 0, 0x43300000, 0x80000000 };

void fn_80098B70(struct socksys_rails_s *system, struct socksys_position_s *position,
                 s32 rail_id, s32 segment, f32 fraction)
{
    position->rail = -1;
    if (system != NULL && (u32)rail_id <= 31) {
        struct socksys_rail_s *rail = &system->rails[rail_id];
        struct nuvec_s *out;
        struct nuvec_s *from;
        struct nuvec_s *to;
        s32 limit;

        if (rail->flag2f) {
            limit = rail->segment_count + 1;
            if (segment > limit) {
                segment = 0;
            }
        } else {
            limit = rail->segment_count;
            if (segment > limit) {
                segment = limit;
            }
        }
        if (segment < 0) {
            segment = 0;
        }
        if (fraction < 0.0f) {
            fraction = 0.0f;
        } else if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        position->fraction = fraction;
        position->rail = rail_id;
        position->segment = segment;
        position->next_segment = segment + 1;
        if (position->next_segment == limit && rail->flag2f) {
            position->next_segment = 0;
        }
        position->flag2a = 1;
        position->flag2b = 0;
        position->rail_mask = 1U << rail_id;
        fn_8009758C(system, position);

        position->camera_point = lbl_802C4EE8;
        out = &position->rail_point;
        socksys_segment_endpoints(rail, position, &from, &to);
        // This fallback is shared with other retail interpolation paths.
        if (out == NULL) {
            out = &lbl_802C4EDC;
        }
        out->x = (to->x - from->x) * position->fraction + from->x;
        out->y = (to->y - from->y) * position->fraction + from->y;
        out->z = (to->z - from->z) * position->fraction + from->z;
    }
}

void fn_8009CAB4(s32 arg0, s32 arg1) {
    s32 temp_r11;
    s32 temp_r8;
    s32 var_r11;

    var_r11 = arg1;
    if (arg1 < 0) {
        var_r11 = arg1 + 0x1F;
    }
    temp_r8 = arg0 + 0xD8;
    temp_r11 = (var_r11 >> 5) * 4;
    *(s32 *)(temp_r8 + temp_r11) = *(s32 *)(temp_r8 + temp_r11) | (1 << (arg1 & 0x1F));
}

s32 fn_8009CAEC(const struct socksys_rail_s *rail, s32 index)
{
    // Signed operands keep ProDG from turning the mask into a right shift.
    s32 flags = (s32)rail->overlapExclusionMask[index / 32];
    s32 mask = (s32)(1U << (index & 31));

    if (flags & mask) {
        return 1;
    }
    return 0;
}

/* Pool of asm-only fn_80098D48, SockSysCamera, fn_8009C2A4 (retail .rodata 0x8019E1A0..0x8019E4F4). */
static const char unk_8019E1A0[] = "sock_start=";
static const char unk_8019E1AC[] = "sock_end";
static const u32 unk_8019E1B8[2] __attribute__((section(".rodata"))) = { 0x63697263, 0x75697400 };
static const char unk_8019E1C0[] = "current_speed=";
static const char unk_8019E1D0[] = "mid_range_inner=";
static const char unk_8019E1E4[] = "mid_range_outer=";
static const char unk_8019E1F8[] = "mid_force_yscale=";
static const char unk_8019E20C[] = "mid_force=y";
static const char unk_8019E218[] = "mid_force=xz";
static const char unk_8019E228[] = "mid_force=xyz";
static const char unk_8019E238[] = "mid_force_down";
static const char unk_8019E248[] = "cam_scale_lateral";
static const char unk_8019E25C[] = "cam_look_ratio=";
static const char unk_8019E26C[] = "cam_look_ratio_y=";
static const char unk_8019E280[] = "campos_seek=";
static const char unk_8019E290[] = "camang_seek=";
static const char unk_8019E2A0[] = "cam_segments_ahead=";
static const char unk_8019E2B4[] = "cam_lateral_ratio=";
static const char unk_8019E2C8[] = "cam_vertical_ratio=";
static const char unk_8019E2DC[] = "cam_x_offset=";
static const char unk_8019E2EC[] = "cam_y_offset=";
static const char unk_8019E2FC[] = "cam_z_offset=";
static const char unk_8019E30C[] = "cam_rail_offset=";
static const char unk_8019E320[] = "cam_arena_offset=";
static const char unk_8019E334[] = "offset_blend_ratio=";
static const char unk_8019E348[] = "offset_blend_x_ratio=";
static const char unk_8019E360[] = "offset_blend_y_ratio=";
static const char unk_8019E378[] = "offset_blend_z_ratio=";
static const char unk_8019E390[] = "cam_dist_to_target=";
static const char unk_8019E3A4[] = "cam_dist_ratio=";
static const char unk_8019E3B4[] = "ignore_socks=";
static const char unk_8019E3C4[] = "y_limits";
static const u32 unk_8019E3D0[2] __attribute__((section(".rodata"))) = { 0x6E616D65, 0x3D220000 };
static const char unk_8019E3D8[] = "move_angle=";
static const char unk_8019E3E4[] = "cam_behind_setting=";
static const char unk_8019E3F8[] = "cam_blend_time=";
static const char unk_8019E408[] = "cam_1player_zoom=";
static const char unk_8019E41C[] = "cam_pullback_ratio=";
static const char unk_8019E430[] = "player_drift";
static const char unk_8019E440[] = "cam_height_above_terrain=";
static const char unk_8019E45C[] = "cam_shake=";
static const char unk_8019E468[] = "burnout_threshold=";
static const char unk_8019E47C[] = "burnout_intensity=";
static const char unk_8019E490[] = "burnout_flare=";
static const u32 unk_8019E4A0[21] = { 0x6F626A3D, 0x22000000, 0, 0x3F800000, 0x3F800000, 0, 0, 0, 0x3F800000, 0, 0, 0, 0x43300000, 0x80000000, 0x3F800000, 0x3F000000, 0x40A00000, 0x49F42400, 0x43300000, 0x80000000, 0x3F800000 };

f32 fn_8009CB2C(s32 *arg0, void *arg1) {
    u8 temp_r0;
    void *temp_r9;

    if (arg0 != NULL) {
        temp_r0 = (*(u8 *)((s8 *)(arg1) + (1)));
        if ((s8) temp_r0 != -1) {
            temp_r9 = (*(s32 *)((s8 *)((((s8) temp_r0 * 0x104) + *arg0)) + (0x30))) + ((*(s16 *)((s8 *)(arg1) + (2))) << 7);
            return ((*(f32 *)((s8 *)(temp_r9) + (0x78))) * (*(f32 *)((s8 *)(arg1) + (4)))) + (*(f32 *)((s8 *)(temp_r9) + (0x7C)));
        }
    }
    return 0.0f;
}

void fn_8009CB88(s32 *arg0, s32 arg1) {
    void *temp_r9;

    if ((arg0 != NULL) && (arg1 >= 0) && (arg1 <= 0x1F)) {
        temp_r9 = (arg1 * 0x104) + *arg0;
        (*(u16 *)((s8 *)(temp_r9) + (0x64))) = (u16) ((*(u16 *)((s8 *)(temp_r9) + (0x64))) & 0xFDFF);
    }
}

void fn_8009CBC4(s32 *arg0, s32 arg1) {
    void *temp_r9;

    if ((arg0 != NULL) && (arg1 >= 0) && (arg1 <= 0x1F)) {
        temp_r9 = (arg1 * 0x104) + *arg0;
        (*(u16 *)((s8 *)(temp_r9) + (0x64))) = (u16) ((*(u16 *)((s8 *)(temp_r9) + (0x64))) | 0x200);
    }
}

extern f32 fn_800215F0(void *);
