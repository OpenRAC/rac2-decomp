#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "pvars/siberius_entity_actions.h"
#include "pvars/siberius_group_entity.h"
#include "pvars/siberius_shooter_entity.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/animation.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusMobyAttachVars {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x10];
    /* 0xF0 */ f32 unk_F0[4];
    /* 0x100 */ u8 pad_100[0x10];
    /* 0x110 */ s32 parent;
} SiberiusMobyAttachVars;

/* Clear the two resource slots and step the state counter while it has room. */
/* Ticks two countdown timers and advances the object's frame counter. */
void entity_tick_timers(Moby *moby)
{
    SiberiusGroupEntityVars *vars = moby->pvars;
    unsigned short counter;

    FastDecTimer(&vars->timer_240);
    FastDecTimer(&vars->timer_242);
    counter = moby->state_time;
    if (counter <= 0xFFFE)
        moby->state_time = counter + 1;
}

extern unsigned short *g_moby_group_lists_l07[];

/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it in this -G0 unit. */
extern Moby *g_moby_pool_start_l07[] __attribute__((sda));
extern int g_moby_group_count_l07[] __attribute__((sda));

/* Sets the +0x244 word of every entity of the object's group state to 1. */
/* Raises an alert flag on every object in this object's group. */
void entity_set_group_alert_a(Moby *moby)
{
    unsigned short *member_list;
    Moby *member;

    if (moby->group == 0xFF)
        return;
    member_list = g_moby_group_lists_l07[moby->group];
    while (moby->group != 0xFF && moby->group <= g_moby_group_count_l07[0] && member_list != 0 &&
           ((member_list != 0 && (short)member_list[-1] >= 0) || member_list == g_moby_group_lists_l07[moby->group])) {
        member = &g_moby_pool_start_l07[0][*member_list & 0x7FFF];
        if (member == 0)
            break;
        *(int *)(member->pvars + 0x244) = 1;
        member_list++;
    }
}

/* Counts the entities of the group whose class is 0xD1D and whose state byte is neither 0xFE nor
   0xFD into *count; returns the last entity of the group in state 8, or 0. */
/* Counts the live group members of moby class 3357 and returns the last one that is idle. */
unsigned char *entity_find_last_idle_member(int group, int *count)
{
    unsigned short *member_list;
    Moby *member;
    Moby *result;

    *count = 0;
    if (group == -1)
        return 0;
    result = 0;
    for (member_list = g_moby_group_lists_l07[group];
         (unsigned char)group != 0xFF && group <= g_moby_group_count_l07[0] && member_list != 0 &&
         ((short)member_list[-1] >= 0 || member_list == g_moby_group_lists_l07[group]);
         member_list++) {
        member = &g_moby_pool_start_l07[0][*member_list & 0x7FFF];
        if (member == 0)
            break;
        if (member->oclass == MOBY_CLASS_GROUP_ENTITY && member->state != MOBY_FREE && member->state != MOBY_DELETED)
            (*count)++;
        if (member->state == 8)
            result = member;
    }
    return (unsigned char *)result;
}

/* Run the shared pass on both halves of the object, then again on the
   secondary half with a stack buffer when the state byte reads nine. */
/* Moves the object along with the platform it stands on. */
void entity_follow_platform(Moby *moby)
{
    SiberiusGroupEntityVars *vars = moby->pvars;
    char scratch[16];

    moby_transform_point_and_rotation_by_parent(moby, vars->platform, moby->position, moby->rot, moby->position, moby->rot);
    if (moby->state == GROUP_ENTITY_SLOWS_DOWN)
        moby_transform_point_and_rotation_by_parent(moby, vars->platform, vars->platform_rotation, scratch, vars->platform_rotation, scratch);
}

/* Sets the +0x2D0 word of every entity of the object's group state to 1. */
/* Raises an alert flag on every object in this object's group. */
void entity_set_group_alert_b(Moby *moby)
{
    unsigned short *member_list;
    Moby *member;

    if (moby->group == 0xFF)
        return;
    member_list = g_moby_group_lists_l07[moby->group];
    while (moby->group != 0xFF && moby->group <= g_moby_group_count_l07[0] && member_list != 0 &&
           ((member_list != 0 && (short)member_list[-1] >= 0) || member_list == g_moby_group_lists_l07[moby->group])) {
        member = &g_moby_pool_start_l07[0][*member_list & 0x7FFF];
        if (member == 0)
            break;
        ((SiberiusEntityActionsVars *)member->pvars)->was_hit = 1;
        member_list++;
    }
}

extern CollisionHit g_collision_hit_l07;

/* With no platform attached, probe below the object and attach to the object hit when it is
   a platform (flag 2), recording the relative offset; otherwise carry the object along with
   the attached platform and rebuild its orientation. */
