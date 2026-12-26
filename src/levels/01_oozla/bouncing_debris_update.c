#include "common.h"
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

/* The private data of the object, as far as this file uses it. */
typedef struct BouncingDebrisVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} BouncingDebrisVars;

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_l01_model_id __attribute__((sda));
extern CollisionHit g_collision_l01_hit;
extern WeaponRow g_weapon_l01_table[];


/* Moves a bouncing piece of debris through the air. It bounces off surfaces and counts its bounces, then breaks up in a bigger way after 20. */
void bouncing_l01_debris_update(Moby *object) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BouncingDebrisVars *vars = object->pvars;
    char *position = object->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(object);
    frame.packet.source = object;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_l01_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)object->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->unk_14++;
    if (CollLine(&frame.old, position, 0x10, object, &frame.packet)) {
        hit = g_collision_l01_hit.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->timer < 0x122) {
                model = g_collision_l01_hit.moby;
                if (((int)model->update) != g_debris_l01_model_id || model->oclass == 0x336) {
                    object->command = 1;
                    {
                        void *source = &g_collision_l01_hit.point;
                        void *dest = object->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars, &g_collision_l01_hit.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_l01_hit.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_l01_hit.surface > 0) {
                object->command = 1;
                qcopy(position, &g_collision_l01_hit.point);
                reflect_vector(&frame.velocity, vars, &g_collision_l01_hit.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_l01_hit.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        object->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (object->command) {
        effect_slot_free(vars->unk_1C);
        if (vars->unk_14 < 20)
            part_spawn_big_explosion(object, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(object, &frame.velocity, &frame.normal);
    }
}
