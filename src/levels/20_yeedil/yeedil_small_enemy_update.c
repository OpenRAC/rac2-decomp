#include "common.h"
#include "structs/impact.h"
#include "units.h"
#include "pvars/yeedil_small_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"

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
extern void yeedil_small_enemy_init_damage(char *);
extern void moby_enter_state_six(char *);
extern int yeedil_small_enemy_can_attack(Moby *);
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern void moby_advance_frame_counter(char *);

/* Runs the small Yeedil enemy each frame (moby class 4510). It circles the hero, chases, shoots when lined up, and falls over when it is hurt. */
void yeedil_small_enemy_update(Moby *moby) {
    Vec4 point;
    VecQuad matrix[3];
    float length;
    YeedilSmallEnemyVars *st = moby->pvars;
    int hit;

    yeedil_small_enemy_init_damage(moby);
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
            SetDeathBits(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, moby_enter_state_six);
        } else if (hit & 2) moby_set_state(moby, YEEDIL_SMALL_ENEMY_STEPS_BACK, YEEDIL_SMALL_ENEMY_FIGHTS);
        break;
    }
    switch (moby->state) {
    case YEEDIL_SMALL_ENEMY_CHASES: {
        float distance;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 20);
            st->move.max_speed = g_yeedil_small_speed_a * PER_SEC(1);
            st->turn_speed = DEG(60);
        }
        distance = vec_distance_xy(moby->position, g_hero.motion.pos);
        if (distance < g_yeedil_small_near_distance) st->turn_speed = DEG(120);
        else if (g_yeedil_small_far_distance < distance) st->turn_speed = DEG(60);
        if (st->move.blocked_frames == 60) {
            st->move.blocked_frames = 0;
            st->turns_left = (st->turns_left + 1) & 1;
        }
        moby_turn_toward_target_and_step(moby, g_hero.motion.pos, st->turns_left ? st->turn_speed : - st->turn_speed);
        if ((g_level_frame_count_l20 & 15) == (((int)moby >> 8) & 15) && yeedil_small_enemy_can_attack(moby)) {
            st->unk_280 = 1;
            moby_set_state(moby, YEEDIL_SMALL_ENEMY_STEPS_BACK, -1);
        }
        break;
    }
    case YEEDIL_SMALL_ENEMY_STEPS_BACK:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 10);
            st->move.max_speed = g_yeedil_small_speed_b * PER_SEC(1);
        }
        moby_turn_toward_target_and_step(moby, g_hero.motion.pos, 0.0f);
        if (st->move.target_distance < g_yeedil_small_leave_distance) moby_set_state(moby, YEEDIL_SMALL_ENEMY_HITS, -1);
        break;
    case YEEDIL_SMALL_ENEMY_HITS: {
        float distance;
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 4) anim_start_blended(moby, 4, (int)g_yeedil_small_blend_frames, 10);
        }
        distance = moby_get_anim_value(moby);
        if (moby->seq == moby->next_seq && distance >= 9.0f && distance <= 17.0f) {
            float accel = g_yeedil_small_accel_b * PER_SEC_SQ(1);
            float speed = g_yeedil_small_speed_c * PER_SEC(1);
            st->move.braking = accel;
            st->move.max_speed = speed;
            st->move.accel = accel;
            moby_turn_toward_target_l01(moby, g_hero.motion.pos);
        } else {
            moby_start_effect_from_entry(moby, fast_arc_tan(
                g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]));
        }
        {
            float accel = g_yeedil_small_accel_a * PER_SEC_SQ(1);
            float speed = g_yeedil_small_speed_b * PER_SEC(1);
            st->move.braking = accel;
            st->move.max_speed = speed;
            st->move.accel = accel;
        }
        if (moby->seq == moby->next_seq && math_is_value_within_step(moby, 14.0f)) {
            matrix_mul_vec3(&point, &g_yeedil_small_local_vec, moby->rot_rows);
            FastVecAdd(&point, &point, moby->position);
            coll_sweep_from_object(moby, &point, 0.333f, 0x04000001, 2.0f, 1.0f, 0, 1, 0);
        }
        if ((moby->anim_flags & 2) && vec_distance_xy(moby->position, g_hero.motion.pos) > g_yeedil_small_leave_distance) moby_set_state(moby, YEEDIL_SMALL_ENEMY_STEPS_BACK, -1);
        break;
    }
    case YEEDIL_SMALL_ENEMY_IS_THROWN:
        moby->pvars = st->push_velocity;
        cam_moby_update(moby);
        moby->pvars = st;
        coll_sweep_from_object(moby, moby->position, 0.5f, 0x04000000, 5.0f, 1.0f, 0, 1, 0);
        qzero_nc(&point);
        point.f[2] = st->turn_speed * PER_SEC(1);
        euler_rotation_basis(matrix, &point);
        matrix_mul_vec3(st->push_velocity, st->push_velocity, matrix);
        length = vec_length_xy(st->push_velocity);
        if (length < PER_SEC(3)) {
            ApproachValue(&length, 0.0f, PER_SEC_SQ(10));
            if (length <= 0.0f) moby_set_state(moby, YEEDIL_SMALL_ENEMY_LANDS, YEEDIL_SMALL_ENEMY_FIGHTS);
            else vec_set_length_xy(st->push_velocity, st->push_velocity, length);
        }
        if (moby->position[2] < st->reaction.min_height) {
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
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
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 5);
        }
        if (moby->anim_flags & 2) moby_set_state(moby, YEEDIL_SMALL_ENEMY_CHASES, YEEDIL_SMALL_ENEMY_FIGHTS);
        break;
    case 5:
    case 6:
        break;
    }
    moby_advance_frame_counter(moby);
}

