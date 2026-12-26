#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern void hero_resolve_stick_direction(int arg0, float arg1);

extern float hero_get_direction_angle_delta(char *arg0, int arg1);

extern float fast_subtract_rotations(float arg0, float arg1);

extern float FastDiffRots(float arg0, float arg1);






extern float math_spring_float_to_goal(f32 *a, f32 *b, f32 c, f32 d, f32 e, f32 f);

extern f32 func_00282C48_1(f32 v);

extern f32 ApproachValue(f32 *p, f32 v, f32 w);

#ifndef RAC2_T_RES_F458C670E
#define RAC2_T_RES_F458C670E
#endif


extern void func_0029F338_5(int);


extern float FastVecLength(char *arg0);

extern float vec_distance_xy(char *arg0, char *arg1);

extern float fast_arc_tan(float arg0, float arg1);

extern float FastCos(float arg0);

extern float FastSin(float arg0);

typedef struct S {
    char pad[52];
    unsigned short flags;
} S;



/* Walks the resident player block: when the player is moving, has a short range and a
 * small health, the state word selects a new sub-state. The sub-state then drives a turn
 * towards a target point, which writes a velocity and a speed into the block.
 * The base is taken from the symbol again after the nested tests, and the sub-state store
 * goes through a second name for the block: the retail bytes keep the block's address in
 * $s1 and rebuild it (addiu $s0,$s1,-0x61E0) on every path that reaches the merge point,
 * and they build it a second time for the store, so both spellings are kept here. */
void hero_update_landing_slide(void)
{
    Hero *hero = &g_hero;
    f32 overshoot;
    f32 dist, range, ang;

    if (hero->wall_hit != 0) {
        if (0.0f < hero->ground_distance) {
            if (hero->motion.full_speed < 0.050000004f) {
                dist = FastVecLength(hero->motion.velocity);
                if (dist < 0.050000004f) {
                    if (hero->stick_magnitude < 0.2f) {
                        int state = hero->state.control_mode;

                        if (state == 0 || state == 2 || state == 4 || state == 10
                            || state == 1) {
                            Hero *heroAlias = &g_hero;

                            heroAlias->wall_push_timer = 5;
                        }
                    }
                }
            }
        }
    }
    hero = &g_hero;
    if (hero->wall_push_timer != 0) {
        dist = vec_distance_xy(hero->motion.pos, hero->wall_contact_point);
        range = hero->capsule_radius * 0.9f;
        if (dist < range) {
            f32 dx = hero->motion.pos[0] - hero->wall_contact_point[0];
            f32 dy = hero->motion.pos[1] - hero->wall_contact_point[1];

            ang = fast_arc_tan(dx, dy);
            if (dist < hero->capsule_radius * 0.05f)
                ang = hero->motion.rot[2];
            overshoot = dist - range;
            math_spring_float_to_goal(&overshoot, (f32 *)((char *)(u8 *)hero + 0x274), 0.0f, 0.03f, 0.3f, 0.046666667f);
            hero->motion.platform_delta[0] = FastCos(ang) * *(f32 *)((char *)(u8 *)hero + 0x274);
            hero->motion.platform_delta[1] = FastSin(ang) * *(f32 *)((char *)(u8 *)hero + 0x274);
            hero->motion.platform_delta[2] = 0.0f;
        }
    } else {
        *(int *)((char *)(u8 *)hero + 0x274) = 0;
    }
}

/* func_L00_002C3A40 is built in its dedicated block-order-profile unit. */

/* reads a 16-bit state word out of a fixed global block and, when it is non-zero, maps a second byte of that block onto a return code 0/1/2/3; otherwise it runs a reset call, builds a float either from a query on a sub-object of the block or from two floats stored in the block, and classifies it against a stored angle */
int hero_classify_input_direction(void)
{
    Hero *hero = &g_hero;
    float value;
    int result;
    int state;

    result = 2;
    if (hero->locked_on != 0) {
        state = hero->strafe_anim_state;
        if (state == 0)
            result = 0;
        else if (state == 3)
            result = 3;
        else if (state == 2)
            result = 2;
        else
            result = 1;
    } else {
        hero_resolve_stick_direction(0, 1.0f);
        if (hero->gravity_mode != HERO_GRAVITY_WORLD_DOWN)
            value = hero_get_direction_angle_delta(hero->motion.move_dir, 0);
        else
            value = fast_subtract_rotations(hero->motion.move_yaw, hero->motion.rot[2]);
        if (FastDiffRots(value, 3.1415929794311523437500e+00f) < 7.8539824485778808593750e-01f)
            result = 3;
        else if (FastDiffRots(value, -1.5707964897155761718750e+00f) < 7.8539824485778808593750e-01f)
            result = 1;
        else if (FastDiffRots(value, 1.5707964897155761718750e+00f) < 7.8539824485778808593750e-01f)
            result = 0;
    }
    return result;
}

/* func_L00_002C3BB0 is built in its dedicated copy-profile unit. */

/* func_L00_002C3E18 is built in its dedicated G8/copy-profile unit. */

/* func_L00_002C40C0 is built in its dedicated G8 unit, L00_002C2DE8-select-g8.c. */



extern s32 hero_l00_set_move_state(int a0, int a1);

/* Picks the variant of the shared loader the current game state selects. */
void hero_start_loader_state(int useAlternate)
{
    int variant = (useAlternate != 0) ? 2 : 1;

    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET:
        hero_l00_set_move_state(HERO_STATE_IDLE, variant);
        break;
    case HERO_AS_CLANK:
        hero_l00_set_move_state(HERO_STATE_CLANK_IDLE, variant);
        break;
    }
}

extern void cancel_hero_item_animation(void);

