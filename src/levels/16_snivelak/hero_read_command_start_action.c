#include "common.h"
#include "structs/collision.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/math.h"


extern CollisionHit g_collision_hit_l16;

/* Field names follow RAC1's hero collision step (hero_collision.c). */

extern int g_spherical_world_l16 __attribute__((sda));

extern int coll_test_point(float, void *, int, void *);
extern int coll_capsule(float, void *, int, void *, float);
extern int coll_process_triangles(void *, float);

extern int g_current_map_index __attribute__((sda));
extern int g_arena_active_l16 __attribute__((sda));
extern u8 g_hero_input_enabled __attribute__((sda));

/* Same body as hero_process_input_command, with this function's own callees. */
/* Reads the controller command for the player and starts the attack, jump or hover state it asks for. */
void hero_read_command_start_action(void)
{
    short command = g_hero.ground_type;
    u8 saved = g_hero.ground_sound_class;
    int active;

    FastMemZero16((short *)&g_hero.ground_type, 16);
    g_hero.ground_type = command;
    g_hero.ground_sound_class = saved;
    g_hero.wading = 0;
    g_hero.magnet_mode = 0;
    if (g_hero.tilt_disabled) return;
    active = 0;
    if (g_hero.grounded_frames || (g_hero.state.current == HERO_STATE_CHARGE_BOOTS && g_hero.ground_distance < 0.4f)) active = 1;
    if (command == -1) return;
    if (command == GROUND_MAGNET && !g_hero.grab_lockout &&
        (!g_hero.frames_off_ground || g_hero.ground_distance < 2.5f)) {
        g_hero.on_magnet_ground = 1;
        if (!g_hero.vehicle_mode && g_hero_input_enabled) g_hero.magnet_mode = 1;
    }
    if (command == GROUND_QUICKSAND) g_hero.on_quicksand = 1;
    if (command == GROUND_DEADLY) g_hero.on_deadly_ground = 1;
    if (command == GROUND_BURNING) g_hero.on_burning_ground = 1;
    if (command == GROUND_SLIPPERY) g_hero.on_slip_ground = 1;
    if (command == GROUND_SLIPPERY_NO_LEDGE) g_hero.on_slip_ground = 1;
    if (g_hero.on_burning_ground) {
        if (g_hero.on_burning_ground && active &&
            (g_hero.state.current != HERO_STATE_BURN_JUMP || g_hero.past_jump_apex)) {
            if (g_hero.health.hp) { hero_l16_set_move_state(HERO_STATE_BURN_JUMP,1); return; }
            if (g_current_map_index == LEVEL_MAKTAR_NEBULA && g_arena_active_l16) { hero_l16_set_move_state(HERO_STATE_ELECTRIC_DEATH,1); return; }
            if (*(int *)(((u8 *)g_hero.moby->pclass) + 0x1f0)) { hero_l16_set_move_state(HERO_STATE_BURN_DEATH,1); return; }
            hero_l16_set_move_state(HERO_STATE_DYING,1); return;
        }
    }
    if (g_hero.on_quicksand && g_hero.state.current != HERO_STATE_QUICKSAND_STUCK && g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
        math_fabs(g_hero.sink_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f &&
        g_hero.sink_surface_z-g_hero.motion.pos[2] > 0.0f &&
        (g_hero.state.current != HERO_STATE_QUICKSAND_JUMP || g_hero.past_jump_apex) &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        if (!g_hero.health.hp) { hero_l16_set_move_state(HERO_STATE_DEADLY_GROUND_SINK,1); return; }
        hero_l16_set_move_state(HERO_STATE_QUICKSAND_STUCK,1); return;
    }
    if (!g_hero.on_deadly_ground || g_hero.state.current == HERO_STATE_DEADLY_GROUND_SINK || g_hero.state.current == HERO_STATE_FATAL_FALL) return;
    if (!(math_fabs(g_hero.sink_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f)) return;
    if (!(g_hero.sink_surface_z-g_hero.motion.pos[2] > 0.0f)) return;
    if (!(g_hero.motion.displacement[2] < 0.0f) && g_hero.state.current != HERO_STATE_CHARGE_BOOTS) return;
    if (g_current_map_index == LEVEL_BOLDAN) {
        hero_l16_set_move_state(HERO_STATE_FATAL_FALL, 1);
        return;
    }
    hero_l16_set_move_state(HERO_STATE_DEADLY_GROUND_SINK, 1);
}

/* Moves the player out of walls and floors after a step; returns -1 if it was pushed far, 1 otherwise. */
int hero_l16_push_out_of_collision(int mode)
{
    Vec4A previous;
    Vec4A offset, displacement;
    float extent;
    int facingUp, iteration, hit;

    if (g_hero.collision_off_frames) return 1;
    qcopy(&previous, &(*(VecQuad *)&g_hero.motion.pos[0]));
    vec_clear_128(&offset);
    if (g_hero.path_constrain_pending) {
        hero_check_timed_condition();
        g_hero.path_constrain_pending = 0;
    }
    facingUp = 0;
    if (FastVecDot(&(*(Vec4A *)&g_hero.rot_matrix[8]), &(*(Vec4A *)&g_hero.gravity_dir[0])) > -0.92f) facingUp = 1;
    switch (g_hero.state.control_mode) {
    case 17:
        break;
    case 15:
        vec_clear_128(&offset);
        offset.z = 0.8f;
        matrix_mul_vec3(&offset, &offset, ((char *)g_hero.moby) + 0xc0);
        break;
    default:
        if (g_hero.gravity_mode || g_hero.ground_tilt_timer || facingUp) {
            if (g_hero.vehicle_mode == 2) {
                cam_offset_point_in_view_space((VecQuad *)&offset, (VecQuad *)&offset, 5.0f);
            } else if (g_hero.gravity_mode == 1 || g_hero.ground_tilt_timer) {
                hero_build_relative_point(&offset.x, 0, 0.0f, 0.0f, 0.6f);
            } else if (g_spherical_world_l16) {
                cam_offset_point_in_view_space((VecQuad *)&offset, (VecQuad *)&offset, 0.77f);
            } else {
                hero_build_relative_point(&offset.x, 0, 0.0f, 0.0f, g_hero.capsule_bottom);
            }
        } else {
            offset.z = g_hero.capsule_bottom;
        }
        break;
    }
    FastVecAdd(&(*(VecQuad *)&g_hero.motion.pos[0]), &(*(VecQuad *)&g_hero.motion.pos[0]), &offset);
    for (iteration = 0; iteration < 8; ++iteration) {
        if (g_hero.state.control_mode == 15) {
            if (!coll_test_point(0.45f, &(*(VecQuad *)&g_hero.motion.pos[0]), 0x324, g_hero.moby)) break;
        } else {
            Hero *player = (&g_hero);
            if (player->gravity_mode || facingUp) {
                hit = coll_test_point(player->capsule_radius, player->motion.pos, 0x324, player->moby);
                if (!player->triangles_off_timer)
                    hit |= coll_process_triangles(player->motion.pos, player->capsule_radius);
                if (!hit) break;
            } else {
                extent = player->capsule_top - player->capsule_bottom;
                if (extent < 0.05f) extent = 0.05f;
                hit = coll_capsule(player->capsule_radius, player->motion.pos, 0x324,
                                        player->moby, extent);
                if (!player->triangles_off_timer)
                    hit |= coll_process_triangles(player->motion.pos, player->capsule_radius);
                if (!hit) break;
            }
        }
        qcopy(&(*(VecQuad *)&g_hero.motion.pos[0]), &g_collision_hit_l16.pushed.q);
        qcopy(&(*(VecQuad *)&g_hero.wall_contact_normal[0]), &g_collision_hit_l16.normal.q);
        qcopy(&(*(VecQuad *)&g_hero.wall_contact_point[0]), &g_collision_hit_l16.point.q);
        g_hero.wall_hit = 1;
        g_hero.coll_hit_moby = (void *)g_collision_hit_l16.moby;
    }
    FastVecSub(&(*(VecQuad *)&g_hero.motion.pos[0]), &(*(VecQuad *)&g_hero.motion.pos[0]), &offset);
    FastVecSub(&displacement, &(*(VecQuad *)&g_hero.motion.pos[0]), &previous);
    if (FastVecLength(&displacement) > g_hero.capsule_radius * 1.5f) {
        if (mode == 15) {
            if (displacement.x > 512.0f) displacement.x = 512.0f;
            else if (displacement.x < -512.0f) displacement.x = -512.0f;
            if (displacement.y > 512.0f) displacement.y = 512.0f;
            else if (displacement.y < -512.0f) displacement.y = -512.0f;
            if (displacement.z > 512.0f) displacement.z = 512.0f;
            else if (displacement.z < -512.0f) displacement.z = -512.0f;
            vec_scale_to_length(&displacement, &displacement, g_hero.capsule_radius);
            FastVecAdd(&(*(VecQuad *)&g_hero.motion.pos[0]), &previous, &displacement);
        }
        return -1;
    }
    return 1;
}
