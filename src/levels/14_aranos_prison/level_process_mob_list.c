#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LiftVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
} LiftVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPartSetupVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 pad_80[0x5C];
    /* 0xDC */ s32 unk_DC;
} AranosPartSetupVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPrisonDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} AranosPrisonDebrisVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosProjectileVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} AranosProjectileVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPrisonLiftVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 sound;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 acceleration;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 cuboid_index;
} AranosPrisonLiftVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosMobyPlaceVars {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
} AranosMobyPlaceVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosMobyForwardVars {
    /* 0x00 */ s32 unk_00;
} AranosMobyForwardVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BobbingVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
} BobbingVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosMobyGetVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 pad_74[0x4];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} AranosMobyGetVars;

/* The private data of the object, as far as this file uses it. */
typedef struct KeyedGroupVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u16 timer;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ void *child_28;
    /* 0x2C */ void *child_2C;
    /* 0x30 */ void *unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 green_bits_42;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 green_bits_48;
    /* 0x4A */ s16 unk_4A;
} KeyedGroupVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ScrollingTextureVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
} ScrollingTextureVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
typedef struct { char pad[0x70]; float material; char tail[0x6C]; } Material;
extern unsigned char g_item_slot_to_record[];
extern unsigned char g_bouncing_weapon_index;
extern void gravity_get_up_direction(void *, void *, int);
extern void part_spawn_random_bubble(void *);
extern void part_l00_spawn_impact_burst(void *, void *, void *);
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_l14_model_ptr __attribute__((sda));
extern int g_ripple_l14_x __attribute__((sda)), g_ripple_l14_y __attribute__((sda));
extern Collision g_projectile_l14_collision;
extern Material g_item_l14_materials[];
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



extern void func_321F58();
extern char *func_328768();
extern void func_328DA8();
extern void func_3322F0();
extern void func_3DECE0();
extern void func_3DF6A0();
extern float func_3E22A8();
extern void func_2F5C38();
extern void func_2F5C68();
extern void func_2F6498();
extern void FastVecScale(void *dst, void *src, float scale);
extern void FastVecAdd(void *dst, void *a, void *b);
extern void func_31A618();
extern void func_4209A0();
extern int func_420C68();
extern float func_2F6C80(float a, float b);
extern float func_2F6240(float a);
extern void func_2F5F18(void *dst, void *src, float s);
extern void func_2F5D68(void *dst, void *src, void *mtx);
extern void func_3910E0(char *a0, char *a1, int a2, int a3, int t0, int t1, int t2,
                        float f12, float f13, float f14, float f15, float f16);

extern char g_effect_entry_table_a[];

/* func_L14_00304190 is defined in L14_00304190-zp.c (it clears a stack vector with por, which needs -frac2-zero-ti-por). */

/* func_L14_00304280 lives in the -g8 sibling file (it reaches a global through $gp). */

typedef struct {
    unsigned char pad00[0x34];
    unsigned short flags;
    unsigned char pad36[0x68 - 0x36];
    unsigned int p68;
    unsigned char pad6C[0xAA - 0x6C];
    short type;
} Mob;

typedef struct {
    unsigned char pad00[0x30];
    int mode;
    unsigned char pad34[0x44 - 0x34];
    short count;
    unsigned char pad46[0x18C - 0x46];
    Mob *mobs[1];
} MobList;

extern MobList g_l14_mob_list;
extern int g_current_map_index __attribute__((sda));
extern void anim_start_startup_animations(void);
extern void UpdateEquipmentPieces(void *);
extern void math_store_angle_update_result(void *, void *, int, int, float);
extern void moby_copy_group_word_to_members(void);
extern void EmitScaledObjectParticles(int);

/* Walks the level's list of mobs like func_L02_00300CE8; when the game state is 0xE and the
   list's word at +0x30 is zero it then runs two more calls, the second with the list's word at +0x194. */
void level_process_mob_list(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_l14_mob_list.count; i++) {
        Mob *mob = g_l14_mob_list.mobs[i];

        if (mob != 0 && mob->type == 0xE29 /* moby class 3625 */)
            mob->flags |= 0x800;
        if (mob->type == 0xD54 /* moby class 3412 */)
            UpdateEquipmentPieces(mob);
        if (mob != 0 && mob->type == MOBY_CLASS_TV_SCREENS && mob->p68 != 0)
            math_store_angle_update_result(mob, (unsigned char *)mob->p68 + 0xC, 0x80AAAAD2, 0x80396464, 0.0610865355f);
    }
    if (g_current_map_index == 0xE && g_l14_mob_list.mode == 0) {
        moby_copy_group_word_to_members();
        EmitScaledObjectParticles(*(int *)((char *)&g_l14_mob_list + 0x194));
    }
}

/* func_L14_00328E70 is matched in its own unit, src/levels/14_aranos_prison/moby_copy_pos_rot.c (-frac2-qcopy). */

