#include "types.h"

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

extern f32 lbl_8019E4F4[];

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

extern f32 lbl_8019E178[];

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

f32 AnimDuration(s32 character, s32 anim, f32 start, f32 end, s32 subtract_blend) {
    f32 duration;
    struct socksys_model_s *model;

    if (character < 0 || character >= lbl_80408DF0->character_count)
        return lbl_8019DF68[0];
    if (anim < 0 || anim >= lbl_80408DF0->anim_capacity)
        return lbl_8019DF68[0];
    if (lbl_80408DF0->ids[character] == -1)
        return lbl_8019DF68[0];

    model = &lbl_80408DF0->models[lbl_80408DF0->ids[character]];
    if (model->anim_data[anim] == NULL)
        return lbl_8019DF68[0];

    duration = fn_800215F0(model->anim_data[anim]);
    if (start >= lbl_8019DF6C[0] && start < duration) {
        if (end >= lbl_8019DF6C[0] && end < duration && end > start) {
            duration = end - start;
        } else {
            duration -= start;
        }
    } else if (end >= lbl_8019DF6C[0] && end < duration && end > start) {
        duration = end - lbl_8019DF6C[0];
    } else {
        duration -= lbl_8019DF6C[0];
    }

    duration *= (lbl_8019DF6C[0] / (model->anims[anim]->playback_rate / lbl_8019DF70[0])) * lbl_8019DF74[0];
    lbl_8040AF3C = model->anims[anim]->blend_out_time;
    if (subtract_blend != 0) {
        duration -= lbl_8040AF3C;
    }
    return duration;
}

void fn_80093D84(void *destination, void *motion, void *position, void *unused,
                 void *translation, f32 unused_time, s32 include_y)
{
    struct numtx_s *out = destination;
    struct socksys_motion_s *state = motion;
    struct nuvec_s *pos = position;
    struct nuvec_s *base = translation;
    struct nuvec_s offset;
    s16 index;

    if (state->last_time > state->time) {
        state->last_position = *pos;
    }
    state->motion.x = pos->x - state->last_position.x;
    state->motion.y = include_y ? pos->y - state->last_position.y : lbl_8019DF90[0];
    state->motion.z = pos->z - state->last_position.z;
    NuVecMtxRotate(&state->motion, &state->motion, &state->basis);
    if (!include_y) {
        state->motion.y = lbl_8019DF90[0];
    }
    state->last_position = *pos;
    index = state->anim;
    state->last_time = state->time;
    if (index != -1) {
        struct socksys_offset_anims_s *animations = state->animations;
        f32 x;
        offset.x = animations->anims[index]->offset.x;
        x = base->x + offset.x;
        offset.z = animations->anims[index]->offset.z;
        out->_30 = x;
        out->_32 = base->z + offset.z;
        if (!include_y) {
            goto horizontal;
        }
        offset.y = state->animations->anims[state->anim]->offset.y;
        out->_31 = base->y + offset.y;
    } else {
        out->_30 = base->x;
        if (include_y) {
            out->_31 = base->y;
        }
        out->_32 = base->z;
    }
    if (include_y && state->motion.y == lbl_8019DF90[0]) {
        state->motion.y = lbl_8019DF94[0];
        return;
    }
horizontal:
    if (state->motion.x == lbl_8019DF90[0] && state->motion.z == lbl_8019DF90[0]) {
        state->motion.x = lbl_8019DF94[0];
    }
}

void fn_80094F90(s32 a)
{
    lbl_80408DE4 = a;
}

s32 fn_80094F98(void)
{
    return lbl_80408DE4;
}

/* Retail .rodata 0x8019DF68..0x8019DFA8 (stripped/unmatched pool). */
static const u32 unk_8019DF68[16] = {
    0, 0x3F800000, 0x41F00000, 0x3D088889, 0, 0x41F00000, 0x3F800000, 0,
    0x3F800000, 0x3F000000, 0, 0x2D2FEBFF, 0, 0x7F7FFFFF, 0x2D2FEBFF, 0,
};

void fn_80094FA0(struct socksys_speed_s *object)
{
    f32 horizontal_sq;
    f32 zero = 0.0f;
    f32 x = object->velocity.x;
    f32 speed;

    if (x != zero || object->velocity.z != zero) {
        f32 z = object->velocity.z;
        f32 y;
        horizontal_sq = x * x + z * z;

        speed = NuFsqrt(horizontal_sq);
        y = object->velocity.y;
        object->horizontal_speed = speed;
        if (y != zero) {
            speed = NuFsqrt(y * y + horizontal_sq);
        }
    } else {
        object->horizontal_speed = zero;
        speed = fn_8000ED40(object->velocity.y);
    }
    object->speed = speed;
}

