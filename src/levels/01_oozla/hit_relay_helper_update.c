#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/swamp_beast.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RelayHelperVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 joint_index;
} RelayHelperVars;

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaPartSpawnVars {
    /* 0x00 */ u8 pad_00[0x198];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ u8 pad_19C[0x4];
    /* 0x1A0 */ f32 height;
    /* 0x1A4 */ u8 pad_1A4[0x44];
    /* 0x1E8 */ s32 unk_1E8;
} OozlaPartSpawnVars;

typedef unsigned int TI128 __attribute__((mode(TI)));

extern void DeleteMoby(void *);


extern void *moby_get_hit(void *, int, int);

extern void QueueMobyImpact(void *, void *);

typedef struct {
    TI128 f00;
    u32 f10;
    u32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    u32 f20;
} Params;



extern int fast_dec_word_timer();

/* func_L01_003835D8 is defined in L01_003835D8-match.c. */

/* func_L01_003839F0 is defined in L01_003839F0.c. */

/* func_L01_003A5BB8 is defined in L01_003835D8-g8.c. */

/* func_L01_003A6028 is defined in L01_003A6028-g8.c. */

/* func_L01_003A6280 is defined in L01_003A6280-helper-g8.c. */

/* Small helper object that follows its parent. If something hits it, it passes the hit on to the parent. It removes itself when the parent is gone. */
void hit_relay_helper_update(Moby *object) {
    RelayHelperVars *vars = object->pvars;
    Moby *parent = (u8 *)vars->unk_50;
    Params hit;
    void *result;

    if (parent == 0 || parent->oclass != vars->unk_54 ||
        parent->state == MOBY_FREE || parent->state == MOBY_DELETED) {
        DeleteMoby(object);
        return;
    }
    {
        if (vars->joint_index != -1) {
            moby_transform_joint_to_world(vars->unk_50, vars->joint_index, object->position);
        }
        result = moby_get_hit(object, -1, 0);
        if (result != 0) {
            qcopy(&hit.f00, (u8 *)result + 0x10);
            hit.f10 = *(u32 *)((u8 *)result + 0x20);
            hit.f14 = *(u32 *)((u8 *)result + 0x24);
            hit.f18 = ((u8 *)result)[0x28];
            hit.f19 = ((u8 *)result)[0x29];
            hit.f1A = *(u16 *)((u8 *)result + 0x2A);
            hit.f1C = *(f32 *)((u8 *)result + 0x2C) * vars->unk_58;
            hit.f20 = *(u32 *)((u8 *)result + 0x30);
            QueueMobyImpact(vars->unk_50, &hit);
        }
        object->hit_slot = 0xFF;
    }
}

/* Reads how far the player is tilting and gives two numbers, each kept between -1 and 1. */
void hero_get_clamped_stick_tilt(float *out_x, float *out_y) {
    *out_x = -g_hero.stick_x;
    *out_y = -g_hero.stick_y;
    if (*out_x > 1.0f)
        *out_x = 1.0f;
    else if (*out_x < -1.0f)
        *out_x = -1.0f;
    if (*out_y > 1.0f)
        *out_y = 1.0f;
    else if (*out_y < -1.0f)
        *out_y = -1.0f;
}



/* func_L01_003B1F08 lives in L01_003B1F08.c. */

/* func_L01_003B4200 lives in L01_003B4200.c: its grouped copies and
   global-address scheduling need a per-file profile. */

/* func_L01_003B4480 lives in L01_003B4480.c: its 128-bit copy needs the grouped
   copy profile, which is a per-file flag. */

extern void *memset(void *, int, int);

extern int coll_process_hit(float, char *, int, char *, int);

extern void *g_contact_moby_list[];

/* Finds up to 16 nearby creatures of one kind, marks them and remembers them in a list. */
void swamp_beast_collect_nearby(void *object, void **list, int *found) {
    int i;
    int hit_count;
    Moby *other;

    memset(list, 0, 4);
    *found = 0;
    hit_count = coll_process_hit(3.5f, (char *)object + 0x10, 1, (char *)object, 0);
    if (hit_count <= 0)
        return;
    for (i = 0; i < hit_count; i++) {
        other = g_contact_moby_list[i];
        if (other == 0)
            continue;
        if (other->oclass != 0xA26 /* moby class 2598 */)
            continue;
        other->ray_collision = 1;
        *(u8 *)((u8 *)g_contact_moby_list[i] + 0xBC) = 1;
        list[*found] = g_contact_moby_list[i];
        *found = *found + 1;
        if (*found >= 16)
            break;
    }
}

/* Removes the mark from every creature in the list made by the function above. */
void swamp_beast_clear_collected_marks(char **list, int *count) {
    int i;

    if (*count <= 0)
        return;
    i = 0;
    do {
        *(int *)(list[i] + 0x9C) = 0;
        i++;
    } while (i < *count);
}


/* func_L01_003B49D8 and func_L01_003B4AD0 live in L01_003B49D8.c: their clamp needs
   -ffast-math (the retail's min.s), which is a per-file flag. */

