#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/orbiting_moby.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/math.h"
#include "pvars/flying_creature.h"
#include "game/particles.h"

extern u16 *g_moby_group_lists_l26[];

/* The walk below reads the group count and one word through $gp; the group table of id lists is
   absolute, and the entity base (g_entity_base above, through $gp) is the bare `lui`/`lw` pair
   here, a second name sized over 8 bytes with `sda` in this -G8 unit. */
extern int g_moby_group_count_l26 __attribute__((sda));

extern Moby *D_L26_001B1C1C_1[3] __attribute__((sda));

extern char g_trail_ribbon_template[];

extern int g_trail_effect_word_a __attribute__((sda));

extern int g_trail_effect_word_b;

/* For every entity of the object's group, hands six slots of its private state (+0x80 and +0x100,
   the words at +0x190 and +0x194 and the float at +0x198) to the resident effect scheduler,
   together with the level's float template g_trail_ribbon_template and the two words g_trail_effect_word_a and
   g_trail_effect_word_b. */
void part_submit_group_trail_effects(Moby *object) {
    u16 *groupIds;
    Moby *entity;
    OrbitingMobyVars *state;

    for (groupIds = g_moby_group_lists_l26[object->group];
         object->group != 0xFF && object->group <= g_moby_group_count_l26 && groupIds != 0 &&
         ((groupIds != 0 && (short)groupIds[-1] >= 0) || groupIds == g_moby_group_lists_l26[object->group]);
         groupIds++) {
        entity = &D_L26_001B1C1C_1[0][*groupIds & 0x7FFF];
        if (entity == 0)
            break;
        state = entity->pvars;
        part_draw_trail_ribbon(g_trail_ribbon_template, 6, state->trail_pos[0], state->trail_rot[0], state->trail_index,
                      state->count, g_trail_effect_word_a, g_trail_effect_word_b, state->phase);
    }
}

/* Walks the record's live list and flags every entry whose id matches. */
/* flying_creature_update_state: while object[0x20] is 0 it seeds the private state (constants, the
   gravity_get_center_distance sample of the position minus 1.5, and g_flying_creature_turn_degrees degrees as radians with a
   random sign); then, when fast_vec_dist(position, g_camera_eye_l26) is below 24, it calls
   moby_update_ground_check and sets object[0x6F] to 0x16, runs its per-frame helpers and returns 1 once the
   private byte +0x2E is 2. */
extern float g_flying_creature_turn_degrees __attribute__((sda));
extern unsigned short g_flying_creature_value_a __attribute__((sda));
extern unsigned short g_flying_creature_value_b;
extern CameraSystem g_camera_l26;
extern int weapon_select_aim_target(void *, int, float, float, void *, int);

/* Sets up a flying creature on its first frame. Each frame after that it reacts to the hero being
   close, updates its movement and returns 1 once it is finished and should be removed. */
int flying_creature_update_state(Moby *object) {
    FlyingCreatureVars *private = object->pvars;
    float height;
    float turn;
    if (object->state == 0) {
        private->reaction.behavior = FLYING_CREATURE_WAS_HIT;
        private->reaction.radius = 1.0f;
        private->reaction.state = 7;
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
            *(float *)((char *)(private) + 0x1DC) = angle;
        }
        *(unsigned short *)((char *)(private) + 0x1E2) = g_flying_creature_value_a;
        private->move.weave_max_frames = g_flying_creature_value_b;
        private->info.morph = 1;
        object->flags |= MOBY_OWN_MATRIX;
        if (private->info.health == 0.0f) {
            private->info.max_health = 3;
            private->info.health = 3.0f;
        }
        enemy_spawn_child_parts(object, private->wobble_270, 0, 2);
        moby_set_state(object, FLYING_CREATURE_SLEEPS, FLYING_CREATURE_IS_CALM);
        if (object->next_seq) anim_start_blended(object, 0, 0, 0);
    }
    if (object->in_view && fast_vec_dist(object->position, g_camera_l26.pos) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (moby_apply_damage_to_object(object, &private->reaction, 0)) moby_set_group_alert_flag_l26(object);
    private->attack_state = weapon_select_aim_target(object, private->unk_210, 16.0f, 0.0f, 0, 0);
    matrix_from_basis_rows(private->plane_out, object->rot_rows);
    gravity_get_up_direction(object->position, &private->pad_240[32], 0);
    if ((unsigned char)private->info.morph == 2) {
        group_destroy_attached_parts(object, private->wobble_270);
        return 1;
    }
    return 0;
}
