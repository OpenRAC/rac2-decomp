#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "pvars/bomb_glove_shot.h"

extern unsigned char g_bouncing_weapon_index;
extern WeaponRow g_weapon_table_l15[];
extern CollisionHit g_collision_hit_l15;
extern void *g_shot_model_id_l15 MACRO_ADDR;


/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l15(Moby *object)
{
    float delta[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    char previous[16] __attribute__((aligned(16)));
    char temporary[16] __attribute__((aligned(16)));
    HitInfo collision __attribute__((aligned(16)));
    char *position = object->position;
    BombGloveShotVars *state;

    *(VecQuad *)delta = 0;
    state = object->pvars;
    *(VecQuad *)normal = 0;
    delta[2] = PER_SEC(2);
    normal[2] = 1.0f;
    qcopy(previous, position);
    FastVecAdd(position, position, state->velocity);
    gravity_get_up_direction(position, temporary, 0);
    FastVecScale(temporary, temporary, 0.0003055556f);
    part_spawn_random_bubble(object);
    collision.source = object;
    collision.flags = 0x830000;
    if (state->time_left < 0x122)
        collision.flags = 0x830001;
    collision.damage = (&g_weapon_table_l15[g_bouncing_weapon_index])->damage;
    collision.has_push = 1;
    qcopy(&collision, state->velocity);
    vec_set_length_xy(&collision, &collision, 1.0f);
    collision.kind = 2;
    collision.push.f[3] = HIT_PUSH_MARK;
    collision.source_class = (u16)object->oclass;
    collision.push.f[2] = 1.0f;
    collision.strength = 1;
    ++state->flight;
    if (CollLine(previous, position, 0x10, object, &collision)) {
        if (g_collision_hit_l15.moby) {
            if (((char *)g_collision_hit_l15.moby != g_hero.moby && ((Moby *)g_collision_hit_l15.moby)->oclass != MOBY_CLASS_BOMB_GLOVE) || state->time_left < 0x122) {
                if (((Moby *)g_collision_hit_l15.moby)->update != g_shot_model_id_l15 || ((Moby *)g_collision_hit_l15.moby)->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    object->command = 1;
                    qcopy(object->position, &g_collision_hit_l15.point.q);
                    reflect_vector(delta, state->velocity, (g_collision_hit_l15.normal.i));
                    vec_scale_to_length(delta, delta, PER_SEC(2));
                    vec_scale_to_length(normal, (g_collision_hit_l15.normal.i), 1.0f);
                }
            }
        } else if (g_collision_hit_l15.surface > 0) {
            object->command = 1;
            qcopy(position, &g_collision_hit_l15.point.q);
            reflect_vector(delta, state->velocity, (g_collision_hit_l15.normal.i));
            vec_scale_to_length(delta, delta, PER_SEC(2));
            vec_scale_to_length(normal, (g_collision_hit_l15.normal.i), 1.0f);
        }
    } else if (fast_dec_word_timer((s32 *)&state->time_left)) {
        object->command = 1;
        FastVecAdd(delta, delta, state->velocity);
    }
    if ((unsigned char)object->command) {
        effect_slot_free(state->effect_slot);
        if (state->flight < 20)
            part_spawn_big_explosion(object, delta, normal);
        else
            part_spawn_impact_burst_l00(object, delta, normal);
    }
}