struct socksys_table_s *fn_80095038(s32 stride, u32 *current, u32 *end)
{
    struct socksys_table_s *table = fn_8008F0C8(current, end, sizeof(*table));

    if (table != NULL) {
        ((void *(*)())memset)(table, 0, sizeof(*table));
        if (stride != 0) {
            u32 size = stride << 6;
            if ((table->items = fn_8008F0C8(current, end, size)) != NULL) {
                table->stride = stride;
                memset((s32)table->items, 0, size);
            }
        }
    }
    return table;
}

struct relation_object *fn_800950D0(struct relation_pool *pool)
{
    struct relation_object *object;
    u32 index;

    if (pool != NULL) {
        object = pool->objects;
        for (index = 0; index < 64; index++) {
            if (object->occupied == 0) {
                object->word0 = 0;
                object->occupied = 1;
                object->index = index;
                return object;
            }
            object = (struct relation_object *)((u8 *)object + pool->stride);
        }
    }
    return NULL;
}

void fn_80095128(struct relation_pool* pool, struct relation_object* object)
{
    u64* masks;
    struct relation_object* p;
    s32 i;
    if (pool != NULL && object != NULL) {
        if (pool->masks != NULL) {
            p = pool->objects;
            for (i = 64; i != 0; i--) {
                masks = pool->masks;
                if (p->flags < 0) {
                    u64* mask = &masks[p->index];
                    *mask &= ~__ashldi3(1ULL, object->index);
                }
                p = (struct relation_object*)((u8*)p + pool->stride);
            }
            pool->masks[object->index] = 0;
        }
        memset(object, 0, pool->stride);
    }
}

void fn_800951FC(void *arg0) {
    if (arg0 != NULL) {
        memset((*(s32 *)((s8 *)(arg0) + (4))), 0, (*(s32 *)((s8 *)(arg0) + (0))) << 6);
    }
}

void fn_80095234(struct socksys_anim_state_s *state)
{
    state->index = 0;
    state->unknown02 = 0;
    state->unknown03 = 0;
    state->unknown04 = 0;

    if (lbl_80408DF0->anim_capacity != 0) {
        memset((s32)state->definitions, 0, lbl_80408DF0->anim_capacity * 4);
        memset((s32)state->data, 0, lbl_80408DF0->anim_capacity * 4);
        memset((s32)state->names, 0, lbl_80408DF0->anim_capacity * 4);
    }
    ((void *(*)())memset)(state->unknown14, 0, sizeof(state->unknown14));
}

s32 fn_800952D8(s32 idx)
{
    if (lbl_80408DF0->ids[idx] != -1) {
        return 1;
    }
    return 0;
}

s16 FindAnimIX(struct socksys_named_anims_s *list, const char *name)
{
    struct socksys_named_anim_s *anim;
    const char *entry_name;

    if (list != NULL) {
        anim = list->anims;
        for (; anim != NULL && (entry_name = anim->name, entry_name != NULL); anim++) {
            if (NuStrICmp((s32)name, (s32)anim->name) == 0) {
                return anim->index;
            }
        }
    }
    return -1;
}

s32 fn_8009536C(struct socksys_joints_s *object, s16 *out, u32 selection)
{
    s32 count;
    u32 bit;
    s32 index;

    if (object == NULL) {
        return 0;
    }
    count = 0;
    bit = 1;
    for (index = 0; index < 32 && object->list->count > index; index++, bit <<= 1) {
        if (selection & bit) {
            *out = index;
            count++;
            out++;
        }
    }
    return count;
}

void fn_800953D4(struct socksys_pois_s *object, struct numtx_s *basis, struct numtx_s *joints,
                 struct nuvec_s *positions, struct numtx_s *matrices)
{
    struct numtx_s matrix;
    s32 index;

    if (positions != NULL || matrices != NULL) {
        for (index = 0; index < 16; index++) {
            if (object->present[index] != 0) {
                fn_8002B49C(object->hierarchy, (u8)index, basis, joints, &matrix);
                if (positions != NULL) {
                    positions[index] = *(struct nuvec_s *)&matrix._30;
                }
                if (matrices != NULL) {
                    matrices[index] = matrix;
                }
            }
        }
    }
}

