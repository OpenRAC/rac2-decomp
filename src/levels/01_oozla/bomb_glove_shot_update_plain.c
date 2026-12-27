#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "pvars/bomb_glove_shot.h"

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_model_id_l01 __attribute__((sda));
extern CollisionHit g_collision_hit_l01;
extern WeaponRow g_weapon_table_l01[];


/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l01(Moby *object) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BombGloveShotVars *vars = object->pvars;
    char *position = object->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars->velocity);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(object);
    frame.packet.source = object;
    frame.packet.flags = 0x830000;
    if (vars->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l01[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)object->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->flight++;
    if (CollLine(&frame.old, position, 0x10, object, &frame.packet)) {
        hit = g_collision_hit_l01.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left < 0x122) {
                model = g_collision_hit_l01.moby;
                if (((int)model->update) != g_debris_model_id_l01 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    object->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l01.point;
                        void *dest = object->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l01.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l01.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l01.surface > 0) {
                object->command = 1;
                qcopy(position, &g_collision_hit_l01.point);
                reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l01.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l01.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        object->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (object->command) {
        effect_slot_free(vars->effect_slot);
        if (vars->flight < 20)
            part_spawn_big_explosion(object, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(object, &frame.velocity, &frame.normal);
    }
}
