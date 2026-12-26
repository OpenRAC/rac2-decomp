#include "include_asm.h"

#include "common.h"
#include "pvars/yeedil_small_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern float g_yeedil_small_speed_b __attribute__((sda));
extern float g_yeedil_small_accel_a __attribute__((sda));
extern Vec4 g_yeedil_small_local_vec SDATA(D_L20_001B2010);
extern void yeedil_small_enemy_init_damage(char *), DeleteMoby(char *);
extern void moby_enter_state_six(char *), moby_set_state(char *, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern void matrix_mul_vec3(void *, void *, void *), FastVecAdd(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern s32 cam_moby_update(char *);
extern void vec_set_length_xy(void *, void *, float);
extern f32 ApproachValue(void *, float, float);
extern float g_level_shared_float;
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern char *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength_pal(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);

/* Sets up the small enemy when it first appears. Each frame it also handles being hit, dying, and remembering the hero position. */
void yeedil_small_enemy_init_damage_pal(Moby *moby) {
    YeedilSmallEnemyVars *st = moby->pvars;
    Vec4 offset_before;
    Vec4 offset_after;

    if (moby->state == 0) {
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
        st->move.max_slope = 1.57079649f;
        st->move.walk_angle = 0.785398245f;
        {
            float angle = math_random_signed_float_range(18.0f, 22.0f) * 0.0174532942f;
            float speed = g_yeedil_small_speed_b * 0.020000001f;
            float accel = g_yeedil_small_accel_a * 0.00040000002f;

            st->move.weave_min_frames = 0x64;
            st->move.weave_max_frames = 0x96;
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
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 6, 3);
        if (moby->next_seq != 0) {
            anim_start_blended_pal(moby, 0, 0, 0);
        }
    }

    st->reaction.min_height = g_level_shared_float;
    if (moby->state == 6) {
        return;
    }
    if (st->info.morph == 2) {
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 6, 3);
    }
    st->info.morph = 1;

    if (moby->state == 7 && st->info.health > 0.0f) {
        char *hit = moby_get_hit(moby, 0x10000, 0);
        float damage = moby_update_aim_target_strength_pal(moby, hit);

        ApproachValue(&st->info.health, 0.0f, damage);
        moby->hit_slot = MOBY_NO_HIT;
        if (st->info.health <= 0.0f) {
            moby->rot[1] = 0.0f;
            moby->rot[0] = 0.0f;
            matrix_mul_vec3(&offset_before, st->eye_offset, moby->rot_rows);
            euler_rotation_basis(moby->rot_rows, moby->rot);
            matrix_mul_vec3(&offset_after, st->eye_offset, moby->rot_rows);
            FastVecSub(&offset_after, &offset_after, &offset_before);
            FastVecSub(moby->position, moby->position, &offset_after);
        }
    } else {
        moby_apply_damage_to_object_pal(moby, &st->reaction.fade.timer, 0);
    }
    weapon_select_aim_target(moby, st->aim_target, 0, 0, 64.0f, 0.0f);

    if (st->aim.found == 0) {
        Hero *hero = &g_hero;

        st->aim.moby = hero->moby;
        qcopy(st->aim.position, hero->moby->position);
        st->aim.found = 1;
    }
}