f32 fn_80095510(struct socksys_anim_ranges_s *list, s32 first, s32 second)
{
    struct socksys_anim_range_s *a = list->ranges[first];
    struct socksys_anim_range_s *b;
    f32 duration;

    if (a == NULL) {
missing:
        return lbl_8019DFAC[0];
    }
    b = list->ranges[second];
    if (b == NULL) {
        goto missing;
    }
    duration = b->end;
    if (a->start < duration) {
        duration = a->start;
    }
    return duration;
}

void fn_80095558(struct socksys_b_s *o, s32 id) {
    f32 z;
    if (o != NULL) {
        z = lbl_8019DFB0[0];
        o->s46 = id;
        o->s44 = id;
        o->s42 = id;
        o->f4 = z;
        o->f14 = z;
        o->f0 = z;
        o->b3c = 4;
        o->s52 = -1;
        o->flag = 0;
        o->b4e = 0;
        o->b4c = 0;
        o->b4d = 0;
    }
}

void fn_800955A8(struct socksys_list_s* list, struct socksys_anim_s* anim)
{
    f32 time;
    if (list != NULL && anim != NULL && list->present[anim->index] != 0) {
        time = fn_8000C038();
        time = time * (fn_800215F0((void*)list->present[anim->index]) - lbl_8019DFB4[0]) + lbl_8019DFB4[0];
        anim->time = time;
    }
}

struct socksys_b_s *fn_80095630(struct socksys_b_s *o, s32 id, s32 a, s32 b) {
    if (o->flag != 0) {
        if (a != 0 && o->s40 == id) {
            return (struct socksys_b_s *)&o->f14;
        }
        if (b != 0 && o->s3e == id) {
            return (struct socksys_b_s *)&o->f10;
        }
    } else if (o->s42 == id) {
        return o;
    }
    return NULL;
}

f32 fn_80095688(struct socksys_list_s* l, s32 idx)
{
    if (idx != -1 && l->present[idx] != 0) {
        return l->items[idx]->f20;
    }
    return lbl_8019DFB8[0];
}

s16 fn_800956C0(struct socksys_b_s* o)
{
    if (o->flag != 0) {
        return o->s40;
    }
    return o->s42;
}

f32 fn_800956DC(struct socksys_list_s *list, s32 item, s32 component)
{
    if (list->present[item] != 0 && component >= 0 && component < 4) {
        return list->items[item]->values[component];
    }
    return lbl_8019DFBC[0];
}

f32* fn_80095724(struct socksys_list_s* l, s32 idx)
{
    if (l->present[idx] != 0) {
        return &l->items[idx]->values[0];
    }
    return 0;
}

s32 ParticlesPerFrame(f32 rate, f32 time)
{
    s32 scaled = (s32)((rate * lbl_8019DFC4[0]) * (time * lbl_8019DFC8[0]));
    s32 count = 0;
    while (scaled > 0xffff) {
        scaled -= 0x10000;
        count++;
    }
    if ((NuRandInt() >> 16) < (u32)scaled)
        count++;
    return count;
}

s32 fn_800957E0(f32 rate, f32 time)
{
    s32 scaled = (s32)(((rate / lbl_8019DFCC[0]) * lbl_8019DFD0[0]) * (time * lbl_8019DFCC[0]));
    s32 count = 0;
    while (scaled > 0xffff) {
        scaled -= 0x10000;
        count++;
    }
    if ((NuRandInt() >> 16) < (u32)scaled)
        count++;
    return count;
}

void fn_80095874(s32 a)
{
    lbl_8040AF38 = a;
}

s32 FindGameDebris(void *arg0, s32 arg1) {
    s32 var_r30;
    s32 var_r31;

    var_r31 = (*(s32 *)((s8 *)(arg0) + (0)));
    if (var_r31 < (s32) (*(s32 *)((s8 *)(arg0) + (4)))) {
        var_r30 = var_r31 * 0x14;
loop_2:
        if (NuStrICmp(arg1, (*(s32 *)((s8 *)(arg0) + (8))) + var_r30 + 4) == 0) {
            return var_r31;
        }
        var_r31 += 1;
        var_r30 += 0x14;
        if (var_r31 >= (s32) (*(s32 *)((s8 *)(arg0) + (4)))) {
            goto block_5;
        }
        goto loop_2;
    }
block_5:
    return -1;
}

