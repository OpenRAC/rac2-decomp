#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "structs/collision.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/scripted_pickup.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_trooper.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/collision.h"

typedef struct { unsigned char pad[0x70]; long f70, f78, f80, f88; } QuadPacket;
typedef union {
    QuadPacket packet;
    struct { Vec4 corners[4]; unsigned int colours[4]; float uv[8]; } geometry;
} RenderQuad;

extern char *g_moby_group_lists_l20[];

extern Moby *g_moby_pool_start_l20 __attribute__((sda));

extern float g_group_saved_heights[];

extern int g_level_frame_count_l20 __attribute__((sda));

extern int trooper_spawn_parts(char *, int);

extern void SpawnHealthThresholdEffects(char *);

extern void trooper_count_closer_mates(char *);

extern float math_approach_target_with_direction_mode(char *, float, char *, float, float, float, int);

/* Updates the trooper every frame: its body parts, its aim at the player, and its age counter. */
void trooper_update_body(char *moby_in) {
    Moby *moby = moby_in;
    YeedilTrooperVars *vars;
    f32 turn_rate;
    f32 angle_delta;
    u16 age;

    vars = moby->pvars;
    trooper_spawn_parts(moby, 0);
    SpawnHealthThresholdEffects(moby);
    if ((g_level_frame_count_l20 & 7) == (((s32)moby >> 8) & 7)) {
        trooper_count_closer_mates(moby);
    }
    turn_rate = DEG_PER_SEC_SQ(2000);
    angle_delta = fast_subtract_rotations(vars->gun_yaw, moby->rot[2]);
    {
        f32 turn_rate2 = turn_rate;
        math_approach_target_with_direction_mode(&vars->gun_turn, angle_delta, &vars->gun_turn_velocity, turn_rate, turn_rate2, DEG_PER_SEC(2000), 0);
    }
    vars->gun_yaw = moby->rot[2];
    age = moby->state_time;
    if ((u32)age <= 0xFFFE) {
        moby->state_time = age + 1;
    }
}

/* Plays one animation on the trooper and on its torso part. */
void trooper_play_anim_with_torso(Moby *moby, int anim_id, int blend_time, float frame) {
    YeedilTrooperVars *state = moby->pvars;

    if (moby->next_seq != anim_id) {
        anim_start_blended(moby, anim_id, (int)frame, blend_time);
    }
    anim_start_blended(state->child_254, anim_id, (int)frame, blend_time);
}

/* Takes the trooper apart: resets it and deletes its torso and leg parts. */
void trooper_destroy_parts(Moby *moby) {
    YeedilTrooperVars *state = moby->pvars;
    char **slot_ptr;
    int i;

    moby_set_state(moby, 6, 2);
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    moby->collision = 0;
    if ((int)(void *)state->child_254 != 0) {
        DeleteMoby(state->child_254);
        state->child_254 = 0;
    }
    slot_ptr = (char **)&state->child_258;
    for (i = 1; i >= 0; i--) {
        if (*slot_ptr != 0) {
            DeleteMoby(*slot_ptr);
            *slot_ptr = 0;
        }
        slot_ptr++;
    }
}

/* Creates the torso and leg parts if asked, then puts them on the trooper pose. Returns 0 if a part cannot be made. */
int trooper_spawn_parts(char *moby_in, int create_parts) {
    Moby *part;
    char *leg_slot;
    Moby *moby = moby_in;
    YeedilTrooperVars *vars;
    char *work;
    int leg_index;
    char *leg_slot_ptr;
    int leg_blend;
    int result;

    vars = moby->pvars;
    if (create_parts != 0) {
        if ((char *)vars->child_254 == 0) {
            part = (char *)CreateMoby(MOBY_CLASS_MEGACORP_TROOPER_TORSO);
            if (part == 0) {
                result = 0;
                return result;
            }
            moby_init_child_from_parent(part, moby);
            part->parts_left = 0x3FF;
            vars->child_254 = part;
        }
        work = 0;
        leg_slot = ((char *)&vars->child_258);
        while ((int)work < 2) {
            if (*(u32 *)leg_slot == 0) {
                part = (char *)CreateMoby(MOBY_CLASS_ROTATING_BOUNCING_EFFECT_2);
                if (part == 0) {
                    result = 0;
                    return result;
                }
                moby_init_child_from_parent(part, moby);
                *(u32 *)leg_slot = part;
            }
            work++;
            leg_slot += 4;
        }
    }
    work = (char *)moby_pack_handle(moby);
    if ((char *)vars->child_254 != 0) {
        moby_transform_joint_to_world(moby, 0, vars->child_254->position);
        vars->child_254->rot[2] = FastAddRotations(moby->rot[2], vars->gun_turn);
        refresh_moby_spatial_bounds(vars->child_254);
        moby_set_light_color(vars->child_254, work);
        if (vars->child_254->next_seq != moby->next_seq) {
            anim_start_blended(vars->child_254, moby->next_seq, moby->next_frame, 0xA);
        }
    }
    leg_index = 0;
    leg_blend = 6;
    leg_slot_ptr = ((char *)&vars->child_258);
    while (leg_index < 2) {
        if (*(u32 *)leg_slot_ptr != 0) {
            moby_copy_joint_transform_to_object(vars->child_254, *(u32 *)leg_slot_ptr, leg_index, (leg_index == 1) ? leg_blend : 0);
            moby_set_light_color(*(u32 *)leg_slot_ptr, work);
        }
        leg_index++;
        leg_slot_ptr += 4;
    }
    result = 1;
    return result;
}