/* Looks up a helper for the object and, if one exists, hands it the object position (moved by an offset) and the rotation. */
void moby_pass_pos_rot_to_helper(char *moby, char *offset, char *extra) {
    char buf[16];
    char *helper = func_328768(moby);

    if (helper != 0) {
        func_2F5C68(buf, moby + 0x10, offset);
        func_328DA8(helper, buf, extra, moby + 0xF0);
    }
}

/* func_L14_0035F510 is defined in L14_0035F510-g8.c (it reads its list through $gp). */

/* func_L14_00390DF8 is defined in L14_00390DF8-helpers.c. */

/* func_L14_00390EC0 is defined in L14_00304190-zp.c (it clears a stack vector with por, which needs -frac2-zero-ti-por). */

/* Sets up four pairs of entries from two tables, using the settings stored in the object. */
void part_setup_effect_entry_pairs(Moby *moby) {
    AranosPartSetupVars *vars = moby->pvars;
    char *table_a = g_effect_entry_table_a;
    char *table_b = table_a + 0x400;
    int i;

    for (i = 0; i < 4; i++) {
        func_3910E0(moby, (char *)(((vars->unk_DC + i) << 8) + (unsigned int)table_a),
                    vars->unk_38, vars->unk_40,
                    vars->unk_60, vars->unk_44, vars->unk_64,
                    vars->unk_50, vars->unk_70, vars->unk_54,
                    vars->unk_74, 0.9f);
        func_3910E0(moby, (char *)(((vars->unk_DC + i) << 8) + (unsigned int)table_b),
                    vars->unk_38, vars->unk_48,
                    vars->unk_68, vars->unk_4C, vars->unk_6C,
                    vars->unk_58, vars->unk_78, vars->unk_5C,
                    vars->unk_7C, 0.1f);
    }
}

/* Scales a vector and adds the result onto the object offset at +0x30. */
void moby_add_scaled_vec_to_offset(char *moby, float scale) {
    char buf[16];

    FastVecScale(buf, moby, scale);
    FastVecAdd(moby + 0x30, moby + 0x30, buf);
}

/* Moves a falling object one step, checks what it hits, and bounces or lands on the hit. On a floor hit it puffs out a burst of small particles. */
void debris_l14_update(Moby *moby) {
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
    AranosPrisonDebrisVars *vars = moby->pvars;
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
    part_emit_sparkle(moby);
    frame.packet.moby = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material =
        ((Material *)((u32)g_item_l14_materials + g_item_slot_to_record[12] * sizeof(Material)))->material;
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
            RippleDisturb(g_ripple_l14_x, g_ripple_l14_y, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.025000002f;
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_projectile_l14_collision.point.f[2];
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
            Collision *collision = &g_projectile_l14_collision;
            char *hit, *model;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == MOBY_CLASS_BOMB_GLOVE) && vars->timer > 0x121)
                    goto finish;
                reread = &g_projectile_l14_collision;
                model = reread->hit;
                if (*(int *)(model + 0x64) == g_debris_l14_model_ptr && *(short *)(model + 0xAA) != 0x336 /* moby class 822 */)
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
        part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
    }
}


/* Moves a flying object one step and checks what it hits. After enough steps a hit uses a different response. */
void projectile_l14_update(Moby *moby) {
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
    AranosProjectileVars *vars = moby->pvars;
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
    part_spawn_random_bubble(moby);
    frame.packet.moby = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material = (g_bouncing_weapon_index + g_item_l14_materials)->material;
    qcopy(&frame.packet.vector, vars);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.kind = 2;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.class_id = (u16)moby->oclass;
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.active = 1;
    (vars->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        collision = &g_projectile_l14_collision;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == MOBY_CLASS_BOMB_GLOVE) && vars->timer >= 0x122)
                goto finish;
            reread = &g_projectile_l14_collision;
            model = reread->hit;
            if (*(int *)(model + 0x64) == g_debris_l14_model_ptr && *(short *)(model + 0xAA) != 0x336 /* moby class 822 */)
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
            collision = &g_projectile_l14_collision;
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
            part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(moby, &frame.velocity, &frame.normal);
    }
}



/* Tells whether the entity has its flag byte at +0x95 set to exactly 1. */
int entity_is_flag_set(Moby *entity) {
    return ((s8)entity->behavior ^ 1) == 0;
}

/* func_L14_003CB258 is defined in L14_003CB258-g8.c (it reads its tuning through $gp). */

/* func_L14_003CB4D8 is defined in L14_003CB4D8-g8.c. */

extern void matrix_from_basis_rows(void *dst, void *src);

extern void FastVecSub(void *dst, void *a, void *b);

extern void vec_transform_by_object_or_given(void *a, void *b, void *c, void *d);

extern float math_fabs(float a);

extern void matrix_mul_vec3(void *dst, void *a, void *mtx);

extern void FastVecAdd(void *dst, void *a, void *b);

