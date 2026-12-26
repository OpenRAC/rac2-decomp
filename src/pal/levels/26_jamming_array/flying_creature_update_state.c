#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
/* flying_creature_update_state_pal, the PAL copy of flying_creature_update_state: the same C, where the two tuning
   words are read as ints and scaled to 50 Hz before they go to the halfwords at 0x1E2 and 0x1E4. */
#include "structs/moby.h"
#include "pvars/flying_creature.h"


extern float g_flying_creature_turn_degrees __attribute__((sda));
extern int g_flying_creature_value_a __attribute__((sda));
extern int g_flying_creature_value_b;
extern float g_hero_l26_origin[4];
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_l26_set_group_alert_flag(void *);
extern int weapon_select_aim_target(void *, int, void *, int, float, float);

int flying_creature_update_state_pal(Moby *object) {
    FlyingCreatureVars *private = object->pvars;
    float height;
    float turn;
    if (object->state == 0) {
        private->reaction.behavior = 3;
        private->reaction.radius = 1.0f;
        ((char *)private)[0x60] = 7;
        private->reaction.height = 0.8f;
        private->reaction.bounce = 0.15f;
        height = gravity_get_center_distance(object->position) - 1.5f;
        turn = g_flying_creature_turn_degrees;
        private->move.radius = 1.0f;
        turn *= DEG(1);
        private->reaction.min_height = height;
        private->move.clearance = 0.5f;
        {
            int flip = math_random_int_below(2);
            float angle = turn;
            if (flip) angle = -angle;
            *(float *)((char *)((u8 *)private) + 0x1DC) = angle;
        }
        *(unsigned short *)((char *)((u8 *)private) + 0x1E2) = ((s32)(g_flying_creature_value_a) * 5 + 2) / 6;
        private->move.weave_max_frames = PAL_FRAMES(g_flying_creature_value_b);
        ((char *)private)[0x2E] = 1;
        object->flags |= MOBY_OWN_MATRIX;
        if (private->info.health == 0.0f) {
            private->info.max_health = 3;
            private->info.health = 3.0f;
        }
        enemy_spawn_child_parts((char *)object, (char **)private->wobble_270, 0, 2);
        moby_set_state(object, 1, 0);
        if (object->next_seq) anim_start_blended_pal(object, 0, 0, 0);
    }
    if (object->in_view && fast_vec_dist(object->position, g_hero_l26_origin) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (moby_apply_damage_to_object(object, &private->reaction, 0)) moby_l26_set_group_alert_flag(object);
    private->attack_state = weapon_select_aim_target(object, private->unk_210, 0, 0, 16.0f, 0.0f);
    matrix_from_basis_rows(private->plane_out, object->rot_rows);
    gravity_get_up_direction(object->position, &private->pad_240[32], 0);
    if ((unsigned char)((char *)private)[0x2E] == 2) {
        group_destroy_attached_parts((char *)object, private->wobble_270);
        return 1;
    }
    return 0;
}
