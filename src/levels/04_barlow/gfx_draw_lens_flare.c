#include "common.h"
#include "structs/impact.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "pvars/barlow_encounter_trigger.h"
#include "pvars/gadgetron_hound.h"
#include "pvars/barlow_item_pickup.h"
#include "pvars/barlow_lift.h"
#include "pvars/barlow_tribesman.h"
#include "pvars/linked_groups_toggle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/hero.h"
#include "globals/screen_width.h"

extern u8 g_barlow_trigger_started;
extern u8 g_barlow_start_trigger_data;

extern void func_40A090(int a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5);

/* barlow_item_pickup_trigger_update: the sda incomplete arrays keep retail's absolute macro loads
   (lui into the destination register); g_inventory_have_flags is the inventory have-flag table. */
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern s32 g_level_frame_count_l04[] __attribute__((sda));
extern Cuboid *g_cuboids_l04[] __attribute__((sda));

extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern RequestQueue g_request_queue_l04;

typedef struct {
    Moby *moby; s32 state; f32 intensity; s32 pad_c;
    s16 alpha[16]; s16 tex[16]; s32 color[16]; f32 dist[16]; f32 scale[16];
} LensFlare;
extern LensFlare g_lens_flare_state_l04;
extern CameraSystem g_camera_l04;
extern int g_lens_l04_flare_base_size;
extern ScreenWidth g_screen_width __attribute__((sda));

/* Projects the flare object to the screen and draws its 14 sprites along the line
   through the screen centre, faded by distance and by how far off-centre it is
   (RAC1 draw_lens_flare). The base size is read through a pointer: retail
   rematerializes its address inside the loop. */
void gfx_l04_draw_lens_flare(Moby *object) {
    u8 *vars = object->pvars;
    f32 scr[4], ctr[4], d[4], off[4], at[4];
    f32 dist, fade, fx, fy, half;
    int i, size, rgba, x, y;
    long long tex;
    int *baseSize;

    if (g_lens_flare_state_l04.state != 1 || (g_lens_flare_state_l04.moby->state & 0x80)) {
        g_lens_flare_state_l04.state = 0;
        return;
    }
    if (g_lens_flare_state_l04.intensity <= 0.0f)
        return;
    dist = fast_vec_dist(g_camera_l04.pos, vars + 0x30);
    ctr[0] = IntToFloat(g_screen_width.half_width);
    ctr[1] = IntToFloat(g_screen_width.half_height);
    baseSize = &g_lens_l04_flare_base_size;
    gfx_project_world_point_to_screen(scr, vars + 0x30);
    scr[0] = (scr[0] - IntToFloat(g_screen_width.left)) * 0.0625f;
    scr[1] = (scr[1] - IntToFloat(g_screen_width.top)) * 0.0625f;
    d[0] = ctr[0] - scr[0];
    d[1] = ctr[1] - scr[1];
    for (i = 0; i < 14; i++) {
        tex = GetEffectTextureDescriptor(g_lens_flare_state_l04.tex[i] + 0x49);
        off[0] = d[0] * g_lens_flare_state_l04.dist[i];
        off[1] = d[1] * g_lens_flare_state_l04.dist[i];
        at[0] = ctr[0] + off[0];
        at[1] = ctr[1] + off[1];
        fade = dist - 5.0f;
        if (fade > 1.0f)
            fade = 1.0f;
        else if (fade < 0.0f)
            fade = 0.0f;
        fx = math_fabs(d[0]) / ctr[0] * -5.0f + 5.5f;
        if (fx > 1.0f)
            fx = 1.0f;
        else if (fx < 0.0f)
            fx = 0.0f;
        fy = math_fabs(d[1]) / ctr[1] * -5.0f + 5.5f;
        if (fy > 1.0f)
            fy = 1.0f;
        else if (fy < 0.0f)
            fy = 0.0f;
        fade *= fx * fy * g_lens_flare_state_l04.intensity;
        rgba = (FloatToInt(fade * g_lens_flare_state_l04.alpha[i]) << 24) | (g_lens_flare_state_l04.color[i] & 0xFFFFFF);
        size = FloatToInt(*baseSize * g_lens_flare_state_l04.scale[i]);
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
        half = size >> 1;
        x = FloatToInt(at[0] - half);
        y = FloatToInt(at[1] - half);
        DrawTexturedQuad(x, y, size, size, 0, 0, 0x40, 0x40, rgba, tex);
    }
    g_lens_flare_state_l04.intensity = 0.0f;
}
/* Counts the object's state up, easing its timer down while it is over the
   limit, and hands the level's recorder the object's channel when it runs out. */
