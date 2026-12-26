#include "common.h"
#include "structs/moby_trail.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/save.h"

extern void gfx_project_world_point_to_screen(void *screen_out, void *world_pos);

#define RAC2_T_V4_F36D8A248
#define RAC2_T_M4_F36D8A248
#define RAC2_T_SRC_F66766F2B
#define RAC2_T_LIST_F66766F2B


typedef struct {
    Vec4f r[4];
} M4;

extern void euler_to_matrix(M4 *, Vec4f *);

#ifndef RAC2_T_V4TI_F36D8A248
#define RAC2_T_V4TI_F36D8A248
#endif

extern void multiply_matrix(M4 *, M4 *, Vec4f *);

extern void mat_get_euler_angles(M4 *, Vec4f *);

typedef int BatchA_A06_s32;

typedef short BatchA_A06_BatchAs16;


typedef struct {
    char pad0[256];       /* 0   */
    int a[4];             /* 256 */
    int b[4];             /* 272 */
    Moby *c[4];            /* 288 */
    float d[4];           /* 304 */
    int pad320;           /* 320 */
    Moby *src;             /* 324 */
    int count;            /* 328 */
} List;

typedef struct SmallSlotReset128Owner {
    unsigned char prefix_00[0x120];
    void *slots_120[10];
    int count_148;
    int active_14c;
} SmallSlotReset128Owner;


typedef struct {
    u8 prefix[0x40];
    void *payload;
    u32 unused44;
    short key;
    u8 marker;
    u8 unused4b;
    u8 selector;
    u8 tail[3];
} GornRecordWrite64;


extern float fast_subtract_rotations(float a, float b);


extern void euler_to_matrix(M4 *, Vec4f *);

extern void multiply_matrix(M4 *, M4 *, Vec4f *);

extern void mat_get_euler_angles(M4 *, Vec4f *);


extern void DeleteMoby(void *object);

extern u8 g_level_slot_table;

extern s32 g_double_buffer_index __attribute__((sda));


extern void moby_update_ground_check(void);


extern int moby_is_in_special_class_range(char *);


extern int g_screen_offset_x __attribute__((sda));

extern int g_screen_offset_y __attribute__((sda));


extern void gravity_get_up_direction(char *, char *, int);

extern int g_hero_height_zone_active;


extern void func_L00_003252C8_1(u8 *) __asm__("func_L00_003252C8");

extern void gravity_offset_position(void *, float *, float *, float);

extern void mat_align_to_dir(void *, void *, void *);

extern void resident_msg_box_init_localized(void);

extern unsigned char g_game_flag_table[];


#ifndef RAC2_T_V4_F36D8A248
#endif

#ifndef RAC2_T_M4_F36D8A248
#endif

#ifndef RAC2_T_SRC_F66766F2B
#endif

#ifndef RAC2_T_LIST_F66766F2B
#endif

/* Measured partial layouts; original type and game roles are unknown. */


ASM_FUNC("asm/levels", compute_moby_joint_matrices_spr);

/* computes a scalar complement-power curve by repeated multiplication */
f32 math_complement_power(f32 amount, s32 steps) {
    f32 remaining = 1.0f - amount;
    f32 power = remaining;
    for (; steps > 1; --steps)
        power = power * remaining;
    return 1.0f - power;
}

/* Blends a value toward a target: helper(second,first) halved, scaled by (1 - helper(third*pi)); the first argument and that product go to a two-float helper whose float result is returned. */
float math_blend_scalar_toward_target(float from, float to, float phase)
{
    float diff;
    float wave;

    diff = fast_subtract_rotations(to, from);
    wave = FastCos(phase * 3.1415927f);
    diff = diff * 0.5f;
    return FastAddRotations(from, diff * (1.0f - wave));
}

/* Blends between two vectors: at a phase of zero the first vector is copied, at one the
   second, and in between a sine-shaped weight scales the difference between them. */
void math_blend_vector_sine_ease(VecQuad *result, VecQuad *from, VecQuad *to, float phase)
{
    char delta[16];
    float weight;

    if (phase == 0.0f) {
        *(volatile VecQuad *)result = *(VecQuad *)from;
    } else if (phase == 1.0f) {
        *(volatile VecQuad *)result = *(VecQuad *)to;
    } else {
        weight = (1.0f - FastCos(phase * 3.1415927f)) * 0.5f;
        FastVecSub(delta, to, from);
        FastVecScale(delta, delta, weight);
        FastVecAdd(result, from, delta);
    }
}

