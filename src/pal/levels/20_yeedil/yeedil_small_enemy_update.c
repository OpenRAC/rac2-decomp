#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"

#include "pvars/yeedil_small_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_current_game_mode_l20, g_level_frame_count_l20;
extern int g_level_progress_stage_l20[];
extern float g_yeedil_small_speed_a __attribute__((sda));
extern float g_yeedil_small_speed_b __attribute__((sda));
extern float g_yeedil_small_accel_a __attribute__((sda));
extern float g_yeedil_small_near_distance __attribute__((sda));
extern float g_yeedil_small_leave_distance __attribute__((sda));
extern float g_yeedil_small_blend_frames __attribute__((sda));
extern float g_yeedil_small_speed_c __attribute__((sda));
extern float g_yeedil_small_accel_b __attribute__((sda));
extern float g_yeedil_small_far_distance;
extern Vec4 g_yeedil_small_local_vec SDATA(D_L20_001B2010);
extern void yeedil_small_enemy_init_damage_pal(char *);
extern void SetDeathBits_pal(char *, int, int);
extern void moby_enter_state_six(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern int moby_turn_toward_target_and_step_pal(char *, void *, float);
extern int yeedil_small_enemy_can_attack(char *);
extern int moby_turn_toward_target_l01_pal(char *, void *);
extern int math_is_value_within_step_pal(char *, float);
extern int coll_sweep_from_object(void *, void *, int, int, float, float, float, int, int);
extern s32 cam_moby_update_pal(char *);
extern void moby_advance_frame_counter(char *);

/* Runs the small Yeedil enemy each frame (moby class 4510). It circles the hero, chases, shoots when lined up, and falls over when it is hurt. (PAL: 50 Hz timings) */
void yeedil_small_enemy_update_pal(Moby *moby) {
    Vec4 point;
    VecQuad matrix[3];
    float length;
    YeedilSmallEnemyVars *st = moby->pvars;
    int hit;

    yeedil_small_enemy_init_damage_pal(moby);
    if (g_current_game_mode_l20 == 2) {
        if (g_level_progress_stage_l20[0] >= 5) DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
        break;
    case YEEDIL_SMALL_ENEMY_FIGHTS:
        if (flag_set_second_pending(moby)) st->turns_left = math_random_int_below(2);
        break;
    case YEEDIL_SMALL_ENEMY_WAS_HIT:
        hit = moby_dispatch_action_by_kind(moby, &st->reaction.fade.timer);
        if (hit & 1) {
            st->unk_280 = 0;
            SetDeathBits_pal(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, moby_enter_state_six);
        } else if (hit & 2) moby_set_state(moby, YEEDIL_SMALL_ENEMY_STEPS_BACK, YEEDIL_SMALL_ENEMY_FIGHTS);
        break;
    }
    switch (moby->state) {
    case YEEDIL_SMALL_ENEMY_CHASES: {
        float distance;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 17);
            st->move.max_speed = g_yeedil_small_speed_a * PAL_SPEED(PER_SEC(1));
            st->turn_speed = DEG(60);
        }
        distance = vec_distance_xy(moby->position, g_hero.motion.pos);
        if (distance < g_yeedil_small_near_distance) st->turn_speed = DEG(120);
        else if (g_yeedil_small_far_distance < distance) st->turn_speed = DEG(60);
        if (st->move.blocked_frames == 50) {
            st->move.blocked_frames = 0;
            st->turns_left = (st->turns_left + 1) & 1;
        }
        moby_turn_toward_target_and_step_pal(moby, g_hero.motion.pos, st->turns_left ? st->turn_speed : - st->turn_speed);
        if ((g_level_frame_count_l20 & 15) == (((int)moby >> 8) & 15) && yeedil_small_enemy_can_attack(moby)) {
            st->unk_280 = 1;
            moby_set_state(moby, YEEDIL_SMALL_ENEMY_STEPS_BACK, -1);
        }
        break;
    }
    case YEEDIL_SMALL_ENEMY_STEPS_BACK:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 8);
            st->move.max_speed = g_yeedil_small_speed_b * PAL_SPEED(PER_SEC(1));
        }
        moby_turn_toward_target_and_step_pal(moby, g_hero.motion.pos, 0.0f);
        if (st->move.target_distance < g_yeedil_small_leave_distance) moby_set_state(moby, YEEDIL_SMALL_ENEMY_HITS, -1);
        break;
    case YEEDIL_SMALL_ENEMY_HITS: {
        float distance;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, (int)g_yeedil_small_blend_frames, 8);
        }
        distance = moby_get_anim_value(moby);
        if (moby->seq == moby->next_seq && distance >= 9.0f && distance <= 17.0f) {
            float accel = g_yeedil_small_accel_b * PAL_ACCEL(PER_SEC_SQ(1));
            float speed = g_yeedil_small_speed_c * PAL_SPEED(PER_SEC(1));
            st->move.braking = accel;
            st->move.max_speed = speed;
            st->move.accel = accel;
            moby_turn_toward_target_l01_pal(moby, g_hero.motion.pos);
        } else {
            moby_start_effect_from_entry(moby, fast_arc_tan(
                g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]));
        }
        {
            float accel = g_yeedil_small_accel_a * PAL_ACCEL(PER_SEC_SQ(1));
            float speed = g_yeedil_small_speed_b * PAL_SPEED(PER_SEC(1));
            st->move.braking = accel;
            st->move.max_speed = speed;
            st->move.accel = accel;
        }
        if (moby->seq == moby->next_seq && math_is_value_within_step_pal(moby, 14.0f)) {
            matrix_mul_vec3(&point, &g_yeedil_small_local_vec, moby->rot_rows);
            FastVecAdd(&point, &point, moby->position);
            coll_sweep_from_object(moby, &point, 0x04000001, 0, 0.333f, 2.0f, 1.0f, 1, 0);
        }
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && vec_distance_xy(moby->position, g_hero.motion.pos) > g_yeedil_small_leave_distance) moby_set_state(moby, YEEDIL_SMALL_ENEMY_STEPS_BACK, -1);
        break;
    }
    case YEEDIL_SMALL_ENEMY_IS_THROWN:
        moby->pvars = st->push_velocity;
        cam_moby_update_pal(moby);
        moby->pvars = st;
        coll_sweep_from_object(moby, moby->position, 0x04000000, 0, 0.5f, 5.0f, 1.0f, 1, 0);
        qzero_nc(&point);
        point.f[2] = st->turn_speed * 0.019867549f;
        euler_rotation_basis(matrix, &point);
        matrix_mul_vec3(st->push_velocity, st->push_velocity, matrix);
        length = vec_length_xy(st->push_velocity);
        if (length < 0.060000002f) {
            ApproachValue(&length, 0.0f, PAL_ACCEL(PER_SEC_SQ(10)));
            if (length <= 0.0f) moby_set_state(moby, YEEDIL_SMALL_ENEMY_LANDS, YEEDIL_SMALL_ENEMY_FIGHTS);
            else vec_set_length_xy(st->push_velocity, st->push_velocity, length);
        }
        if (moby->position[2] < st->reaction.min_height) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state(moby, 6, -1);
        }
        break;
    case YEEDIL_SMALL_ENEMY_LANDS:
        if (flag_set_first_pending(moby)) {
            MobyClass *data = moby->pclass;
            int flags = data->collision;
            moby->ray_collision = 2;
            moby->collision = flags;
            moby->flags = data->flags | 0x1000;
            matrix_mul_vec3(&point, st->eye_offset, moby->rot_rows);
            FastVecAdd(moby->position, &point, moby->position);
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            qzero(moby->rot);
            moby->rot[2] = fast_arc_tan(
                g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]);
            if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 4);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) moby_set_state(moby, YEEDIL_SMALL_ENEMY_CHASES, YEEDIL_SMALL_ENEMY_FIGHTS);
        break;
    case 5:
    case 6:
        break;
    }
    moby_advance_frame_counter(moby);
}
