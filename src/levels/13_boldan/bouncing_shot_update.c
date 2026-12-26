#include "include_asm.h"
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BouncingShotVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} BouncingShotVars;

typedef struct { char pad[0x18]; char *hit; int count; Vec4 point; char gap[0x10]; Vec4 normal; } Collision;
extern unsigned char g_bouncing_weapon_index;
/* Keep the model load as one macro instruction, as in retail. */
extern int g_shot_l13_model_id __attribute__((sda));
extern Collision g_collision_l13_result;
extern WeaponRow g_weapon_l13_table[];
extern void FastVecAdd(char *, char *, char *);
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecScale(void *, void *, float);
extern void part_spawn_random_bubble(void *);
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void reflect_vector(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int fast_dec_word_timer(char *);
extern void table_clear_entry_flag(int);
extern void part_spawn_big_explosion(void *, void *, void *);
extern void part_l00_spawn_impact_burst(void *, void *, void *);

/* Moves a bouncing shot, checks what it hits, and on impact starts a bounce or a bigger burst after enough hits. */
void bouncing_l13_shot_update(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BouncingShotVars *ctx = obj->pvars;
    char *position = obj->position;
    char *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_l13_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    (ctx->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        collision = &g_collision_l13_result;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit != g_hero.moby && *(short *)(hit + 0xAA) != 0xC0) || ctx->timer < 0x122) {
                reread = &g_collision_l13_result;
                model = reread->hit;
                if (*(int *)(model + 0x64) != g_shot_l13_model_id || *(short *)(model + 0xAA) == 0x336) {
                    obj->command = 1;
                    {
                        void *source = &reread->point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx, &reread->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                }
            }
        } else {
            collision = &g_collision_l13_result;
            if (collision->count > 0) {
                obj->command = 1;
                qcopy(position, &collision->point);
                reflect_vector(&frame.velocity, ctx, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
    if (obj->command) {
        table_clear_entry_flag(ctx->unk_1C);
        if (ctx->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(obj, &frame.velocity, &frame.normal);
    }
}
