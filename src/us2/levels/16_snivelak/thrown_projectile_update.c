#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ThrownL08ProjectileUpdateVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} ThrownL08ProjectileUpdateVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BouncingL08ProjectileUpdateVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} BouncingL08ProjectileUpdateVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
typedef struct { char pad[0x70]; float material; char tail[0x6C]; } Material;
extern unsigned char g_item_slot_to_record[];
extern int g_thrown_l08_ignored_update_func __attribute__((sda));
extern int g_thrown_l08_ripple_patches __attribute__((sda)), g_thrown_l08_ripple_patch_count __attribute__((sda));
extern Collision g_thrown_l08_coll_result;
extern Material g_thrown_l08_weapon_table[];
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern void ref_L08_0039DBE8_06(void *);
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int GetCollHitMaterial(void);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern void vec_clear_128(void *);
extern char *moby_spawn_scaled_effect(void *, float);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern void *part_spawn_water_drop(void *, void *, int, int);
extern void reflect_vector(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int fast_dec_word_timer(char *);
extern void table_clear_entry_flag(int);
extern void ref_L08_0039DBE8_05(void *, void *, void *);
extern void FastVecAdd(char *, char *, char *);
extern u8 g_font_print_data[];
extern u8 g_screen_update_index;
extern u8 *g_moby_array __attribute__((sda));
extern u8 *g_moby_array_end __attribute__((sda));
extern u8 *g_moby_array __attribute__((sda));
extern u32 g_moby_l08_group_lists[];
extern float FastCos(float);
extern float FastSin(float);
extern Material g_bouncing_l08_weapon_table[];
extern Collision g_bouncing_l08_coll_result;

/* Thrown projectile (USA v2.00): flies along its arc, collides with the world and the hero, and
   explodes at the end of its lifetime. */
void thrown_l08_projectile_update_us2(Moby *moby) {
    struct {
        Vec old, velocity, normal;
        struct {
            Vec vector;
            char *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
        Vec position, spread;
    } frame;
    ThrownL08ProjectileUpdateVars *vars = moby->pvars;
    char *position = moby->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, vars, position);
    part_steer_effect_direction(vars->unk_1C, vars, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(vars, vars);
    vec_add_object_direction_scaled(position, vars, 0.0030555557f);
    ref_L08_0039DBE8_06(moby);
    frame.packet.moby = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material =
        ((Material *)((u32)g_thrown_l08_weapon_table + g_item_slot_to_record[12] * sizeof(Material)))->material;
    qcopy(&frame.packet.vector, vars);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.kind = 2;
    frame.packet.class_id = (u16)moby->oclass;
    frame.packet.active = 1;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->unk_08 < 0.0f) {
            char *effect;
            Vec *spread;
            RippleDisturb(g_thrown_l08_ripple_patches, g_thrown_l08_ripple_patch_count, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.025000002f;
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_thrown_l08_coll_result.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, 0.050000004f);
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(0.050000004f, 0.10833334f);
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the collision record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Collision *collision = &g_thrown_l08_coll_result;
            char *hit, *model;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == 0xC0) && vars->timer > 0x121)
                    goto finish;
                reread = &g_thrown_l08_coll_result;
                model = reread->hit;
                if (*(int *)(model + 0x64) == g_thrown_l08_ignored_update_func && *(short *)(model + 0xAA) != 0x336)
                    goto finish;
                moby->unk_BC = 1;
                qcopy(moby->position, &reread->point);
                reflect_vector(&frame.velocity, vars, &reread->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
            } else {
                if (collision->count < 1)
                    goto finish;
                moby->unk_BC = 1;
                qcopy(moby->position, &collision->point);
                reflect_vector(&frame.velocity, vars, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        moby->unk_BC = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
finish:
    if (moby->unk_BC) {
        table_clear_entry_flag(vars->unk_1C);
        ref_L08_0039DBE8_05(moby, &frame.velocity, &frame.normal);
    }
}


extern unsigned char g_bouncing_weapon_index;
extern int g_bouncing_l08_ignored_update_func __attribute__((sda));
extern void ref_L08_0039E000_03(void *);
extern void ref_L08_0039E000_04(void *, void *, void *);
extern void ref_L08_0039E000_05(void *, void *, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecScale(void *, void *, float);

/* Bouncing projectile (USA v2.00): bounces off surfaces, losing speed each time, and explodes
   when it hits the hero or runs out of lifetime. */
void bouncing_l08_projectile_update_us2(Moby *moby) {
    struct {
        Vec velocity, normal, old, surface;
        struct {
            Vec vector;
            char *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
    } frame;
    BouncingL08ProjectileUpdateVars *vars = moby->pvars;
    char *position = moby->position;
    char *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    ref_L08_0039E000_03(moby);
    frame.packet.moby = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material = (g_bouncing_weapon_index + g_bouncing_l08_weapon_table)->material;
    qcopy(&frame.packet.vector, vars);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.kind = 2;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.class_id = (u16)moby->oclass;
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.active = 1;
    (vars->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        collision = &g_bouncing_l08_coll_result;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == 0xC0) && vars->timer >= 0x122)
                goto finish;
            reread = &g_bouncing_l08_coll_result;
            model = reread->hit;
            if (*(int *)(model + 0x64) == g_bouncing_l08_ignored_update_func && *(short *)(model + 0xAA) != 0x336)
                goto finish;
            moby->unk_BC = 1;
            {
                void *source = &reread->point;
                void *dest = moby->position;
                qcopy(dest, source);
            }
            reflect_vector(&frame.velocity, vars, &reread->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
        } else {
            collision = &g_bouncing_l08_coll_result;
            if (collision->count <= 0)
                goto finish;
            moby->unk_BC = 1;
            qcopy(position, &collision->point);
            reflect_vector(&frame.velocity, vars, &collision->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        moby->unk_BC = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
finish:
    if (moby->unk_BC) {
        table_clear_entry_flag(vars->unk_1C);
        if (vars->unk_14 < 20)
            ref_L08_0039E000_04(moby, &frame.velocity, &frame.normal);
        else
            ref_L08_0039E000_05(moby, &frame.velocity, &frame.normal);
    }
}