void RideMobyBelow(Moby *moby)
{
    SiberiusEntityActionsVars *state = moby->pvars;
    float rayStart[4] __attribute__((aligned(16)));
    float rayEnd[4] __attribute__((aligned(16)));
    float localOffset[4] __attribute__((aligned(16)));
    char *pos, *platform;

    platform = state->platform;
    if (platform == 0) {
        pos = moby->position;
        qcopy(rayStart, pos);
        qcopy(rayEnd, pos);
        rayStart[2] += 2.0f;
        rayEnd[2] -= 3.0f;
        if (CollLine(rayStart, rayEnd, 0, moby, 0) && g_collision_hit_l07.moby != 0) {
            if (moby_get_ride(g_collision_hit_l07.moby)->flags & 2) {
                state->platform = g_collision_hit_l07.moby;
                FastVecSub(localOffset, pos, (state->platform) + 0x10);
                vec_transform_by_object_or_given(state->platform, localOffset, localOffset, 0);
                state->floor_height = localOffset[2] - 1.0f;
                moby_get_attachment_rotation_angles(moby, state->platform, pos, moby->rot,
                             state->platform_position, state->platform_rotation);
            }
            state->move.flags |= 0x100;
        }
    } else {
        if (moby->state == SIBERIUS_ENTITY_WAITS_FOR_GROUP || moby->state == 11) {
            coll_apply_push_to_object(moby, platform, state->platform_position, state->platform_rotation, moby->position, moby->rot);
        } else {
            moby_transform_point_and_rotation_by_parent(moby, platform, moby->position, moby->rot, moby->position, moby->rot);
        }
        euler_rotation_basis(moby->rot_rows, moby->rot);
        mat_align_to_dir(moby->rot_rows, (state->platform) + 0xE0, 0);
        mat_get_euler_angles(moby->rot_rows, moby->rot);
        if (moby->flags & MOBY_MIRRORED)
            FastVecScale(moby->rot_rows[1], moby->rot_rows[1], -1.0f);
        if (moby->behavior == SIBERIUS_ENTITY_WAS_HIT) {
            FastVecSub(rayStart, moby->position, (state->platform) + 0x10);
            vec_transform_by_object_or_given(state->platform, rayStart, rayStart, 0);
            rayStart[2] = state->floor_height;
            matrix_mul_vec3((VecQuad *)rayStart, rayStart, (state->platform) + 0xC0);
            state->reaction.min_height = rayStart[2] + ((Moby *)state->platform)->position[2];
        }
    }
}

/* The 16-byte vector the object keeps. */

extern char *SpawnExplosion(VecQuad *, float, int, int, int, int, int, int, int, int, int, int, void *, float);

extern void part_spawn_masked_debris(char *, int, VecQuad *, float, float, float, float, int);

/* Arm the object's mode, then set up its position and hand it to the launcher.
   part_spawn_masked_debris's integer mask is its last parameter, and this compiler sets the
   arguments up in parameter order: the mask's store then comes after the four
   float copies, in the call's delay slot, as the retail has it. */
/* Plays the entity's death effects: an explosion, a sound and a burst of flying pickups. */
void entity_spawn_death_effects(Moby *moby)
{
    SiberiusEntityActionsVars *vars;
    VecQuad burst_pos[1];
    VecQuad impulse;

    vars = moby->pvars;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    moby->collision = 0;
    group_destroy_attached_parts(moby, &vars->first_blade);
    SetDeathBits(moby, 0, 3);
    burst_pos[0] = 0;
    ((float *)burst_pos)[2] = 0.75f;
    matrix_mul_vec3(burst_pos, burst_pos, moby->rot_rows);
    FastVecAdd(burst_pos, burst_pos, moby->position);
    SpawnExplosion(burst_pos, 0.6f, 0, 25, 20, 20, 20, 45, 1, 1, 0, 0, vars->platform, 20.0f);
    PlayMobySound(6, 0, moby);
    vec_scale_to_length(&impulse, vars->reaction.velocity, PER_SEC(3));
    part_spawn_masked_debris(moby, 1016, &impulse, 3.0f, 6.0f, 3.0f, 6.0f, 255);
}

extern void *part_spawn_between_points_depth_push(char *, int, int, char *, int, int, int);

/* Arm the object's mode ten and hand it to the shared launcher. */
/* Throws a group member at a target and switches it to its launched state. */
void entity_launch_member_a(Moby *moby, int from_pos, int to_pos, int owner, int flag)
{
    int random_value;

    moby_set_state(moby, 10, -1);
    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    moby->collision = moby->pclass->collision;
    random_value = math_random_int_range(0x2D, 0x4B);
    part_spawn_between_points_depth_push(moby, from_pos, to_pos, moby->rot, random_value, owner, flag);
}

extern LevelChunks g_level_chunks_l07;

/* Ticks two countdown timers, advances the frame counter and carries the object on its
   platform. */
