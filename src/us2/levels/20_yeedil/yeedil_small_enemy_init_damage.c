#include "common.h"
#include "structs/impact.h"
#include "units.h"
#include "pvars/yeedil_small_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/particles.h"

/* yeedil_small_enemy_init_damage_us2, the USA v2.00 copy of yeedil_small_enemy_init_damage: the same C, where the arm
   for reaching zero clears st + 0x280 and calls SetDeathBits_us2 and part_queue_moby_for_glow
   instead of moving the object, and also sets obj + 0xA8 only there. */
extern float g_yeedil_small_speed_b __attribute__((sda));
extern float g_yeedil_small_accel_a __attribute__((sda));
extern float g_death_height_l20;
extern void SetDeathBits_us2(char *, int, int);
extern void moby_enter_state_six(char *);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);

/* Sets up the small Yeedil enemy on its first frame, then handles its hits, damage and death each frame (USA v2.00). */
void yeedil_small_enemy_init_damage_us2(Moby *moby) {
    YeedilSmallEnemyVars *st = moby->pvars;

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
        if (st->info.health <= 0.0f) {
            st->unk_280 = 0;
            SetDeathBits_us2(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, moby_enter_state_six);
            moby->hit_slot = MOBY_NO_HIT;
        }
    } else {
        moby_apply_damage_to_object(moby, &st->reaction.fade.timer, 0);
    }
    weapon_select_aim_target(moby, st->aim_target, 0, 0, 64.0f, 0.0f);

    if (st->aim.found == 0) {

        st->aim.moby = g_hero.moby;
        qcopy(st->aim.position, g_hero.moby->position);
        st->aim.found = 1;
    }
}