extern CameraSystem g_camera_l20;

/* trooper_choose_stand_point: picks a point state[0x260] 8 to 12 units (in xy) from a target.
 * When the target at state[0x200] is the hero's moby g_hero.moby, the point
 * is placed around the hero's position g_hero.motion.pos at an angle within 45
 * degrees of g_camera_yaw_l20.  Otherwise it is the offset from the target to this
 * moby, shortened to that distance when longer, added back to the target's position.
 * state + 0x260 and arg0 + 0x10 are written at each use rather than kept in variables:
 * that is what gives retail's copy of the pointer in a register live after the if. */
/* Picks a spot near the target where the trooper wants to stand. */
void trooper_choose_stand_point(Moby *moby) {
    YeedilTrooperVars *state = moby->pvars;
    f32 dist;
    f32 angle;

    dist = math_random_float_range(8.0f, 12.0f);
    if ((void *)state->aim.moby == g_hero.moby) {
        angle = math_random_float_range(-45.0f, 45.0f);
        angle = FastAddRotations(angle * DEG(1), g_camera_l20.rot[2]);
        state->side_x = FastCos(angle) * dist;
        state->side_y = FastSin(angle) * dist;
        state->unk_268 = 0;
        FastVecAdd(&state->side_x, &state->side_x, g_hero.motion.pos);
    } else {
        FastVecSub(&state->side_x, moby->position, state->aim.moby->position);
        if (dist < FastVecLength(&state->side_x)) {
            vec_set_length_xy(&state->side_x, &state->side_x, dist);
        }
        FastVecAdd(&state->side_x, &state->side_x, state->aim.moby->position);
    }
    state->move.target_distance = vec_distance_xy(moby->position, &state->side_x);
}

extern void electric_orb_draw_arms(char *);

extern void electric_orb_draw_ball(char *);

extern void electric_orb_update_trails(char *);

/* Draws the electric orb effect by running its three drawing steps in order. */
void electric_orb_draw(char *moby) {
    electric_orb_draw_arms(moby);
    electric_orb_draw_ball(moby);
    electric_orb_update_trails(moby);
}

/* Lowers every object of a group by 20 units, hides them, and remembers their old heights. */
void group_lower_save_heights(Moby *moby) {
    s32 index = ((ScriptedPickupVars *)moby->pvars)->group;
    u16 *id_list = (u16 *)g_moby_group_lists_l20[index];

    if (id_list != 0) {
        Moby *base = g_moby_pool_start_l20;
        f32 twenty = 20.0f;
        f32 *saved_z = g_group_saved_heights;

        do {
            u16 entry = *id_list;
            Moby *member = (char *)&base->bsphere[((entry & 0x7FFF)) * 64];

            *saved_z = member->position[2];
            saved_z++;
            member->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            member->position[2] = member->position[2] - twenty;
        } while (*(s16 *)id_list++ >= 0);
    }
}

/* Lifts a group of objects back from their lowered height as a timer runs, then shows them again. */
void group_raise_from_saved_heights(Moby *moby) {
    ScriptedPickupVars *vars = moby->pvars;
    u16 *id_list = (u16 *)g_moby_group_lists_l20[vars->group];
    f32 *saved_z;
    Moby *base;
    f32 scale;

    if (id_list == 0) {
        return;
    }
    {
        f32 progress = IntToFloat(vars->frames) * vars->step;
        scale = cubic_hermite_scalar(-1.0f, 0.0f, 1.0f, 0.0f, 1.0f - progress);
    }
    saved_z = g_group_saved_heights;
    base = g_moby_pool_start_l20;
    do {
        f32 old_z = *saved_z;
        u16 entry = *id_list;
        Moby *member = (char *)&base->bsphere[((entry & 0x7FFF)) * 64];
        f32 low_z = old_z - 20.0f;

        saved_z++;
        member->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
        member->position[2] = low_z + (old_z - low_z) * scale;
    } while (*(s16 *)id_list++ >= 0);
}

extern LevelPath *g_paths_l20[];

typedef struct {
    /* 0x000 */ u8 pad_000[0x134];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x92];
    /* 0x1CA */ s16 unk_1CA;
} MobyIsNearGoalPointVars;

/* Tells whether this object is done or close enough to its goal point. */
s32 moby_is_near_goal_point(char *moby_in, s32 table_id) {
    Moby *moby = moby_in;
    s32 id = table_id;
    MobyIsNearGoalPointVars *vars;
    s32 result;
    f32 distance;

    vars = moby->pvars;
    result = path_check_entry_for_moby(moby, id);
    if (result == 0) {
        if (id != -1) {
            distance = vec_distance_xy(moby->position,
                               (char *)&g_paths_l20[id]->points[vars->unk_1CA].x);
            if (!(vars->unk_134 > distance)) {
            } else {
                result = 1;
            }
        }
    }
    return result;
}

/* tethered_body_update is in moby_set_scaled_speed_capped.c (it reads three floats through $gp); its
   near miss is in nonmatching/levels/func_L20_004395B0.c. */
