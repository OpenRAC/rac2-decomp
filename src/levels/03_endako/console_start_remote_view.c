#include "common.h"
#include "pvars/ant_ring.h"
#include "pvars/attached_effect.h"
#include "pvars/projectile3.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/particles.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ConsoleVars {
    /* 0x00 */ u8 pad_00[0x100];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 pad_104[0x2];
    /* 0x106 */ u16 unk_106;
} ConsoleVars;

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoObjectStoreVars {
    /* 0x00 */ u8 pad_00[0xA0];
    /* 0xA0 */ s32 mode;
} EndakoObjectStoreVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BreakOnVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
} BreakOnVars;

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoObjectRestoreVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ s32 unk_2C;
} EndakoObjectRestoreVars;

extern void part_emit_debris_burst(char *a0);
extern char g_sound_l03_slot_table[];
extern u8  *g_moby_record_base;
extern u8   g_clank_scene_done_flag;
extern void func_2B8300(s32 a0, s32 a1, char *a2);
extern void func_43B870(s32 a0);
extern u8   g_remote_view_done_flag;
extern u8   g_barlow_hint_inside_flag;
extern u8   g_unused_byte_c;
extern u8   g_unused_byte_a;
extern u8   g_unused_byte_d;
extern u8   g_unused_byte_b;
extern u8   g_unused_byte_e;

/* Starts the console's remote view: clears its counters and moves it to state 2. */
void console_start_remote_view(Moby *moby)
{
    ConsoleVars *vars = moby->pvars;

    vars->unk_106 = 0;
    vars->unk_100 = 0;
    moby->flags |= 0x400;
    moby_set_state(moby, 2, -1);
    moby->ray_collision = 0;
}

/* Marks the console as finished with its remote view. */
void console_end_remote_view(Moby *moby)
{
    ConsoleVars *vars = moby->pvars;

    vars->unk_106 = 1;
    moby->ray_collision = 1;
}

/* Builds the object's mode record: the private block gets the mode at +0xA0,
   the mode record is made from the caller's +0x10 and the object is released.
   The mode is kept in $v0 across the call, so the store lands in the call's
   delay slot. */
/* Stores a mode in the object, builds its mode record and then releases the object. */
void object_store_mode_release(Moby *moby, s32 mode)
{
    char buf[0x10];
    EndakoObjectStoreVars *vars = moby->pvars;

    vars->mode = mode;
    moby_transform_joint_to_world(mode, 2, buf);
    FastVecSub((char *)vars + 0x90, moby->position, buf);
    moby_set_state(moby, 2, -1);
}

/* Picks the actor's next motion slot: case 0 draws a random turn rate, case 1
   re-checks the 0x70-stride table entry before refreshing the aim. */
/* Turns a spinning object toward a random heading and keeps its sound playing while it is active. */
void ant_ring_update(char *moby)
{
    Moby *self = moby;
    AntRingVars *vars = self->pvars;

    switch (self->state) {
    case 0:
        moby_set_state(self, 1, -1);
        vars->turn_speed = math_random_signed_float_range(60.0f, 90.0f) * 0.000290888245f;
        vars->sound = -1;
        break;
    case 1: {
        s32 active = vars->active;

        if (active != 0) {
            char *sound_slot = g_sound_l03_slot_table + vars->sound * 0x70;

            if (*(char **)(sound_slot + 0x88) != self || *(u8 *)(sound_slot + 0x74) == 0)
                vars->sound = PlayMobySound(0, 4, self);
        }
        self->rot[2] = FastAddRotations(self->rot[2],
            vars->turn_speed);
        break;
    }
    }
}

/* Tells whether the object is in state 2, 3 or 4. */
s32 actor_is_in_states_two_to_four(Moby *moby)
{
    return (u8)(moby->state - 2) < 3;
}

/* Sets up an object on its first frame and then keeps updating its attached effect. */
void attached_effect_update(Moby *moby)
{
    AttachedEffectVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        vars->unk_05C |= 1;
        moby_init_controller_params(moby, &vars->sway, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_update_sway(moby, &vars->sway, 0);
        break;
    }
}