void entity_tick_timers_ride_platform(Moby *moby)
{
    SiberiusShooterEntityVars *vars = moby->pvars;
    unsigned short counter;

    fast_dec_word_timer(&vars->call_delay);
    fast_dec_word_timer(&vars->timer_2D8);
    counter = moby->state_time;
    if (counter <= 0xFFFE)
        moby->state_time = counter + 1;
    if (g_level_chunks_l07.current != 0)
        entity_ride_platform_snap_height(moby);
    joint_turn_set_cheat_scale(moby, &vars->joint5_turn, 5, 1, 2.5f);
}

/* Twin of entity_set_group_alert_b. */
/* Raises an alert flag on every object in this object's group. */
void entity_set_group_alert_c(Moby *moby)
{
    unsigned short *member_list;
    Moby *member;

    if (moby->group == 0xFF)
        return;
    member_list = g_moby_group_lists_l07[moby->group];
    while (moby->group != 0xFF && moby->group <= g_moby_group_count_l07[0] && member_list != 0 &&
           ((member_list != 0 && (short)member_list[-1] >= 0) || member_list == g_moby_group_lists_l07[moby->group])) {
        member = &g_moby_pool_start_l07[0][*member_list & 0x7FFF];
        if (member == 0)
            break;
        ((SiberiusShooterEntityVars *)member->pvars)->was_hit = 1;
        member_list++;
    }
}

/* Plays the entity's death effects: an explosion, a sound and a burst of flying pickups. */
void entity_spawn_death_effects_b(Moby *moby)
{
    float position[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    SiberiusShooterEntityVars *state = moby->pvars;
    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & 0xefff;
    SetDeathBits(moby, 0, 3);
    *(VecQuad *)position = 0;
    position[2] = 0.75f;
    matrix_mul_vec3((VecQuad *)position, position, moby->rot_rows);
    FastVecAdd((VecQuad *)position, position, moby->position);
    SpawnExplosion((VecQuad *)position, 0.6f, 0, 25, 20, 20, 20, 45, 1, 1, 0, 0, state->platform, 20.0f);
    PlayMobySound(9, 0, moby);
    vec_scale_to_length((VecQuad *)direction, state->reaction.velocity, PER_SEC(3));
    part_spawn_masked_debris(moby, 0x7f8, (VecQuad *)direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xff);
}

/* Twin of entity_launch_member_a with the mode eight instead of ten. */
/* Throws a group member at a target and switches it to its launched state. */
void entity_launch_member_b(Moby *moby, int from_pos, int to_pos, int owner, int flag)
{
    int random_value;

    moby_set_state(moby, 8, -1);
    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    moby->collision = moby->pclass->collision;
    random_value = math_random_int_range(0x2D, 0x4B);
    part_spawn_between_points_depth_push(moby, from_pos, to_pos, moby->rot, random_value, owner, flag);
}

/* Per-frame update for moby class 3388: when each of up to eight conditions is met, it
   triggers the linked object once. */
void timed_trigger_slots_update(Moby *moby)
{
    int *vars = moby->pvars;
    int *target_ids;
    int *condition_ids;
    int i;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        condition_ids = vars;
        target_ids = vars + 8;
        for (i = 0; i < 8; i++) {
            if (target_ids[i] != -1) {
                if (IsPointInCuboid(g_hero.motion.pos, *condition_ids) != 0) {
                    moby_switch_group(target_ids[i], 1);
                    target_ids[i] = -1;
                }
            }
            condition_ids++;
        }
        break;
    }
}

/* Attaches this object to a parent object at a given offset and stores its starting position
   and facing. */
void moby_attach_to_parent(Moby *moby, Moby *parent, VecQuad *offset_pos, VecQuad *second_vec)
{
    VecQuad offsets[2];
    VecQuad *second = &offsets[1];
    SiberiusMobyAttachVars *vars;
    unsigned short flags;

    offsets[0] = *offset_pos;
    *second = *second_vec;

    flags = moby->flags;
    moby->flags = (flags & 0xFFBE) | 0x1000;

    vars = moby->pvars;
    moby->collision = moby->pclass->collision;
    moby_set_state((unsigned char *)moby, 2, -1);

    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;

    vars->parent = (int)parent;

    matrix_mul_vec3((VecQuad *)moby->position, offsets, parent->rot_rows);
    FastVecAdd((VecQuad *)moby->position, moby->position,
                  (char *)(vars->parent + 0x10));

    flags = moby->flags;
    moby->flags = flags & 0xEFFF;

    qcopy(vars->unk_F0, moby->position);
    qcopy(vars->unk_D0, second);
}

/* Play the fixed mode/value pair for this object. */
void entity_set_state_five(char *moby)
{
    moby_set_state(moby, 5, -1);
}

/* Store the mode value and the inverse of the launch factor. */