/* converts a normalised phase to radians, derives a blend factor of half the complement of a phase helper's result, and applies it to a two-argument helper over three consecutive float components written back over the first vector. */
void math_blend_vec3_sine_ease(float *result, float *from, float *to, float phase)
{
    float weight;

    weight = (1.0f - FastCos(phase * 3.1415927f)) * 0.5f;
    result[0] = FastAddRotations(from[0], fast_subtract_rotations(to[0], from[0]) * weight);
    result[1] = FastAddRotations(from[1], fast_subtract_rotations(to[1], from[1]) * weight);
    result[2] = FastAddRotations(from[2], fast_subtract_rotations(to[2], from[2]) * weight);
}


/* True only when the pending object exists and its inner flag is set. */
s32 level_has_pending_inner_flag(char *object) {
    if (*(s32 **)(object + 0x98) != 0 && *(s32 *)(*(char **)(object + 0x98) + 8) != 0)
        return 1;
    return 0;
}


/* Calls the engine routine that resets the shared effect state. */
void part_reset_state(void)
{
    moby_update_ground_check();
}

/* Blends between two integer values by a fraction. */
int math_lerp_int_fraction(int from, int to, float fraction)
{
    return FastTweenColor(from, to, fraction);
}


/* Moves a whole number part of the way toward another one. */
int math_lerp_int(int from, int to, float fraction) {
    return from + FloatToInt((float)(to - from) * fraction);
}


/* Blends three components of a vector into a second one: for every component that is
   negative the two vectors are mixed through a helper, scaled by the angle between them
   and added back into the second vector. */
void coll_push_vector_from_negative_axes(VecQuad *basis, VecQuad *vec)
{
    Vec4f saved;
    Vec4f push;
    Vec4f *vecPtr = vec;
    Vec4f *savedPtr = &saved;
    Vec4f *pushPtr = &push;
    float *savedComp = (float *)&saved;
    float *vecComp = (float *)vec;
    float *pushComp = (float *)&push;
    int axis;

    *(VecQuad *)&saved = *(VecQuad *)basis;
    for (axis = 0; axis < 3; axis++) {
        if (*vecComp < 0.0f) {
            FastVecSub(pushPtr, vecPtr, savedPtr);
            FastVecScale(pushPtr, pushPtr, math_fabs((*savedComp - 0.1f) / *pushComp));
            FastVecAdd(vecPtr, savedPtr, pushPtr);
        }
        vecComp++;
        pushComp++;
        savedComp++;
    }
}


/* Tells if an object is missing or has the class 502 identity; objects that fail the engine check count as true. */
int moby_is_missing_or_class_502(Moby *moby) {
    if (moby == 0)
        return 0;
    if (moby_is_in_special_class_range((char *)moby) != 0)
        return *(const signed short *)&moby->oclass == 0x1F6 /* moby class 502 */;
    return 1;
}

/* One fixed ordinary scalar query. Signed halfword width, offset and
   equality constant are measured; no original class or field-name claim. */
/* Tells if an object is an Ammo pickup. */
int moby_is_ammo(Moby *moby) {
    return *(const signed short *)&moby->oclass == MOBY_CLASS_AMMO;
}


/* coll_point_inside_record_volume only matches when this unit is built -G8 (its object table load comes
   out of $gp there), so its body lives in level_clear_counter_list.c. */


/* builds two 64-byte blocks from a 3-float vector and from a vector inside the caller object, combines them, then scales one block again from the same source vector */
void mat_apply_offset_to_object(Moby *object, f32 x, f32 y, f32 z) {
    Vec4f offset;
    M4 offsetMatrix;
    M4 objectMatrix;
    offset.x = x;
    offset.y = y;
    offset.z = z;
    euler_to_matrix(&offsetMatrix, &offset);
    euler_to_matrix(&objectMatrix, (Vec4f *)(object->rot));
    multiply_matrix(&objectMatrix, &objectMatrix, &offsetMatrix);
    mat_get_euler_angles(&objectMatrix, (Vec4f *)(object->rot));
}