extern float g_death_height_l20;
extern int weapon_select_aim_target(char *, int, float, float, void *, int);

/* Sets up the small enemy when it first appears. Each frame it also handles being hit, dying, and remembering the hero position. */
void yeedil_small_enemy_init_damage(char *moby) {
    YeedilSmallEnemyVars *st = ((Moby *)moby)->pvars;
    Vec4 offset_before;
    Vec4 offset_after;

    if (((Moby *)moby)->state == 0) {
        st->reaction.radius = 0.5f;
        st->reaction.state = 5;
        st->reaction.behavior = 2;
        st->reaction.height = 0.6f;
        st->reaction.bounce = 0.15f;
        st->move.arrive_distance = 0.05f;
        st->move.clearance = 0.3f;
        st->move.radius = 0.5f;
        st->move.max_step_up = 0.4f;
        st->move.max_step_down = 2.0f;
        st->move.max_slope = DEG(90);
        st->move.walk_angle = DEG(45);
        {
            float angle = math_random_signed_float_range(18.0f, 22.0f) * DEG(1);
            float speed = g_yeedil_small_speed_b * PER_SEC(1);
            float accel = g_yeedil_small_accel_a * PER_SEC_SQ(1);

            st->move.weave_min_frames = 0x78;
            st->move.weave_max_frames = 0xB4;
            st->move.weave_angle = angle;
            st->move.max_speed = speed;
            st->move.accel = accel;
            st->move.braking = accel;
        }
        st->move.flags |= 0x200;
        st->info.look_range = FloatToInt(8.0f);
        st->info.look_height = FloatToInt(12.0f);
        st->info.unk_09 = 1;
        if (st->info.max_health == 0) {
            st->info.max_health = 3;
            st->info.health = 3.0f;
        }
        ((Moby *)moby)->collision = 0;
        ((Moby *)moby)->flags = (((Moby *)moby)->flags | 0x41) & 0xEFFF;
        moby_set_state(moby, 6, 3);
        if (((Moby *)moby)->next_seq != 0) {
            anim_start_blended(moby, 0, 0, 0);
        }
    }

    st->reaction.min_height = g_death_height_l20;
    if (((Moby *)moby)->state == 6) {
        return;
    }
    if (st->info.morph == 2) {
        ((Moby *)moby)->collision = 0;
        ((Moby *)moby)->flags = (((Moby *)moby)->flags | 0x41) & 0xEFFF;
        moby_set_state(moby, 6, 3);
    }
    st->info.morph = 1;

    if (((Moby *)moby)->state == 7 && st->info.health > 0.0f) {
        Impact *hit = moby_get_hit(moby, 0x10000, 0);
        float damage = moby_update_aim_target_strength(moby, hit);

        ApproachValue(&st->info.health, 0.0f, damage);
        ((Moby *)moby)->hit_slot = 0xFF;
        if (st->info.health <= 0.0f) {
            ((Moby *)moby)->rot[1] = 0.0f;
            ((Moby *)moby)->rot[0] = 0.0f;
            matrix_mul_vec3(&offset_before, st->eye_offset, ((Moby *)moby)->rot_rows);
            euler_rotation_basis(((Moby *)moby)->rot_rows, ((Moby *)moby)->rot);
            matrix_mul_vec3(&offset_after, st->eye_offset, ((Moby *)moby)->rot_rows);
            FastVecSub(&offset_after, &offset_after, &offset_before);
            FastVecSub(((Moby *)moby)->position, ((Moby *)moby)->position, &offset_after);
        }
    } else {
        moby_apply_damage_to_object(moby, &st->reaction.fade.timer, 0);
    }
    weapon_select_aim_target(moby, st->aim_target, 64.0f, 0.0f, 0, 0);

    if (st->aim.found == 0) {

        st->aim.moby = g_hero.moby;
        qcopy(st->aim.position, g_hero.moby->position);
        st->aim.found = 1;
    }
}

extern int g_yeedil_small_group_limit __attribute__((sda));
extern int g_moby_group_count_l20 __attribute__((sda));
extern unsigned short *g_moby_group_lists_l20[];
extern Moby *g_moby_pool_start_l20;

/* Returns 0 when g_yeedil_small_group_limit or more other objects of this object's group (the
   0x7FFF-masked id list at g_moby_group_lists_l20[obj[0x21]]) are busy (state +0x280) or are
   closer to g_hero_position than it; 1 otherwise.  The loop is the group-iteration form used
   by group_sync_counter. */
/* Decides whether this enemy may start attacking. It says no if too many others in its group are already attacking or are closer to the hero. */
int yeedil_small_enemy_can_attack(Moby *moby) {
    float hero_distance;
    int closer = 0;
    int busy = 0;
    unsigned short *id_list;
    Moby *other;

    hero_distance = vec_distance_xy(moby->position, g_hero.motion.pos);
    for (id_list = g_moby_group_lists_l20[moby->group];
         moby->group != 0xFF && moby->group <= g_moby_group_count_l20 && id_list != 0 &&
         ((id_list != 0 && (short)id_list[-1] >= 0) || id_list == g_moby_group_lists_l20[moby->group]);
         id_list++) {
        other = &g_moby_pool_start_l20[*id_list & 0x7FFF];
        if (other == 0)
            break;
        if (other != moby && other->state != 6) {
            if (*(int *)(other->pvars + 0x280) != 0)
                busy++;
            if (busy >= g_yeedil_small_group_limit)
                return 0;
            if (hero_distance > vec_distance_xy(other->position, g_hero.motion.pos))
                closer++;
            if (closer >= g_yeedil_small_group_limit)
                return 0;
        }
    }
    return 1;
}