/* Waits until the object is hit or triggered, then runs its break routine and releases it. */
void break_on_hit_update(Moby *moby)
{
    BreakOnVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        vars->unk_5C |= 8;
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        char *hit = (char *)moby_get_hit(moby, 0x10000, 0);
        s32 hit_moby;

        if (flag_is_third_pending_set(moby) != 0
            || (hit != 0 && (hit_moby = *(s32 *)(hit + 0x20)) != 0
                && *(s16 *)(hit_moby + 0xAA) == 0xB1B /* moby class 2843 */)) {
            part_emit_debris_burst(moby);
            PlayMobySound(0, 0, moby);
            DeleteMoby(moby);
        } else {
            moby->hit_slot = 0xFF;
        }
        break;
    }
    }
}

/* Ends a scripted scene: restores the linked object so it shows and can be hit again. */
void object_restore_linked_after_scene(Moby *moby)
{
    EndakoObjectRestoreVars *vars = moby->pvars;

    part_start_record_effect_by_index(vars->unk_18, vars->unk_1C);
    MemcardSave(0, -1);
    *(u16 *)(vars->unk_2C + 0x34) |= 0x41;
    *(u16 *)(vars->unk_2C + 0x34) &= ~0x1000;
    *(s32 *)(vars->unk_2C + 0x98) = 0;
    *(u16 *)(vars->unk_2C + 0x96) = 0;
}

extern u8 *D_L03_001B2A1C_tbl[] __asm__("D_L03_001B2A1C") __attribute__((sda));

/* Cleans up when the remote view ends: gives control back to the player and resets the camera. */
void console_remote_view_cleanup(char *moby)
{
    Moby *self = moby;
    char *vars = self->pvars;
    Hero *hero;
    void *linked;

    hero_reset_carried_objects(0);
    hero = &g_hero;
    hero->pack_disabled = 0;
    moby_mark_table_entry_flagged(self->mission);
    g_remote_view_done_flag = 1;
    /* Resident bytes shared by all programs, written at their constant addresses
       (retail's lui $at,0x1A; sb form), as in two_toggle_a_update.c. */
    *(u8 *)0x001A7B32 = 1;
    *(u8 *)0x001A7AFB = 1;
    *(u8 *)0x001A7B33 = 1;
    *(u8 *)0x001A7AFC = 1;
    *(u8 *)0x001A7B34 = 1;
    *(u8 *)0x001A7AFA = 1;
    hero_reset_position_and_direction(self->position, self->rot, 0, 1);
    linked = *(void **)(vars + 0x2C);
    if (linked != 0) {
        DeleteMoby(linked);
    }
    DeleteMoby(D_L03_001B2A1C_tbl[0] + (*(s32 *)vars << 8));
    self->glow_color = 0x80468CDC;
    script_queue_keyed_request(*(s32 *)(vars + 0x24), -1);
    level_capture_checkpoint_state(&hero->motion, hero->motion.rot);
    MemcardSave(0, -1);
}

/* Spawns object class 0xB1B owned by `owner` and fills its 0x10E state record. */

/* Creates an object of moby class 0xB1B at position, fully opaque and owned by owner. Its
   private data gets the two vectors (callers pass a velocity for both), z, y and x at +0x64 to
   +0x6C, 0x10E at +0x70 and the bytes a, b, c and c again from +0x75. Returns the object, or 0
   if none could be made. */
u8 *object_spawn_and_init(char *owner, void *position, void *velocity, void *second_velocity,
                        u8 a, u8 b, u8 c, f32 x, f32 y, f32 z)
{
    Moby *object;
    Projectile3Vars *pvars;

    object = CreateMoby(0xB1B /* moby class 2843 */);
    if (object != 0) {
        qcopy(object->position, position);
        object->update_dist = object->draw_dist = 0xFF;
        object->scale = 0.015f;
        object->parent = owner;
        object->state = 0;
        pvars = object->pvars;
        qcopy(pvars, velocity);
        qcopy(pvars->trail_points, second_velocity);
        pvars->approach_rate = z;
        pvars->count_min = a;
        pvars->count_max = b;
        pvars->interval = c;
        pvars->start_interval = c;
        pvars->unk_68 = y;
        pvars->damage = x;
        pvars->life = 0x10E;
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