/* A06-inline-init-40 freshly exact-verified under family reservation */
/* Sets up an object's pending slot once, storing a target and clearing its counters. */
void moby_trail_start(void *target, MobyTrail *object){
    if (object->active == 0) {
        object->source = target;
        object->active = 1;
        object->count = 0;
        object->copy_count = 0;
        object->head = 0;
    }
}

/* Appends a record to a fixed four-entry table: aborts when the table is full or an index argument is out of range, copies selected fields from one linked record into a helper-allocated record, then stores the three inputs and that record into four parallel tables and bumps the count. */
void moby_trail_add_copy(List *list, int color, int slot, float weight)
{
    Moby *newItem;
    short itemKind;

    if (list->count == 4)
        return;
    if (slot >= 9)
        return;

    newItem = CreateMoby(list->src->oclass);
    if (newItem == 0)
        return;

    itemKind = newItem->oclass;
    newItem->parts_left = list->src->parts_left;
    newItem->draw_dist = (unsigned short)list->src->draw_dist;
    newItem->light = (long long)list->src->light;
    newItem->scale = list->src->scale;
    newItem->glow_color = list->src->glow_color;
    newItem->in_view = 1;
    newItem->flags = 2058;
    newItem->update_dist = 0;
    newItem->collision = 0;
    if (itemKind == 0)
        newItem->lod_dist = 0;
    newItem->alpha = color;

    list->b[list->count] = slot;
    list->a[list->count] = color;
    list->d[list->count] = weight;
    list->c[list->count] = newItem;
    list->count = list->count + 1;
}

/* When active field 0x14C is nonzero, iterate the slots beginning at 0x120 using count 0x148, call the bound helper for each non-null slot, clear each processed slot, and reset the active field. Original game role is unknown. */
void moby_trail_end(SmallSlotReset128Owner *owner)
{
    int i;
    if (owner->active_14c != 0) {
        for (i = 0; i < owner->count_148; ++i) {
            if (owner->slots_120[i] != 0) {
                DeleteMoby(owner->slots_120[i]);
                owner->slots_120[i] = 0;
            }
        }
        owner->active_14c = 0;
    }
}


/* Write a payload pointer in the first selector/key record before the list terminator */
void level_set_record_payload_by_key(GornRecordWrite64 *entry, u32 wantedSelector,
                            int wantedKey, void *newPayload)
{
    if (entry->marker != 0) {
        u8 markerByte;
        do {
            if (entry->selector == wantedSelector && entry->key == wantedKey) {
                entry->payload = newPayload;
                return;
            }
            markerByte = entry->marker;
            ++entry;
        } while (markerByte != 1);
    }
}

/* Builds a vector from three numbers and adds another vector to it. */
void vec_add_offset(void *result, void *other, float x, float y, float z) {
    float vec[4];
    vec_build_spherical_offset(vec, x, y, z);
    FastVecAdd(result, vec, other);
}

/* Turns a position into a grid cell coordinate pair. */
void gfx_world_point_to_pixels(void *worldPos, int *outX, int *outY) {
    u8 screenPos[8];

    gfx_project_world_point_to_screen(screenPos, worldPos);
    *outX = FloatToInt(((*(f32 *)screenPos) - (f32)g_screen_offset_x) * 0.0625f);
    *outY = FloatToInt(((*(f32 *)(screenPos + 4)) - (f32)g_screen_offset_y) * 0.0625f);
}

/* hero_is_current_selected_id (three-way state test) is a near miss:
   nonmatching/levels/func_L00_00324120.c */
/* Tells if the given id is the current selected one in the player state. */
s32 hero_is_current_selected_id(s32 id) {
    Hero *state = &g_hero;
    if (state->state.control_mode == HERO_MODE_LEDGE || state->state.current == HERO_STATE_LEDGE_JUMP) {
        if ((s32)state->ledge_moby != id)
            goto Lzero;
        return 1;
    }
    if (state->air_frames == 0) {
        if ((s32)state->ground_moby == id) {
            return 1;
        }
    }
Lzero:
    return 0;
}


