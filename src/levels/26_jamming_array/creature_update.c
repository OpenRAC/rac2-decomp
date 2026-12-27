#include "common.h"
#include "units.h"
#include "pvars/flying_creature.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"

typedef struct { int action[4]; } ActionChoices;
extern int g_spherical_world_l26;
extern ActionChoices g_creature_action_choices;
extern float g_creature_float_threshold __attribute__((sda));
extern int flying_creature_update_state(unsigned char *);
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);
extern float coll_sample_height_at_position(unsigned char *, void *, void *);
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern void creature_tick_timers(void *);

/* Per-frame update for the moby of class 3214: a creature that picks between idle, walking and
   attack animations, and blows up in a burst of effects when it dies. */
void creature_update(Moby *object) {
    /* Mutually exclusive uses of the same 16-byte retail workspace. */
    union { ActionChoices choices; Vec4 position; } workspace;
    Vec4 seed;
    Vec4 velocity;
    FlyingCreatureVars *private;
    unsigned long flags;
    float time;
    int next;
    int i;
    if (!g_spherical_world_l26) return;
    private = object->pvars;
    if (flying_creature_update_state(object)) { DeleteMoby(object); return; }
    switch (object->behavior) {
    case FLYING_CREATURE_IS_CALM:
        if (private->attack_state == 1) {
            if (object->state == FLYING_CREATURE_SLEEPS) moby_set_state(object, FLYING_CREATURE_WAKES, FLYING_CREATURE_FIGHTS);
            else moby_set_state(object, FLYING_CREATURE_CHASES, FLYING_CREATURE_FIGHTS);
        } else if (private->was_hit) {
            moby_set_state(object, FLYING_CREATURE_HOVERS_ALERT, FLYING_CREATURE_IS_ALERT);
            private->was_hit = 0;
            if (private->idle_delay < 300)
                private->idle_delay = math_random_int_range(480, 600);
        }
        break;
    case FLYING_CREATURE_IS_ALERT:
        if (private->attack_state == 1)
            moby_set_state(object, FLYING_CREATURE_CHASES, FLYING_CREATURE_FIGHTS);
        else if (private->idle_delay == 0 && (object->anim_flags & MOBY_ANIM_ENDED))
            moby_set_state(object, FLYING_CREATURE_HOVERS, FLYING_CREATURE_IS_CALM);
        break;
    case FLYING_CREATURE_FIGHTS:
        if (private->attack_state != 1 && object->state != FLYING_CREATURE_HITS) {
            moby_set_state(object, FLYING_CREATURE_HOVERS_ALERT, FLYING_CREATURE_IS_ALERT);
            private->idle_delay = math_random_int_range(580, 600);
        }
        break;
    case FLYING_CREATURE_WAS_HIT:
        flags = moby_dispatch_action_by_kind(object, &private->reaction.fade.timer);
        if (((flags & 1UL) == 1UL) || private->info.health <= 0.0f) {
            group_destroy_attached_parts(object, private->wobble_270);
            SetDeathBits(object, 0, 3);
            seed.q = 0;
            seed.f[2] = 1.0f;
            matrix_mul_vec3(&workspace.position, &seed, object->rot_rows);
            FastVecAdd(&workspace.position, &workspace.position, object->position);
            PlayMobySound(13, 0, object);
            SpawnExplosion(&workspace.position, 0.8f, 0, 25, 20, 20, 20, 45, 0, 0, 1, 0, 0, 20.0f);
            mat_get_euler_angles(object->rot_rows, object->rot);
            vec_scale_to_length(&velocity, private->reaction.velocity, PER_SEC(5));
            part_spawn_masked_debris(object, 0x3F8, velocity.f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
            DeleteMoby(object);
            return;
        }
        if (((flags & 2UL) == 2UL) || (unsigned char)private->reaction.phase > 1) {
            moby_set_state(object, FLYING_CREATURE_HITS, FLYING_CREATURE_FIGHTS);
            private->idle_delay = math_random_int_range(580, 600);
        }
        break;
    }
    switch (object->state) {
    case FLYING_CREATURE_HOVERS:
        if (flag_set_first_pending(object) && object->next_seq != 2)
            anim_start_blended(object, 2, 0, 20);
        break;
    case FLYING_CREATURE_HOVERS_ALERT:
        workspace.choices = g_creature_action_choices;
        if (flag_set_first_pending(object) && object->next_seq != workspace.choices.action[math_random_int_below(4)])
            anim_start_blended(object, workspace.choices.action[math_random_int_below(4)], 0, 20);
        moby_check_target_point_from_offset(object, g_hero.motion.pos);
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            next = workspace.choices.action[math_random_int_below(4)];
            if (next == object->next_seq) next = (next + math_random_int_below(3)) % 4;
            if (object->next_seq != next) anim_start_blended(object, next, 0, 20);
        }
        break;
    case FLYING_CREATURE_WAKES:
        if (flag_set_first_pending(object) && object->next_seq != 4)
            anim_start_blended(object, 4, 0, 10);
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, FLYING_CREATURE_CHASES, -1);
        break;
    case FLYING_CREATURE_CHASES:
        if (flag_set_first_pending(object) && object->next_seq != 8)
            anim_start_blended(object, 8, 0, 20);
        moby_aim_at_target_offset(object, private->aim.position);
        if ((private->move.target_distance < g_creature_float_threshold) &&
            (math_fabs(coll_sample_height_at_position(object, private->aim.position, private->plane_out)) < DEG(10)))
            moby_set_state(object, FLYING_CREATURE_HITS, -1);
        break;
    case FLYING_CREATURE_HITS:
        if (flag_set_first_pending(object) && object->next_seq != 9)
            anim_start_blended(object, 9, 8, 20);
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, FLYING_CREATURE_CHASES, -1);
        time = moby_get_anim_value(object);
        if (object->seq == object->next_seq && time >= 18.0f && time <= 24.0f) {
            for (i = 0; i < 2; i++)
                coll_sweep_from_object(object, *(char **)((char *)private + 0x270 + i * 4) + 0x10, 0.333f, 0x4000001, (float)(unsigned char)private->info.damage, 1.0f, 0, 1, 0);
        }
        break;
    }
    creature_tick_timers(object);
    return;
}