s32 fn_800958F8(struct socksys_fx_s *l, s32 idx, void *pos) {
    s32 sp8;

    if (idx >= 0 && idx < l->count && l->items[idx].id != -1) {
        sp8 = -1;
        fn_80063E14(&sp8, l->items[idx].id, pos, 1);
        return 1;
    }
    return 0;
}

s32 fn_8009595C(struct socksys_fx_s *effects, s32 index, f32 x, f32 y, f32 z)
{
    struct nuvec_s pos;
    s32 handle;

    if (index >= 0 && index < effects->count && effects->items[index].id != -1) {
        pos.x = x;
        pos.y = y;
        pos.z = z;
        handle = -1;
        fn_80063E14(&handle, effects->items[index].id, &pos, 1);
        return 1;
    }
    return 0;
}

s32 fn_800959D4(struct socksys_fx_s *effects, s32 index, void *position, s32 count, s32 a, s32 b)
{
    s32 id;

    if (index >= 0 && index < effects->count && (id = effects->items[index].id) != -1 && count > 0) {
        fn_80063E40(id, position, count, (s16)a, (s16)b);
        return 1;
    }
    return 0;
}

s32 fn_80095A44(struct socksys_fx_s *effects, s32 index, const struct nuvec_s *position, s32 count,
                const struct nuvec_s *direction)
{
    struct nuvec_s zero;
    struct nuvec_s *zero_direction;
    if (index >= 0 && index < effects->count && effects->items[index].id != -1 && count > 0) {
        zero_direction = &zero;
        ((void *(*)())memset)(zero_direction, 0, sizeof(zero));
        if (direction == NULL) {
            direction = zero_direction;
        }
        fn_80063F80(effects->items[index].id, position, direction, count, 0, 0);
        return 1;
    }
    return 0;
}

s32 fn_80095AF8(struct socksys_id_s *entries, s32 id, s32 *out)
{
    if (entries != NULL) {
        s32 index = 0;
        while (entries->id != 0xff) {
            if (entries->id == id) {
                if (out != NULL) {
                    *out = index;
                }
                return 1;
            }
            entries++;
            index++;
        }
    }
    if (out != NULL) {
        *out = -1;
    }
    return 0;
}

void fn_80095B58(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, f32 farg0) {
    fn_80093D84(arg0, arg1, arg2, arg3, arg4, farg0, 0);
}

void fn_80095B7C(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, f32 farg0) {
    fn_80093D84(arg0, arg1, arg2, arg3, arg4, farg0, 1);
}