void barlow_lift_update(Moby *object) {
    BarlowLiftVars *vars = object->pvars;

    if (object->state == 0)
        object->state = 1;
    if (object->state == 2) {
        f32 height = object->position[2];
        if (height >= 30.0f)
            object->position[2] = height - PER_SEC(17);
        if (object->position[2] < 30.0f)
            object->state = 4;
    }
    if (object->state == 3) {
        math_spring_float_to_goal(&object->position[2], vars, 55.0f,
                      PER_SEC_SQ(30), PER_SEC_SQ(50),
                      PER_SEC(27));
        if (55.0f <= object->position[2]) {
            PlayMobySound(0, 0, object);
            vars->unk_04 = 0;
            object->state = 1;
        }
    }
}
typedef struct BarlowEntry { u8 bytes[256]; } BarlowEntry;
extern u16 *g_moby_group_lists_l04[];
extern u8 g_str_linked_groups_debug_a[];
extern u8 g_str_linked_groups_debug_b[];
extern void STUB_printf(const char *, ...);

/* Waits for a trigger, then switches on the linked groups of objects, and switches them back off when the trigger ends. */
void linked_groups_toggle(Moby *object) {
    LinkedGroupsToggleVars *data = object->pvars;
    int i;
    if (object->state == 0) {
        if (IsPointInCuboid(g_hero.motion.pos, data->cuboid_index))
            object->state = 1;
    }
    if (object->state == 1) {
        u16 *ids;
        Moby *entry;
        Moby *base;
        for (i = 0; i < 4; i++) {
            if (g_moby_group_lists_l04[*(int *)((u32)data + (i << 2))] && moby_count_group_not_in_state(*(int *)((u32)data + (i << 2)), -1) >= 2) {
                base = g_moby_pool_start_l04;
                ids = g_moby_group_lists_l04[*(int *)((u32)data + (i << 2))];
                do {
                    entry = (unsigned char *)&base->bsphere[(*ids & 0x7FFF) * 64];
                    entry->flags |= MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
                    entry->collision = 0;
                } while ((s16)*ids++ >= 0);
            }
        }
        STUB_printf(g_str_linked_groups_debug_a);
        object->state = 2;
    }
    if (object->state == 2) {
        if (!IsPointInCuboid(g_hero.motion.pos, data->cuboid_index))
            object->state = 3;
    }
    if (object->state == 3) {
        u16 *ids;
        Moby *entry;
        Moby *base;
        for (i = 0; i < 4; i++) {
            if (g_moby_group_lists_l04[*(int *)((u32)data + (i << 2))] && moby_count_group_not_in_state(*(int *)((u32)data + (i << 2)), -1) >= 2) {
                base = g_moby_pool_start_l04;
                ids = g_moby_group_lists_l04[*(int *)((u32)data + (i << 2))];
                do {
                    entry = (unsigned char *)&base->bsphere[(*ids & 0x7FFF) * 64];
                    entry->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                    entry->collision = entry->pclass->collision;
                    entry->flags &= ~MOBY_NO_UPDATE;
                } while ((s16)*ids++ >= 0);
            }
        }
        STUB_printf(g_str_linked_groups_debug_b);
        DeleteMoby(object);
    }
}

extern void func_40A090(int a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5);