/* Gives back this creature's place in its group, if it had taken one. */
void swamp_beast_release_group_slot(Moby *object) {
    SwampBeastVars *vars = object->pvars;

    if (object->group != 0xFF) {
        if (vars->unk_340 != 0) {
            fast_dec_word_timer(vars->unk_33C);
        }
    }
    vars->unk_340 = 0;
}

/* Takes a place in the creature's group if it has none yet, and counts it. Always returns 1. */
int swamp_beast_claim_group_slot(Moby *object) {
    SwampBeastVars *vars = object->pvars;
    int result = 1;

    if (object->group != 0xFF) {
        if (vars->unk_340 == 0) {
            int *group_count = vars->unk_33C;
            *group_count = *group_count + 1;
        }
    }
    vars->unk_340 = result;
    return result;
}

/* func_L01_003B4C58 is defined in L01_003B4C58-g8.c. */

extern float coll_probe_ground_height_below(void *, int, float);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void *part_l01_spawn_glow(void *, int, int, float, float, int);
extern void value_set_and_smooth(u8 *, u8 *, s32, s32, f32);

/* Throws a number of small particles around the object at the given height. A height of -1 means use the height of what it stands on. */
void part_spawn_surface_particles(Moby *object, int count, float height)
{
    float position[4];
    float angle, radius, first, second;
    OozlaPartSpawnVars *state;
    int life, left;

    if (height == -1.0f) {
        state = object->pvars;
        if (state->unk_1E8 != -1 || state->unk_198 != 0)
            return;
        height = state->height + 0.015f;
    }
    if (height == 0.0f)
        height = coll_probe_ground_height_below(object->position, 0, 0.5f) + 0.025f;
    for (left = 0; left < count; left++) {
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, 0.8f);
        first = math_random_float_range(0.0f, 1.5f);
        second = math_random_float_range(1.5f, 5.7f);
        life = math_random_int_range(100, 180);
        position[0] = FastCos(angle) * radius;
        position[1] = FastSin(angle) * radius;
        position[2] = 0.0f;
        FastVecAdd(position, position, object->position);
        position[2] = height;
        part_l01_spawn_glow(position, 0x38002028, 0x2020, first, second, life);
    }
}

/* Clears the measured 0x350 word when it is set, then draws the new duration
   if the old one is still short. */
/* Runs the creature's timers each frame and picks a new random wait when the old one is short. */
void swamp_beast_update_timers(Moby *object) {
    SwampBeastVars *vars = object->pvars;
    u16 flags;

    if (vars->unk_350 != 0) {
        vars->unk_350 = 0;
        if (vars->timer < 200) {
            vars->timer = math_random_int_range(300, 360);
        }
    }
    if (vars->unk_244 != 1)
        fast_dec_word_timer(&vars->timer);
    flags = object->state_time;
    if (flags < 65534)
        object->state_time = flags + 1;
    fast_dec_word_timer(&vars->handle);
    fast_dec_word_timer((u8 *)vars + 0x334);
    value_set_and_smooth(object, (u8 *)vars + 0x250, 6, 1, 4.0f);
}

/* func_L01_003B53C8 is defined in L01_003835D8-g8.c. */

/* func_L01_003B57A8 uses the SDA pointer to the position table. */
extern u8 *g_swamp_patrol_positions __attribute__((sda));
extern float vec_distance_xy(void *, void *);

/* Of the (up to four) positions whose indices are listed at the state's +0x310, copies the one
   func_00282E80 rates highest against D_00189EA0 to OUT (its rating at +0xC), then stores
   func_002A89A8's value for it at +0x8. A position is the 16-byte record at +0x30 of the
   index's 0x80-byte entry in the D_L01_001B264C table. */
void swamp_beast_find_best_patrol_position(Moby *object, u8 *result) {
    s32 *index_list = (s32 *)(object->pvars + 0x310);
    u8 pos[16] __attribute__((aligned(16)));
    s32 count = 4;
    f32 rating;

    *(f32 *)(result + 0xC) = 0.0f;
    while (--count >= 0) {
        if (*index_list != -1) {
            qcopy(pos, g_swamp_patrol_positions + *index_list * 0x80 + 0x30);
            rating = vec_distance_xy(pos, g_hero.motion.pos);
            if (*(f32 *)(result + 0xC) < rating) {
                qcopy(result, pos);
                *(f32 *)(result + 0xC) = rating;
            }
        }
        index_list++;
    }
    *(f32 *)(result + 0x8) = coll_probe_ground_height_below(result, 0, 10.0f);
}

/* func_L01_003B5878 is defined in L01_003B5878-g8.c. */

/* func_L01_003B9F30 is defined in L01_003B9F30-g16.c. */

/* func_L01_003BAFB0 lives in the -g8 sibling file (it reads a float through $gp). */

/* func_L01_003BAFB8 is defined in L01_003BAFB8-g8.c. */