extern u8 *moby_get_or_find_target(void *, void *, f32, f32, f32, f32, f32, int);

/* Returns the current target, or searches for a new one with the given cone and range, starting
   from the hero's position raised 0.75 units along the third axis of the hero's moby (probably
   up). */
u8 *part_start_effect_in_front_of_hero(void *direction, int allow_special, f32 cone_angle, f32 vertical_angle, f32 range, f32 vertical_min, f32 angle_min) {
    Hero *hero = &g_hero;
    float origin[4];
    FastVecScale(origin, hero->moby->rot_rows[2], 0.75f);
    FastVecAdd(origin, hero->motion.pos, origin);
    return moby_get_or_find_target(origin, direction, cone_angle, vertical_angle, range, vertical_min, angle_min, allow_special);
}


/* Turns a local offset into a world position for an object. */
void vec_local_offset_to_world(Moby *object, char *out, float x, float y, float z) {
    *(float *)(out + 0) = x;
    *(float *)(out + 4) = y;
    *(float *)(out + 8) = z;
    matrix_mul_vec3(out, out, object->rot_rows);
    FastVecScale(out, out, object->scale);
    FastVecAdd(out, out, object->position);
}

/* Passes an object's position area on to an engine routine. */
void moby_forward_position_call(Moby *object, void *output, int mode)
{
    gravity_get_up_direction(object->position, (char *)output, mode);
}

/* vec_clear_or_compute (flag-routed handler, reads the caller's a1) is a near miss:
   nonmatching/levels/func_L00_003252C8.c */
/* Calls the flag-routed handler on an object's inner data. */
void moby_call_handler_on_inner_data(u8 *object)
{
    func_L00_003252C8_1(object + 0x10);
}

/* Mixes two things on an object's inner data by a given amount. */
void moby_mix_on_inner_data(Moby *object, float *first, float *second, float amount)
{
    gravity_offset_position(object->position, first, second, amount);
}


/* Flips a vector around and passes it on with another one. */
void vec_negate_and_forward(void *dest, void *vec, void *other) {
    int negated[4];
    FastVecScale(negated, vec, -1.0f);
    mat_align_to_dir(dest, negated, other);
}


/* stores a wrapped angle back into the caller field and forwards its [0,1] rescaled value (x*0.5+0.5) with two pointer arguments to a second callee */
int math_update_angle_and_blend(f32 *angle, s32 argA, s32 argB, f32 delta) {
    f32 sineValue = FastSin(angle[0]);
    f32 ratio = sineValue * 0.5f + 0.5f;
    angle[0] = FastAddRotations(angle[0], delta);
    FastTweenColor(argA, argB, ratio);
}

/* Updates an angle and stores the result in an object. */
void math_store_angle_update_result(Moby *object, f32 *angle, s32 argA, s32 argB, f32 delta) {
    object->glow_color = math_update_angle_and_blend(angle, argA, argB, delta);
}


/* Calls the engine routine that resets effects. */
void part_reset_effects(void)
{
    resident_msg_box_init_localized();
}

/* SpawnTintedEffects is in spawn_tinted_effects.c: its qcopy needs common.h. */

/* Adds to a counter if enough room is left, and tells if it worked. */
int level_try_spend_counter(int amount) {
    unsigned char *counters;

    if (save_count_filled_slots() < amount)
        return 0;
    counters = g_game_flag_table;
    counters[0x90] = counters[0x90] + amount;
    return 1;
}

/* One fixed ordinary scalar source hypothesis. Byte offset and mask are
   measured; no original object/class/field name or allocation claim. The
   observed callers pass scalar one and ignore the result. */
void moby_set_flag_bit(Moby *object, int enable) {
    if (enable)
        object->pending_flags |= 4;
    else
        object->pending_flags &= 0xFB;
}


/* Clears every entry in a big table of slots so each one is empty. */
void level_clear_slot_table(void) {
    u8 *slot = &g_level_slot_table;
    u8 *limit = slot + 0x14860;

    g_double_buffer_index = 0;
    do {
        *(s32 *)(slot + 4) = -1;
        *(s32 *)slot = 0;
        slot += 0xA430;
    } while ((s32)slot < (s32)limit);
}