/* Gates the level transition on the shared block: the state word must be 0, 2 or 3, the byte at
 * +0x22B8 non-zero, the counter at +0x1D8 below 6 and the timer at +0x24B8 below 0.7. */
int hero_try_start_transition(void)
{
    Hero *hero = &g_hero;
    int state = hero->state.current;

    if (state != 2 && state != 3 && state != 0)
        return 0;
    if (hero->item_anim_active == 0)
        return 0;
    if (hero->item_anim_frames >= 6)
        return 0;
    if (hero->stick_magnitude < 0.7f) {
        if (hero->item_hands != 0)
            return 0;
        cancel_hero_item_animation();
        hero->item_anim_fade = 2;
        hero_l00_set_move_state(HERO_STATE_GLOVE_THROW, 1);
        return 1;
    }
    return 0;
}

/* func_L00_002C8CB0 is built in its dedicated unit. */

/* func_L00_002C8E10 is built in its dedicated G8 unit. */

/* Drives one effect state: branches on several resource fields, decays and integrates two float components through three float helpers, and writes back the summed value. */
void hero_update_height_offset(void)
{
    f32 oldHeight, oldVelocity, r, sum;

    if (g_hero.state_timer >= 11
        || g_hero.surface_bob < 0.0f
        || g_hero.state.prev_control_mode == HERO_MODE_SWIM
        || g_hero.state.prev2_control_mode == HERO_MODE_SWIM) {
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
            math_spring_float_to_goal(&g_hero.surface_bob,
                    &g_hero.water_spring_vel,
                    0.0f, 0.03f, 0.3f, 0.025000002f);
            g_hero.surface_bob_vel = 0.0f;
        } else {
            oldHeight = g_hero.surface_bob;
            oldVelocity = g_hero.surface_bob_vel;
            g_hero.surface_bob_vel =
                oldVelocity - (oldHeight * 0.005f + oldVelocity * 0.045f);
            r = func_00282C48_1(oldHeight);
            if (r < 0.001f) {
                if (g_hero.surface_bob_vel < 0.0001f)
                    g_hero.surface_bob_vel = 0.0f;
            }
        }
    }
    sum = g_hero.surface_bob
        + g_hero.surface_bob_vel;
    g_hero.surface_bob = sum;
    if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
        if (sum > 0.0f) {
            if (g_hero.surface_bob_vel > 0.0f)
                g_hero.surface_bob_vel = 0.0f;
            ApproachValue(&g_hero.surface_bob,
                    0.0f, 0.011666667f);
        }
    }
    if (g_hero.state.current != HERO_STATE_FREEZE_IN_WATER) {
        f32 x = g_hero.water_surface_z;
        if (g_hero.state.control_mode == 22)
            x = g_hero.unk_9B0;
        math_spring_float_to_goal(&g_hero.surface_z,
                &g_hero.surface_z_vel,
                x, 0.027f, 0.3f, 0.0f);
    }
    g_hero.motion.pos[2] =
        (g_hero.surface_z + (-0.12f))
        + g_hero.surface_bob;
}

extern int PadPressedWithin(int, int, int *);

extern int hero_get_step_offset_from_direction(void);

extern int pad_presses_within_frames(int, int, int, int);

extern int g_pad_pressed_flags[];

/* Looks the object up in the shared table and stops when the lookup fails; otherwise the state
 * machine's offset advances the object and a second lookup asks for a transition when it
 * succeeds.  A set state word, a timer past 0.9 and a state other than the idle one ask for the
 * same transition, and a zero second argument asks for it with another code. */
int hero_try_start_move_from_buffer(int slot, int allowFallback)
{
    int lookupIndex;
    int offset;
    Hero *hero;

    if (PadPressedWithin(0x40, slot, &lookupIndex) == 0)
        return 0;
    offset = hero_get_step_offset_from_direction();
    if ((g_pad_pressed_flags[0] & 8) && offset > 0) {
        if (pad_presses_within_frames(0x40, 0x1F000, slot + offset, offset) != 0) {
            hero_l00_set_move_state(HERO_STATE_HIGH_JUMP, 1);
            return 1;
        }
    }
    hero = &g_hero;
    if (hero->locked_on != 0) {
        if (0.9f < hero->stick_magnitude) {
            if (hero_classify_input_direction() != 2) {
                hero_l00_set_move_state(HERO_STATE_HIGH_JUMP, 1);
                return 1;
            }
        }
    }
    if (allowFallback != 0)
        return 0;
    hero_l00_set_move_state(HERO_STATE_JUMP, 1);
    return 1;
}

/* func_L00_002CA0B0 is built in its dedicated unit. */

/* On a byte-addressable root base: if the word at +6228 is set, calls a helper with it and clears it, then clears bits 0 and 6 of the 16-bit field at +52 of each object pointed to by the base words at +4880 and +4884. */
void hero_clear_target_flags(void)
{
    Hero *hero = &g_hero;
    int heldHandle;
    S *firstTarget;
    S *secondTarget;

    heldHandle = (int)hero->fidget_moby;
    if (heldHandle != 0) {
        func_0029F338_5(heldHandle);
        *(int *)&hero->fidget_moby = 0;
    }
    firstTarget = hero->items[3].moby;
    if (firstTarget != 0)
        firstTarget->flags &= ~0x41;
    secondTarget = hero->items[3].moby2;
    if (secondTarget != 0)
        secondTarget->flags &= ~0x41;
}

/* func_L00_002CA4E0 is built in its dedicated no-rerun-loop-opt unit. */

/* func_L00_002CA898 is built in its dedicated block-order-profile unit. */

/* func_L00_002CAB08 is built in its dedicated unit. */