extern void entity_apply_corrected_pos(char *e, void *v);

extern unsigned short *g_group_entity_lists[];

extern unsigned char *g_moby_l14_pool __attribute__((sda));

extern int g_group_link_limit __attribute__((sda));

/* The twin of func_L14_003DF200 for the group word at +0x64: the same pass over the entities
   of the owner's group (not the states 0xFE and 0xFD, not the class 0xA59, accepted by
   func_L14_003C9548), with the box centred at -2.0 on the first axis: beyond 0.8 of it the
   offset is pulled back to -1.5 or -2.5, beyond 0.8 on the second axis to +-0.5, and the entity
   is handed the corrected world position (func_L14_003C9658). */
void lift_clamp_group_riders_wide(Moby *self) {
    float inverse_basis[16];
    float offset[4];
    LiftVars *vars = self->pvars;
    unsigned short *id_entry;
    Moby *entity;
    int clamped;

    matrix_from_basis_rows(inverse_basis, self->rot_rows);
    for (id_entry = g_group_entity_lists[vars->unk_64];
         (vars->unk_64 & 0xFF) != 0xFF && vars->unk_64 <= g_group_link_limit &&
         id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[vars->unk_64]);
         id_entry++) {
        entity = g_moby_l14_pool + ((*id_entry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        if (entity->state != MOBY_FREE) {
            if (entity->state != MOBY_DELETED) {
                if (entity->oclass != 0xA59 /* moby class 2649 */) {
                    if (entity_is_flag_set((char *)entity) != 0) {
                        FastVecSub(offset, entity->position, self->position);
                        clamped = 0;
                        vec_transform_by_object_or_given(self, offset, offset, inverse_basis);
                        if (math_fabs(offset[0] + 2.0f) > 0.8f) {
                            clamped = 1;
                            if (offset[0] > -1.5f)
                                offset[0] = -1.5f;
                            else if (offset[0] < -2.5f)
                                offset[0] = -2.5f;
                        }
                        if (math_fabs(offset[1]) > 0.8f) {
                            clamped = 1;
                            if (offset[1] > 0.5f)
                                offset[1] = 0.5f;
                            else if (offset[1] < -0.5f)
                                offset[1] = -0.5f;
                        }
                        if (clamped) {
                            matrix_mul_vec3(offset, offset, self->rot_rows);
                            FastVecAdd(offset, offset, self->position);
                            entity_apply_corrected_pos((char *)entity, offset);
                        }
                    }
                }
            }
        }
    }
}

/* func_L14_003CB868 is defined in L14_003CB868.c. */

/* func_L14_003D18C8 is defined in L14_003D18C8.c. */


/* func_L14_003DDD38 is defined in L14_00304190-g8.c (it reaches D_L14_001B259C through $gp). */

/* Counts how many of the four child slots are in use. */
int moby_count_used_child_slots(Moby *moby) {
    int *slot = (int *)((int)moby->pvars + 0xE0);
    int count = 0;
    int i;

    for (i = 3; i >= 0; i--) {
        if (*slot != 0) {
            count++;
        }
        slot++;
    }
    return count;
}

extern void func_328340(void *dst, void *src, void *mtx, float f);
extern float func_324F78(float a, float b, float c);

/* The object is placed in the world: the group's two matrices are copied and turned by the
   angle, the object's own matrix is rebuilt from them, and the three floats it keeps are
   cleared. The first call takes the object's own matrix as its second argument, but the
   compiler overwrites it with the local buffer before the call, so the callee sees the
   buffer (as retail does). */
void moby_place_from_group_matrices(Moby *self, float angle_step) {
    char buf[16];
    AranosMobyPlaceVars *vars = self->pvars;
    char *mB0 = (char *)vars + 0xB0;
    char *mC0 = (char *)vars + 0xC0;
    char *m10 = self->position;
    char *mD0 = self->rot_rows[1];
    char *mE0 = self->rot_rows[2];
    float f0;
    float zero;

    func_2F5C68(buf, m10, mB0);
    func_328340(buf, buf, mC0, angle_step);
    f0 = vars->unk_80 + angle_step;
    vars->unk_80 = f0;
    func_2F5F18(buf, buf,
                func_324F78(vars->unk_84, vars->unk_88, f0 * 0.63661977f));
    func_2F5C38(m10, mB0, buf);
    func_2F5F18(mD0, mC0, 1.0f);
    func_2F5F18(mE0, buf, -1.0f);
    func_2F5D68(self->rot_rows, mE0, mD0);
    zero = 0.0f;
    self->rot_rows[2][3] = zero;
    self->rot_rows[1][3] = zero;
    self->rot_rows[0][3] = zero;
}

/* Wakes every child object that has a non-zero value in its state block. */
void moby_wake_children(Moby *moby) {
    char **slot = (char **)((int)moby->pvars + 0xE0);
    int i;

    for (i = 3; i >= 0; i--) {
        Moby *child = *slot;

        if (child != 0 && *(int *)((int)child->pvars + 0x2E0) != 0) {
            func_3322F0(child, 1);
        }
        slot++;
    }
}

typedef struct { char pad[0x74]; unsigned char active; char pad2[0x13]; char *owner; } PrisonLiftVoice;
extern char g_sound_state[];
extern int flag_set_first_pending(char *self);
extern int hero_is_current_selected_id(char *);
extern int IsPointInCuboid(void *, int);
extern int snd_is_voice_playing_for_owner(char *, int);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int moby_is_hit_by_player_or_aim(char *);
extern void moby_set_state(void *, int, int);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* A lift that travels between its start height (0x68) and its target (0x64): state 0 sets it
   up, state 1 waits for the hero (or a trigger) and starts it with its travel sound, states 2
   and 3 ease it up and down and stop the sound on arrival. Riders follow its movement. */
void lift_l14_update(Moby *moby)
{
    Vec pos, rot, delta;
    AranosPrisonLiftVars *state = moby->pvars;
    int sound;

    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);
    switch (moby->state) {
    case 0:
        state->unk_5C |= 1;
        {
            float target = state->unk_64;
            float start = moby->position[2];
            state->sound = -1;
            state->acceleration = 0.0011666667f;
            state->unk_68 = start;
            state->unk_70 = 0;
            state->unk_80 = (start + target) * 0.5f;
        }
        if (state->unk_60 == 0) state->unk_6C = 0;
        else state->unk_6C = 1;
        moby->state = 1;
        break;
    case 1:
        if (g_hero.vehicle_mode == HERO_AS_CLANK && state->unk_84) {
            if (state->unk_6C == 1) {
                moby_set_state(moby, 2, -1);
                state->sound = PlayMobySound(0, 4, moby);
            }
        } else if (hero_is_current_selected_id(moby)
                   || ((moby->position[2] - state->unk_80) * (g_hero.motion.pos[2] - state->unk_80) < 0.0f
                       && state->unk_70)) {
            if (state->unk_6C == 0) {
                moby_set_state(moby, 3, -1);
                if (!snd_is_voice_playing_for_owner(moby, state->sound))
                    state->sound = PlayMobySound(0, 4, moby);
            } else {
                moby_set_state(moby, 2, -1);
                if (!snd_is_voice_playing_for_owner(moby, state->sound))
                    state->sound = PlayMobySound(0, 4, moby);
            }
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            state->unk_78 = 0.0f;
            (state->unk_70)++;
        }
        if (state->unk_64 - moby->position[2] < 0.03f) {
            sound = state->sound;
            if (sound != -1) {
                PrisonLiftVoice *voice = (PrisonLiftVoice *)(g_sound_state + sound * 0x70);
                if (voice->owner == moby && voice->active) snd_stop_voice(sound);
            }
            state->sound = -1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->unk_6C = 0;
                moby->position[2] = state->unk_64;
                moby_set_state(moby, 1, -1);
            }
        } else math_step_value_toward_target(&moby->position[2], &state->unk_78, state->unk_64, state->acceleration, state->acceleration, 0.10000001f);
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            state->unk_78 = 0.0f;
            (state->unk_70)++;
        }
        if (moby->position[2] - state->unk_68 < 0.03f) {
            sound = state->sound;
            if (sound != -1) {
                PrisonLiftVoice *voice = (PrisonLiftVoice *)(g_sound_state + sound * 0x70);
                if (voice->owner == moby && voice->active) snd_stop_voice(sound);
            }
            state->sound = -1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->unk_6C = 1;
                moby->position[2] = state->unk_68;
                moby_set_state(moby, 1, -1);
            }
        } else {
            int ridden = hero_is_current_selected_id(moby) != 0;
            int away = IsPointInCuboid((Vec *)&g_hero.motion, state->cuboid_index) == 0;
            if (ridden || away)
                math_step_value_toward_target(&moby->position[2], &state->unk_78, state->unk_68, state->acceleration, state->acceleration, 0.10000001f);
        }
        break;
    }
    FastVecSub(&delta, moby->position, &pos);
    mat_combine_and_store((char *)state + 0x20, &delta, &rot, moby->rot);
}