extern u8 g_barlow_l04_path_points_a[] __attribute__((sda));
extern u8 g_barlow_l04_path_points_b[] __attribute__((sda));
extern u8 g_barlow_path_points_c[] __attribute__((sda));
extern u8 g_barlow_path_points_d[] __attribute__((sda));
extern u8 g_barlow_path_points_e[] __attribute__((sda));
extern u8 g_barlow_l04_path_vectors_b[] __attribute__((sda));
extern u8 g_barlow_l04_path_vectors_d[] __attribute__((sda));
extern u8 g_barlow_path_vectors_e[] __attribute__((sda));
extern u8 g_barlow_path_lengths_a[] __attribute__((sda));
extern u8 g_barlow_path_lengths_b[] __attribute__((sda));
extern u8 g_barlow_path_lengths_c[] __attribute__((sda));
extern u8 g_barlow_path_lengths_d[] __attribute__((sda));
extern u8 g_barlow_path_lengths_e[] __attribute__((sda));
extern u8 g_barlow_path_lengths_f[] __attribute__((sda));
extern u8 g_barlow_path_lengths_g[] __attribute__((sda));
extern u8 g_barlow_path_starts_a[] __attribute__((sda));
extern u8 g_barlow_path_starts_b[] __attribute__((sda));
extern u8 g_barlow_path_starts_c[] __attribute__((sda));
extern u8 g_barlow_path_starts_d[] __attribute__((sda));
extern u8 g_barlow_path_starts_e[] __attribute__((sda));
extern u8 g_barlow_path_starts_f[] __attribute__((sda));
extern u8 g_barlow_path_starts_g[] __attribute__((sda));
extern u8 g_barlow_path_total_a[] __attribute__((sda));
extern u8 g_barlow_path_total_b[] __attribute__((sda));
extern u8 g_barlow_path_total_c[] __attribute__((sda));
extern u8 g_barlow_path_total_d[] __attribute__((sda));
extern u8 g_barlow_path_total_e[] __attribute__((sda));
extern u8 g_barlow_path_total_f[] __attribute__((sda));
extern u8 g_barlow_path_total_g[] __attribute__((sda));
extern u8 g_barlow_path_vectors_a[];
extern u8 g_barlow_l04_path_vectors_b_2[];
extern u8 g_barlow_path_vectors_c[];
extern u8 g_barlow_l04_path_vectors_d_2[];
extern u8 g_barlow_l04_path_points_a_2[];
extern u8 g_barlow_l04_path_points_b_2[];

extern void path_measure_segments(int, void *, void *, void *, void *, void *);

/* Sets up the seven animation walk paths used by the Barlow cutscene. */
void barlow_init_animation_paths(void) {
    path_measure_segments(7, g_barlow_l04_path_points_a, g_barlow_path_vectors_a, g_barlow_path_lengths_a, g_barlow_path_starts_a, g_barlow_path_total_a);
    path_measure_segments(3, g_barlow_l04_path_points_b, g_barlow_l04_path_vectors_b, g_barlow_path_lengths_b, g_barlow_path_starts_b, g_barlow_path_total_b);
    {
        u8 *data = g_barlow_l04_path_points_a_2;
        path_measure_segments(11, data, g_barlow_l04_path_vectors_b_2, g_barlow_path_lengths_c, g_barlow_path_starts_c, g_barlow_path_total_c);
    }
    path_measure_segments(6, g_barlow_path_points_c, g_barlow_path_vectors_c, g_barlow_path_lengths_d, g_barlow_path_starts_d, g_barlow_path_total_d);
    path_measure_segments(9, g_barlow_l04_path_points_b_2, g_barlow_l04_path_vectors_d_2, g_barlow_path_lengths_e, g_barlow_path_starts_e, g_barlow_path_total_e);
    path_measure_segments(3, g_barlow_path_points_d, g_barlow_l04_path_vectors_d, g_barlow_path_lengths_f, g_barlow_path_starts_f, g_barlow_path_total_f);
    path_measure_segments(2, g_barlow_path_points_e, g_barlow_path_vectors_e, g_barlow_path_lengths_g, g_barlow_path_starts_g, g_barlow_path_total_g);
}

