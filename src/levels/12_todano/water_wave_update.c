#include "include_asm.h"
#include "common.h"
#include "pvars/water_wave.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FallingSparkVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} FallingSparkVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ThrownShardVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} ThrownShardVars;

typedef struct { float rows[4][4]; } TodanoMatrix;
extern TodanoMatrix g_water_wave_matrix __attribute__((sda));
/* The initialization uses GP addressing; updates use absolute field addresses. */
extern TodanoMatrix matrixGP SDATA(D_L12_001AEE40);
extern int g_water_wave_state_id __attribute__((sda));
extern int g_frame_l12_counter[] __attribute__((sda));
extern float g_water_wave_position[4] __attribute__((aligned(16), sda));
extern float g_water_wave_speed_min SDATA(D_L12_001AEF4C);
extern float g_water_wave_speed_max SDATA(D_L12_001AEF50);
extern void gfx_draw_water_wave_strips(void *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern float vec_distance_xy(void *, void *);

extern unsigned char g_bouncing_weapon_index;
extern void gravity_get_up_direction(void *, void *, int);
extern void FastVecScale(void *, void *, float);
extern void part_spawn_random_bubble(void *);
extern void part_l00_spawn_impact_burst(void *, void *, void *);

typedef struct { char pad[0x18]; char *hit; int count; Vec4 point; char gap[0x10]; Vec4 normal; } Collision;
extern u8 g_item_slot_to_record[];
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_shard_model_id __attribute__((sda));
extern int g_water_l12_ripple_state __attribute__((sda)), g_water_l12_ripple_param __attribute__((sda));
extern Collision g_collision_l12_result;
extern WeaponRow g_item_l12_material_table[];
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern void part_emit_sparkle(void *);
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
extern void part_spawn_big_explosion(void *, void *, void *);

extern void FastVecAdd(char *, char *, char *);


extern char *g_trail_slice_state;

extern float g_scene_tuning_floats;

extern float g_scene_tuning_float_extra;

/* func_L12_002CF7B0 is in the sibling file L12_002CF7B0-decider.c (its own profile). */

/* func_L12_002FFF88 is in the sibling file L12_002CF7B0-g8.c: it reads a
   small-data global through $gp. */

/* func_L12_00300410 is in the sibling file L12_00300410-g8.c. */

/* func_L12_0035A838 is defined in L12_0035A838-g8.c (it reads its list through $gp). */

/* func_L12_00388038 is in the sibling file L12_002CF7B0-g8.c: its body
   reads a small-data global through $gp. */

/* func_L12_00388090 is defined in L12_00388090-flags-g8.c. */

/* func_L12_00389988 is defined in L12_00389988-g64.c. */

/* Moby class 4944 update. Slowly shifts four wave offsets back and forth so the water surface
   drawing ripples, and drops the drawing when the hero gets close. */
void water_wave_update(Moby *object)
{
    WaterWaveVars *state = object->pvars;
    float wave_a, wave_b, wave_c, wave_d;
    int rows_left, state_id = object->state;
    float *corner;
    switch (state_id) {
    case 0:
        state->phase_a = 0.0f;
        state->phase_b = 0.25f;
        state->phase_c = 0.5f;
        state->phase_d = 0.75f;
        state->unk_20 = 1.0f;
        state->unk_24 = 1.25f;
        state->unk_28 = 1.5f;
        state->unk_2C = 1.75f;
        object->state = 1;
        object->update_dist = 255;
        if (matrixGP.rows[0][0] > 1000.0f) {
            corner = matrixGP.rows[0];
            rows_left = 3;
            do {
                float x = corner[0] * 0.01f;
                float y = corner[1] * 0.01f;
                float z = corner[2] * 0.01f;
                corner[0] = x;
                corner[1] = y;
                corner[2] = z;
                corner += 4;
            } while (--rows_left >= 0);
        }
        break;
    case 1:
        gfx_add_draw_callback_first(gfx_draw_water_wave_strips, object);
        g_water_wave_state_id = state_id;
        qcopy(g_water_wave_position, g_hero.motion.pos);
        g_hero.dive_lockout = 5;
        g_water_wave_position[3] = 48.0f;
        g_water_wave_position[2] = FastSin((float)(g_frame_l12_counter[0] % 360) * 0.01744444482028484344482421875f - 3.14f) * 0.25f + 59.5f;
        state->offset += state->step;
        if (state->offset >= 8.0f) state->offset -= 8.0f;
        wave_a = FastSin(state->phase_a * 3.141590118408203125f) * 0.01f;
        wave_b = FastSin(state->phase_b * 3.141590118408203125f) * 0.025f;
        wave_c = FastSin(state->phase_c * 3.141590118408203125f) * 0.01f;
        wave_d = FastSin(state->phase_d * 3.141590118408203125f) * 0.025f;
        g_water_wave_matrix.rows[0][2] += wave_a;
        g_water_wave_matrix.rows[1][2] += wave_b;
        g_water_wave_matrix.rows[2][2] += wave_c;
        g_water_wave_matrix.rows[3][2] += wave_d;
        state->phase_a += 0.01f;
        state->phase_b += 0.01f;
        state->phase_c += 0.01f;
        state->phase_d += 0.01f;
        if (state->phase_a > 2.0f) state->phase_a = 0.0f;
        if (state->phase_b > 2.0f) state->phase_b = 0.0f;
        if (state->phase_c > 2.0f) state->phase_c = 0.0f;
        if (state->phase_d > 2.0f) state->phase_d = 0.0f;
        state->step = math_random_float_range(g_water_wave_speed_min, g_water_wave_speed_max);
        break;
    case 2:
        if (vec_distance_xy(object->position, g_hero.motion.pos) < 64.0f)
            gfx_add_draw_callback_third(gfx_draw_water_wave_strips, object);
        break;
    }
}


/* func_L12_00389F80 uses small data in L12_002CF7B0-g8.c. */

/* Moves a falling spark one step, checks what it hits, and sprays small bits when it lands. */
void falling_spark_update(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    FallingSparkVars *vars = obj->pvars;
    char *position = obj->position;
    int i, life;
    float dir_angle, dir_speed;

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
    part_emit_sparkle(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_item_l12_material_table[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->unk_08 < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_water_l12_ripple_state, g_water_l12_ripple_param, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.025000002f;
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_l12_result.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                dir_angle = math_random_angle();
                dir_speed = math_random_float_range(0.0f, 0.050000004f);
                frame.spread.f[0] = FastCos(dir_angle) * dir_speed;
                frame.spread.f[1] = FastSin(dir_angle) * dir_speed;
                frame.spread.f[2] = math_random_float_range(0.050000004f, 0.10833334f);
                life = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), life);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the collision record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Collision *collision = &g_collision_l12_result;
            char *hit, *model;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit != g_hero.moby && *(short *)(hit + 0xAA) != MOBY_CLASS_BOMB_GLOVE) || vars->timer <= 0x121) {
                    reread = &g_collision_l12_result;
                    model = reread->hit;
                    if (*(int *)(model + 0x64) != g_shard_model_id || *(short *)(model + 0xAA) == 0x336) {
                        obj->command = 1;
                        qcopy(obj->position, &reread->point);
                        reflect_vector(&frame.velocity, vars, &reread->normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                        vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                    }
                }
            } else {
                if (collision->count >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &collision->point);
                    reflect_vector(&frame.velocity, vars, &collision->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (obj->command) {
        table_clear_entry_flag(vars->unk_1C);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}



/* Moves a thrown shard one step and blows it up or bounces it when it hits something. */
void thrown_shard_update(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    ThrownShardVars *vars = obj->pvars;
    char *position = obj->position;
    char *hit_moby;
    Collision *hit_info;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_item_l12_material_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    (vars->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit_info = &g_collision_l12_result;
        hit_moby = hit_info->hit;
        if (hit_moby) {
            Collision *reread;
            char *model;
            if ((hit_moby != g_hero.moby && *(short *)(hit_moby + 0xAA) != 0xC0) || vars->timer < 0x122) {
                reread = &g_collision_l12_result;
                model = reread->hit;
                if (*(int *)(model + 0x64) != g_shard_model_id || *(short *)(model + 0xAA) == 0x336) {
                    obj->command = 1;
                    {
                        void *source = &reread->point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars, &reread->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                }
            }
        } else {
            hit_info = &g_collision_l12_result;
            if (hit_info->count > 0) {
                obj->command = 1;
                qcopy(position, &hit_info->point);
                reflect_vector(&frame.velocity, vars, &hit_info->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &hit_info->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (obj->command) {
        table_clear_entry_flag(vars->unk_1C);
        if (vars->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(obj, &frame.velocity, &frame.normal);
    }
}