/* Tells whether the object is in state 2 or state 3, which means it is moving. */
int lift_is_moving(Moby *moby) {
    return (unsigned int)(moby->state - 2) < 2;
}

/* Marks the object so that it will start moving. */
void lift_request_start(Moby *moby) {
    *(int *)((int)moby->pvars + 0x84) = 1;
}

/* Puts the object into state 2. */
void lift_set_moving_state(char *moby) {
    func_321F58(moby, 2, -1);
}

/* func_L14_003DE9B0 is in its -g8 unit. */

/* func_L14_003DECE0 is defined in L14_003DECE0.c. */

/* func_L14_003DF100 lives in the -g8 sibling file (its calls pass floats, so it needs real prototypes). */

extern float math_fabs(float a);

extern void matrix_from_basis_rows(void *dst, void *src);

extern void FastVecSub(void *dst, void *a, void *b);

extern void vec_transform_by_object_or_given(void *a, void *b, void *c, void *d);

extern void matrix_mul_vec3(void *dst, void *a, void *mtx);

extern void FastVecAdd(void *dst, void *a, void *b);

extern void entity_apply_corrected_pos(char *e, void *v);

extern unsigned short *g_group_entity_lists[];

extern unsigned char *g_moby_l14_pool __attribute__((sda));

extern int g_group_link_limit __attribute__((sda));