/* On its first update waits for a go signal, then sets a level flag and moves to the next state. */
void barlow_start_trigger_update(Moby *object) {
    if (object->state != 0)
        return;
    if (((int (*)(void))flag_is_third_pending_set)() != 0) {
        STUB_printf(&g_barlow_start_trigger_data);
        g_barlow_trigger_started = 1;
        moby_set_state(object, 1, -1);
    }
}
/* Counts the object up, turns it towards the hero and keeps the turn inside
   a sixty degree limit, then hands the result to the frame helpers. */
void enemy_turn_toward_hero(Moby *object) {
    GadgetronHoundVars *vars = object->pvars;
    Moby *target;
    f32 angle, negLimit, deltaX, deltaY, limit;

    gfx_update_color_fade(object, (u8 *)vars + 0x50);
    fast_dec_word_timer(&vars->bark_delay);
    FastDecTimer(&vars->timer_302);
    if (object->state_time <= 0xFFFE)
        object->state_time = object->state_time + 1;
    if (object->behavior == 2) {
        target = vars->aim.moby;
        deltaX = target->position[0] - object->position[0];
        deltaY = target->position[1] - object->position[1];
        limit = DEG(60);
        angle = fast_arc_tan(deltaX, deltaY);
        angle = fast_subtract_rotations(angle, object->rot[2]);
        if (limit < angle) {
            angle = limit;
        } else {
            negLimit = -limit;
            if (angle < negLimit)
                angle = negLimit;
        }
        if (object->flags & 0x8000)
            angle = -angle;
        angle = FastAddRotations(angle, vars->joint1_turn.goal[2]);
        vars->joint1_turn.goal[2] = angle;
        if (limit < angle) {
            vars->joint1_turn.goal[2] = limit;
        } else {
            negLimit = -limit;
            if (angle < negLimit)
                vars->joint1_turn.goal[2] = negLimit;
        }
    }
    joint_turn_set_cheat_scale(object, &vars->joint1_turn, 1, 1, 2.5f);
}
/* subtracts the sub-structure's field from the owner's timer and reports it */
int linked_part_consume_timer(Moby *object) {
    BarlowTribesmanVars *vars = object->pvars;
    Impact *part = moby_get_hit(vars->child_290, 0x10000, 0);

    if (part != 0) {
        vars->info.health -= part->damage;
        return 1;
    }
    return 0;
}

/* Frees up to three linked child objects and clears the links to them. */
void linked_children_free(Moby *object) {
    BarlowTribesmanVars *vars = object->pvars;
    Moby *child;

    child = vars->child_2AC;
    if (child != 0) {
        DeleteMoby(child);
        vars->child_2AC = 0;
    }
    child = vars->child_288;
    if (child != 0) {
        DeleteMoby(child);
        vars->child_288 = 0;
    }
    child = vars->child_290;
    if (child != 0) {
        DeleteMoby(child);
        vars->child_290 = 0;
    }
}
extern f32 math_approach_target_with_direction_mode(void *, f32, void *, f32, f32, f32, int);