/* Retail .rodata 0x8019DFB0..0x8019E168 (stripped/unmatched pool). */
static const u32 unk_8019DFB0[110] = {
    0x3F800000, 0x3F800000, 0, 0, 0, 0x47800000, 0x42700000, 0x42700000,
    0x47800000, 0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F,
    0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54,
    0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x736F636B, 0x5F63616D, 0x5F000000,
    0x736F636B, 0x5F615F00, 0x736F636B, 0x5F625F00, 0x736F636B, 0x5F635F00, 0x736F636B, 0x5F645F00,
    0x736F636B, 0x5F6D6964, 0x5F000000, 0x736F636B, 0x5F6C6566, 0x745F0000, 0x736F636B, 0x5F726967,
    0x68745F00, 0x736F636B, 0x5F6C6F6F, 0x6B5F0000, 0x736F636B, 0x5F6C6174, 0x6572616C, 0x5F000000,
    0x736F636B, 0x5F747261, 0x636B696E, 0x5F000000, 0x2E2E2F67, 0x616D6561, 0x70692E6C, 0x65676F67,
    0x632F6361, 0x6D657261, 0x2F736F63, 0x6B737973, 0x2F6E6763, 0x5F6F626A, 0x2F2E2E2F, 0x736F636B,
    0x7379732E, 0x63000000, 0x4E6F7420, 0x656E6F75, 0x6768206D, 0x656D6F72, 0x7920746F, 0x20637265,
    0x61746520, 0x534F434B, 0x20737973, 0x74656D2E, 0x2045656A, 0x69742E00, 0x252E3269, 0,
    0x2573252E, 0x32690000, 0x3F800000, 0x40A00000, 0x3F000000, 0x3E800000, 0x3F000000, 0x42756666,
    0x65722074, 0x6F6F2073, 0x6D616C6C, 0x20746F20, 0x67656E65, 0x72617465, 0x20534F43, 0x4B20696E,
    0x666F726D, 0x6174696F, 0x6E2E0000, 0, 0x3E800000, 0x3F000000,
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
    best_dist = lbl_8019E178[0];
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

/* Retail .rodata 0x8019E170..0x8019E180 (stripped/unmatched pool). */
static const u32 unk_8019E170[4] = {
    0, 0x49742400, 0x49742400, 0,
};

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

/* Retail .rodata 0x8019E184..0x8019E198 (stripped/unmatched pool). */
static const u32 unk_8019E184[5] = {
    0x3F800000, 0, 0, 0x43300000, 0x80000000,
};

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
    return lbl_8019E4F4[0];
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

void fn_8009CC00(s32 argc, char **argv) {
    volatile s32 end;
    s32 count;
    char **args;
    f32 a;
    f32 b;

    fn_800055EC(lbl_80408E58);
    fn_80038628(0x4000, &lbl_8040AF54, &lbl_8040AF58, 0);
    lbl_80408F68 = lbl_8040AF54;
    lbl_80408F8C = lbl_8040AF54 + lbl_8040AF58;
    Menu_InitDefinitions();
    lbl_80407E08 = 1;
    lbl_804093AC = -1;
    count = argc - 1;
    args = argv + 1;
    for (; count > 0; args++, count--) {
        fn_8011A83C(&count, &args);
    }
    lbl_80408E68 = 0;
    end = lbl_80408F8C;
    NuInitHardware(&lbl_80408F68, (s32 *)&end, 10, lbl_803D9A58, 11, lbl_803D9A58 + 0x5C, 0);
    lbl_8040AF5C = NuCameraCreate();
    fn_800D9784();
    fn_8009E174();
    fn_8011E864();
    /* Keep the three stores ahead of the final constant load. */
    do {
        fn_8011EB70(lbl_80409410);
        do {
            if (fn_80027348() == 0) {
                a = lbl_8019E5A8[0];
                b = lbl_8019E5AC[0];
            } else {
                a = lbl_8019E5B0[0];
                b = lbl_8019E5B4[0];
            }
            lbl_80408E9C = a;
        } while (0);
        lbl_80408EA0 = b;
    } while (0);
    lbl_80408E98 = a;
    lbl_8040835C = lbl_8019E5B8[0];
}

extern f32 fn_800215F0(void *);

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

f32 fn_80093428(struct socksys_model_full_s *model, struct socksys_b_s *state, s32 anim_idx,
                f32 time, f32 dt, f32 speed, f32 rev_scale,
                s32 set_flags, u8 *reverse, s32 allow_reverse)
{
    struct socksys_anim_rec_full_s *anim;
    f32 rate;
    f32 duration;
    s32 looped = 0;

    anim = model->anims[anim_idx];
    rate = anim->playback_rate;
    if (anim->ref_speed > 0.0f) {
        f32 max_rate = anim->max_rate;
        rate *= speed / anim->ref_speed;
        if (rate < 0.0f) {
            if (max_rate < 0.0f && rate < max_rate) {
                rate = max_rate;
            }
        } else {
            if (max_rate > 0.0f && rate > max_rate) {
                rate = max_rate;
            }
        }
    }

    rate *= (*reverse != 0) ? -(dt * rev_scale) / 30.0f : dt / 30.0f;
    time += rate;
    duration = fn_800215F0(model->anim_data[anim_idx]);

    if (rate < 0.0f) {
        if (set_flags != 0) {
            state->b3c |= 8;
        }
        if (time < 1.0f) {
            if (model->anims[anim_idx]->flags & 2) {
                if (duration > 1.0f) {
                    do {
                        time += duration - 1.0f;
                    } while (time < 1.0f);
                } else {
                    time = 1.0f;
                }
                if (set_flags != 0) {
                    state->b3c |= 2;
                }
                looped = 1;
            } else {
                time = 1.0f;
                if (set_flags != 0) {
                    state->b3c |= 1;
                }
            }
        }
    } else if (time > duration) {
        if (model->anims[anim_idx]->flags & 2) {
            if (duration > 1.0f) {
                do {
                    time -= duration - 1.0f;
                } while (time > duration);
            } else {
                time = 1.0f;
            }
            if (set_flags != 0) {
                state->b3c |= 2;
            }
            looped = 1;
        } else {
            time = duration;
            if (set_flags != 0) {
                state->b3c |= 1;
            }
        }
    }

    if (looped != 0) {
        if (*reverse != 0) {
            if (allow_reverse == 0) {
                *reverse = 0;
            }
        } else if (allow_reverse != 0 && (model->anims[anim_idx]->flags & 0x80)) {
            *reverse = 1;
        }
    }

    return time;
}