/* For every entity of the owner's group (state word 0x68), other than the two states 0xFE and
   0xFD, that func_L14_003C9548 accepts: takes its offset from the owner in the owner's frame;
   when that is beyond 1.0 on the first axis or 1.5 on the second it is pulled back to +-0.5 or
   +-1.25, and the entity is handed the corrected world position (func_L14_003C9658). */
void lift_clamp_group_riders(Moby *self) {
    float inverse_basis[16];
    float offset[4];
    LiftVars *vars = self->pvars;
    unsigned short *id_entry;
    unsigned char *entity;
    int clamped;

    matrix_from_basis_rows(inverse_basis, self->rot_rows);
    for (id_entry = g_group_entity_lists[vars->unk_68];
         (vars->unk_68 & 0xFF) != 0xFF && vars->unk_68 <= g_group_link_limit &&
         id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[vars->unk_68]);
         id_entry++) {
        entity = g_moby_l14_pool + ((*id_entry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        if (entity[0x20] != 0xFE) {
            if (entity[0x20] != 0xFD) {
                if (entity_is_flag_set((char *)entity) != 0) {
                    FastVecSub(offset, entity + 0x10, self->position);
                    clamped = 0;
                    vec_transform_by_object_or_given(self, offset, offset, inverse_basis);
                    if (math_fabs(offset[0]) > 1.0f) {
                        clamped = 1;
                        if (offset[0] > 0.5f)
                            offset[0] = 0.5f;
                        else if (offset[0] < -0.5f)
                            offset[0] = -0.5f;
                    }
                    if (math_fabs(offset[1]) > 1.5f) {
                        clamped = 1;
                        if (offset[1] > 1.25f)
                            offset[1] = 1.25f;
                        else if (offset[1] < -1.25f)
                            offset[1] = -1.25f;
                    }
                    if (clamped) {
                        matrix_mul_vec3(offset, offset, self->rot_rows);
                        FastVecAdd(offset, offset, self->position);
                        entity_apply_corrected_pos((char *)entity, offset);
                    }
                }
            }
        }
    }
}

/* func_L14_003DF440 lives in the -g8 sibling file (it reads a count through $gp). */

/* func_L14_003DF540 lives in the -g8 sibling file (it reads a count through $gp). */

/* Runs the setup call on the first frame and sets the object update callback. */
void moby_init_with_callback(Moby *moby) {
    if (moby->state == 0) {
        func_3DECE0();
    }
    *(int *)&moby->update = (int)func_3DF6A0;
}

/* Stores a value into the object state block. */
void moby_l14_set_state_value(Moby *moby, int value) {
    *(int *)((int)moby->pvars + 0x7C) = value;
}

/* func_L14_003DF6A0 is defined in L14_003DF6A0-g8.c. */

/* func_L14_003DF7F8 is defined in L14_00304190-g8.c (this unit has no $gp access for it). */

/* Builds a position from the object and passes it, with a target, to another routine. */
void moby_forward_transform_to_handler(Moby *moby, char *target) {
    char buf[16];
    AranosMobyForwardVars *vars = moby->pvars;

    func_2F5C38(buf, moby->rot_rows, moby->position);
    func_4209A0(vars->unk_00, buf, target);
}


/* Makes the object bob up and down smoothly around its start height. */
void bobbing_update(Moby *moby) {
    BobbingVars *vars = moby->pvars;
    unsigned char state = moby->state;

    switch (state) {
    case 0:
        vars->unk_04 = moby->position[2];
        vars->unk_08 = 0;
        func_321F58(moby, 1, -1);
        break;
    case 1:
        moby->rot[2] = func_2F6C80(moby->rot[2], vars->unk_00);
        vars->unk_08 = func_2F6C80(vars->unk_08, vars->unk_0C);
        moby->position[2] = vars->unk_04
                                  + vars->unk_10 * func_2F6240(vars->unk_08);
        break;
    }
}


/* func_L14_003E1E78 is in its -g8 unit. */

/* Rebuilds the object matrix and scales it by an amount that depends on its state. */
void moby_rebuild_matrix_scaled(char *moby) {
    float scale = func_3E22A8(moby);

    func_2F6498(moby + 0xC0, moby + 0xF0);
    FastVecScale(moby + 0xC0, moby + 0xC0, scale);
    FastVecScale(moby + 0xD0, moby + 0xD0, scale);
    func_31A618(moby);
}

/* Gives a 0 to 1 fraction for how far the object is through its current state. */
float moby_get_state_progress(Moby *moby) {
    AranosMobyGetVars *vars = moby->pvars;
    unsigned int state = moby->state;

    if (state == 4) {
        return (float)vars->unk_7C / (float)vars->unk_78;
    }
    if (state == 2) {
        return 1.0f - (float)vars->unk_7C / (float)vars->unk_70;
    }
    if (state == 1) {
        return 0.0f;
    }
    return 1.0f;
}

/* func_L14_003E2328 is defined in L14_003E2328-g8.c. */

/* func_L14_003E2688 is defined in L14_00304190-g8.c. */

/* Wraps an angle in radians into the range 0 to two pi. */
float math_wrap_angle_two_pi(float angle) {
    float wrapped = angle;

    while (6.2831855f < wrapped) {
        wrapped = wrapped - 6.2831855f;
    }
    while (wrapped < 0.0f) {
        wrapped = wrapped + 6.2831855f;
    }
    return wrapped;
}

/* func_L14_003E2980 is defined in L14_00304190-g8.c (it reads its tuning through $gp). */

/* func_L14_003E4208 is defined in L14_003E4208-g.c (it needs -g for retail's line-note nops). */

extern char g_sound_state[];
extern int func_332310(char *self);
extern int func_369AD0(int a0, int a1, char *a2);
extern int func_3697D0(int a0);
extern float func_2F6CC8(float a0, float a1);

/* Rotates the object once its group is free: state 1 waits for func_00332310, then state 2 turns
   the angle at +0xF0 down by half a degree a tick toward -pi/2 while keeping a sound playing,
   and stops the sound when the turn is over. */
void group_steering_update(Moby *self) {
    char *vars = self->pvars;
    char *voice;
    char *held_voice;
    int voice_slot;

    switch (self->state) {
    case 0:
        func_321F58(self, 1, -1);
        *(int *)vars = -1;
        break;
    case 1:
        if (func_332310(self) != 0) {
            func_321F58(self, 2, -1);
        }
        break;
    case 2:
        if (self->rot[0] > -1.5707964f) {
            voice = g_sound_state + *(int *)vars * 0x70;
            if (*(int *)(voice + 0x88) != (int)self || *(unsigned char *)(voice + 0x74) == 0) {
                *(int *)vars = func_369AD0(0, 4, self);
            }
            self->rot[0] = func_2F6CC8(self->rot[0], 0.0087266471f);
        }
        voice_slot = *(int *)vars;
        if (voice_slot != -1) {
            held_voice = g_sound_state + voice_slot * 0x70;
            if (*(int *)(held_voice + 0x88) == (int)self && *(unsigned char *)(held_voice + 0x74) != 0) {
                func_3697D0(voice_slot);
            }
        }
        *(int *)vars = -1;
        break;
    }
}

extern int flag_set_first_pending(char *self);
extern int FastDecTimer(char *p);
extern void moby_update_keyframe_span_blend(char *self);
extern void moby_store_pos_lookup_links(char *self);
extern void AdvanceRingState(Moby *self);
extern void moby_clear_linked_flag(Moby *self);
extern void moby_send_colors_to_linked(Moby *self);
extern void moby_set_child_fade_colors(Moby *self);

/* The key state of an object that steers a group (+0x14 the current key, +0x16 the key index,
   +0x34 the key word). The last walk stores through this struct: cc1 then knows the store does
   not touch the two level globals (a store through a cast pointer might), so loop.c moves their
   loads and the constants out of the loop. That walk is spelled like the other two, with the
   second `p != 0`: its test is too long for the first jump pass to copy in front of the loop,
   and after loop.c has hoisted the invariants it is short enough for the second pass, which
   copies it (retail's entry test ahead of the loop, the hoisted values before it). A cast store
   instead leaves nothing to hoist and the walk stays in the `b test` form. */
typedef struct {
    unsigned char pad[0x14];
    unsigned short cur;
    unsigned short index;
} L14Key;

/* Steps the object by its state byte: 0 copies the six halfwords at +0x40 of its state into the
   state of every class-0xB19 entity of its group and calls func_L14_003E5030; 1 and 2 test
   func_002B3868 and call their handlers (the cases are in retail's block order, 0, 2, 1). Then,
   while the key word (+0x34) is set: when func_00282978 has run down the key counter (+0x14)
   the current key is reloaded from the key word and the key index of every class-0xB19 entity
   of the group is cleared; finally the current key is copied into each of them. Two pointers:
   the third walk has its own (one shared variable gives the other loops different registers). */
void keyed_group_update(Moby *self)
{
    KeyedGroupVars *vars = self->pvars;
    unsigned short *id_entry;
    unsigned short *copy_entry;
    Moby *entity;

    switch (self->state) {
    case 0:
        for (id_entry = g_group_entity_lists[self->group];
             self->group != 0xFF && self->group <= g_group_link_limit && id_entry != 0 &&
             ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[self->group]);
             id_entry++) {
            entity = g_moby_l14_pool + ((*id_entry & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (entity->oclass == 0xB19 /* moby class 2841 */) {
                unsigned char *member_vars = entity->pvars;

                *(unsigned short *)(member_vars + 0x40) = (unsigned short)vars->unk_40;
                *(unsigned short *)(member_vars + 0x42) = (unsigned short)vars->green_bits_42;
                *(unsigned short *)(member_vars + 0x44) = (unsigned short)vars->unk_44;
                *(unsigned short *)(member_vars + 0x46) = (unsigned short)vars->unk_46;
                *(unsigned short *)(member_vars + 0x48) = (unsigned short)vars->green_bits_48;
                *(unsigned short *)(member_vars + 0x4A) = (unsigned short)vars->unk_4A;
            }
        }
        moby_store_pos_lookup_links((char *)self);
        break;
    case 2:
        if (flag_set_first_pending((char *)self) != 0) {
            moby_set_child_fade_colors((char *)self);
            moby_clear_linked_flag((char *)self);
        }
        break;
    case 1:
        if (flag_set_first_pending((char *)self) != 0)
            moby_send_colors_to_linked((char *)self);
        moby_update_keyframe_span_blend((char *)self);
        break;
    }
    if (vars->unk_34 != 0) {
        if (FastDecTimer(&vars->timer) != 0) {
            vars->timer = *(unsigned short *)&vars->unk_34;
            for (id_entry = g_group_entity_lists[self->group];
                 self->group != 0xFF && self->group <= g_group_link_limit && id_entry != 0 &&
                 ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[self->group]);
                 id_entry++) {
                entity = g_moby_l14_pool + ((*id_entry & 0x7FFF) << 8);
                if (entity == 0)
                    break;
                if (entity->oclass == 0xB19 /* moby class 2841 */)
                    *(unsigned short *)(entity->pvars + 0x16) = 0;
            }
        }
        for (copy_entry = g_group_entity_lists[self->group];
             self->group != 0xFF && self->group <= g_group_link_limit && copy_entry != 0 &&
             ((copy_entry != 0 && (short)copy_entry[-1] >= 0) || copy_entry == g_group_entity_lists[self->group]);
             copy_entry++) {
            entity = g_moby_l14_pool + ((*copy_entry & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (entity->oclass == 0xB19 /* moby class 2841 */)
                ((L14Key *)((unsigned char *)entity->pvars))->cur = vars->timer;
        }
    }
    AdvanceRingState((char *)self);
}

/* func_L14_003E4EA0 is matched in L14_003E4EA0-g8.c (built with -g). */

/* func_L14_003E5030 lives in the -g8 sibling file (it reaches a global through $gp). */

/* Keeps a ring of eight values up to date and picks state 1 or 2 depending on whether the current index is even or odd. */
void AdvanceRingState(Moby *moby)
{
    s16 *ring = moby->pvars;
    while (ring[10] < ring[ring[11]]) {
        ring[11] = (ring[11] + 1) % 8;
    }
    if (((u16)ring[11] & 1) == 0) {
        if (moby->state != 1)
            func_321F58(moby, 1, -1);
    } else {
        if (moby->state != 2)
            func_321F58(moby, 2, -1);
    }
}

/* Clears the flag at +0x3C in the linked object. */
void moby_clear_linked_flag(Moby *moby) {
    char *link = moby->pvars;
    link = *(char **)(link + 0x30);
    if (link != 0) {
        link = *(char **)(link + 0x68);
        *(int *)(link + 0x3C) = 0;
    }
}

/* Copies the two packed colour words and the key word into the linked object and turns its flag on. */
void moby_send_colors_to_linked(Moby *moby) {
    KeyedGroupVars *vars = moby->pvars;
    char *linked = vars->unk_30;

    if (linked != 0) {
        char *linked_vars = *(char **)(linked + 0x68);

        *(int *)(linked_vars + 0x48) = ((unsigned int)vars->unk_44 << 16)
                              | ((unsigned int)vars->green_bits_42 << 8)
                              | (unsigned int)vars->unk_40;
        *(int *)(linked_vars + 0x4C) = ((unsigned int)vars->unk_4A << 16)
                              | ((unsigned int)vars->green_bits_48 << 8)
                              | (unsigned int)vars->unk_46;
        *(int *)(linked_vars + 0x3C) = 1;
        *(int *)(linked_vars + 0x34) = vars->unk_18;
    }
}

/* Sends fade values and colours to the two child objects when the current key index is odd. */
void moby_set_child_fade_colors(Moby *moby) {
    KeyedGroupVars *vars = moby->pvars;
    short index = vars->unk_16;
    if ((short)(index % 2) == 1) {
        int start_key = ((short *)vars)[index];
        int end_key = ((short *)vars)[(index + 1) % 8];
        Moby *child;
        char *child_vars;
        int green_bits;
        child = vars->child_28;
        if (child) {
            child_vars = child->pvars;
            *(int *)(child_vars + 0x14) = (short)vars->timer - start_key;
            *(int *)(child_vars + 0x18) = start_key - end_key;
            green_bits = (vars->green_bits_42 << 8) | 0x80000000;
            *(int *)(child_vars + 0x30) = *(int *)(child_vars + 0x38) = (vars->unk_44 << 16) | green_bits | vars->unk_40;
            green_bits = (vars->green_bits_48 << 8) | 0x80000000;
            *(int *)(child_vars + 0x34) = *(int *)(child_vars + 0x3C) = (vars->unk_4A << 16) | green_bits | vars->unk_46;
            *(float *)(child_vars + 0xC) = 1.0f;
        }
        child = vars->child_2C;
        if (child) {
            child_vars = child->pvars;
            *(int *)(child_vars + 0x14) = (short)vars->timer - start_key;
            *(int *)(child_vars + 0x18) = start_key - end_key;
            green_bits = (vars->green_bits_42 << 8) | 0x80000000;
            *(int *)(child_vars + 0x30) = *(int *)(child_vars + 0x38) = (vars->unk_44 << 16) | green_bits | vars->unk_40;
            green_bits = (vars->green_bits_48 << 8) | 0x80000000;
            *(int *)(child_vars + 0x34) = *(int *)(child_vars + 0x3C) = (vars->unk_4A << 16) | green_bits | vars->unk_46;
            *(float *)(child_vars + 0xC) = 1.0f;
        }
    }
}

extern void gfx_set_clamped_view_distance(float);
extern int flag_is_third_pending_set(char *);
extern void gfx_add_draw_callback_third(void (*f)(char *), char *arg);
extern float math_random_float_range(float, float);
extern void moby_bind_small_data_words(char *);

/* Scrolls two texture offsets that wrap at 8.0, and runs a draw call each frame while the effect is on. */
void scrolling_l14_texture_update(Moby *moby) {
    char *self = moby;
    ScrollingTextureVars *vars = moby->pvars;

    if (moby->state == 0) {
        vars->unk_10 = 1;
        gfx_set_clamped_view_distance(2048.0f);
        moby->state = 1;
    }
    vars->unk_00 = vars->unk_00 + vars->unk_04;
    vars->unk_08 = vars->unk_08 + vars->unk_0C;
    if (vars->unk_00 >= 8.0f) {
        vars->unk_00 = vars->unk_00 - 8.0f;
    }
    if (vars->unk_08 >= 8.0f) {
        vars->unk_08 = vars->unk_08 - 8.0f;
    }
    if (flag_is_third_pending_set(self) != 0) {
        vars->unk_10 = 0;
    }
    if (vars->unk_10 != 0) {
        gfx_add_draw_callback_third(moby_bind_small_data_words, self);
    }
    vars->unk_04 = math_random_float_range(0.003f, 0.005f);
    vars->unk_0C = math_random_float_range(0.001f, 0.0025f);
}

/* Resets the record: the four axis pairs, the flags and the packed word. */
void coll_reset_box_record(char *record)
{
    *(long long *)(record + 0x70) = 0LL;
    *(int *)(record + 0x50) = 0;
    *(int *)(record + 0x54) = 0;
    *(float *)(record + 0x58) = 1.0f;
    *(int *)(record + 0x5C) = 0;
    *(int *)(record + 0x60) = 0;
    *(float *)(record + 0x64) = 1.0f;
    *(float *)(record + 0x68) = 1.0f;
    *(float *)(record + 0x6C) = 1.0f;
    *(float *)(record + 0x8) = -4.0f;
    *(float *)(record + 0x18) = 4.0f;
    *(float *)(record + 0x4) = -2.0f;
    *(float *)(record + 0x24) = 2.0f;
    *(int *)(record + 0x0) = 0;
    *(int *)(record + 0x10) = 0;
    *(int *)(record + 0x20) = 0;
    *(int *)(record + 0x30) = 0;
    *(float *)(record + 0xC) = 1.0f;
    *(float *)(record + 0x1C) = 1.0f;
    *(float *)(record + 0x2C) = 1.0f;
    *(long long *)(record + 0x80) = 280993940374112LL;
    *(float *)(record + 0x28) = -4.0f;
    *(float *)(record + 0x38) = 4.0f;
    *(float *)(record + 0x14) = -2.0f;
    *(float *)(record + 0x34) = 2.0f;
    *(float *)(record + 0x3C) = 1.0f;
}

/* func_L14_003F0F38 lives in the -g8 sibling file (it reaches a global through $gp). */