/* Walks the object toward a target while turning to face it. Returns 1 when it has arrived and finished turning, or when it has been stuck for too long. */
int enemy_walk_toward_target(Moby *object, void *target, f32 desiredHeading, f32 speed, f32 stopDistance, f32 margin) {
    f32 delta[4], displacement[4], destination[4];
    f32 angle, frameSpeed = 0.0f;
    BarlowTribesmanVars *data = object->pvars;
    int done = 0;
    f32 distance, acceleration;
    FastVecSub(delta, target, object->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    acceleration = speed * PER_SEC_SQ(3);
    if (stopDistance < distance) {
        int collision = data->collision;
        angle = 0.0f;
        ComputeRegionRouteHeading(object->position, target, &angle, data->route_nodes, collision, &data->route_node, &data->route_next, margin, 0.4f);
        math_approach_target_with_direction_mode(&object->rot[2], angle, &data->brake, DEG(0.4f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (FastDiffRots(object->rot[2], angle) < DEG(30)) {
            math_step_value_toward_target(&frameSpeed, &data->walk_speed, distance, acceleration, acceleration, speed * PER_SEC(1));
        } else {
            data->walk_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&object->rot[2], desiredHeading, &data->brake, DEG(0.4f), 0.2f, PER_SEC(DEG(720)), 0);
        ApproachValue(&data->walk_speed, 0.0f, acceleration);
        if (data->walk_speed == 0.0f && FastDiffRots(object->rot[2], desiredHeading) < DEG(5)) {
            data->brake = 0.0f;
            done = 1;
        }
    }
    vec_scale_to_length(displacement, object->rot_rows, data->walk_speed);
    FastVecAdd(destination, displacement, object->position);
    if (!moby_move_over_ground(object, object->position, destination, 0.75f, 0.75f, 0.4f, DEG(30), 0))
        data->stuck_frames += 1;
    if (data->stuck_frames >= 30) {
        data->stuck_frames = 0;
        done = 1;
    }
    return done;
}

/* Counts down the object's timers, ages the object by one tick and updates its animation blending. */
void enemy_tick_timers_blend(Moby *object) {
    char *vars = object->pvars;
    u16 age;

    gfx_update_color_fade(object, vars + 0x50);
    FastDecTimer(vars + 0x270);
    FastDecTimer(vars + 0x272);
    FastDecTimer(vars + 0x26);
    age = object->state_time;
    if (age <= 0xFFFE) {
        object->state_time = age + 1;
    }
    vars += 0x2C0;
    joint_turn_update(object, vars, 4, 0.03f, 0.3f);
    joint_turn_set_cheat_scale(object, vars, 4, 1, 2.5f);
}
/* Starts the object's encounter state and, once it is running, hands the level's
   camera table the object's slot and asks the frame helpers to update it. */
void barlow_encounter_trigger_update(Moby *object) {
    BarlowEncounterTriggerVars *links = object->pvars;

    if (object->state == 0) {
        if (g_moby_group_flags[object->mission + g_current_map_index * 16] & 0x80) {
            DeleteMoby(object);
            return;
        }
        object->state = 1;
    }
    if (object->state == 1) {
        if (flag_is_third_pending_set(&g_moby_pool_start_l04[links->watched_moby])) {
            moby_mark_table_entry_flagged(object->mission);
            req_push_queue(&g_request_queue_l04, 0x38);
            req_launch_queued(&g_request_queue_l04);
            game_set_slowdown_factor();
            DeleteMoby(object);
        }
    }
}
/* On the first update: with inventory item 0x1F owned, the byte at D_001395B8+0x12
   clear and the level counter D_L04_001B2008 below 5, passes the +0x30/+0x70 vectors
   of the level record the object names to hero_reset_position_and_direction (RAC1's Hero_ResetToPosition
   call shape); with the item owned and that byte set, hands the object to
   DeleteMoby. Later, once IsPointInCuboid accepts the hero position (g_hero_position) for
   the object's volume and the item is still owned, sets the byte and does the same. */
void barlow_item_pickup_trigger_update(Moby *object) {
    BarlowItemPickupVars *vars = object->pvars;
    Cuboid *record;
    if (object->state == 0) {
        if (g_inventory_have_flags[0x1F] != 0 && g_game_flag_table[0x12] == 0 && g_level_frame_count_l04[0] < 5) {
            record = &g_cuboids_l04[0][vars->cuboid];
            hero_reset_position_and_direction(record->position, record->rotation, 0, 1);
        } else if (g_inventory_have_flags[0x1F] != 0 && g_game_flag_table[0x12] != 0) {
            DeleteMoby(object);
            return;
        } else {
            object->state = 1;
        }
        object->update_dist = 0xFF;
    }
    if (object->state == 1) {
        if (IsPointInCuboid(g_hero.motion.pos, vars->volume) != 0) {
            if (g_inventory_have_flags[0x1F] != 0) {
                g_game_flag_table[0x12] = 1;
                DeleteMoby(object);
            }
        }
    }
}
