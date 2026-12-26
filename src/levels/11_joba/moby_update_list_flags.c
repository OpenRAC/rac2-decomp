#include "include_asm.h"
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaShotVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} JobaShotVars;

extern unsigned char g_bouncing_weapon_index;
extern void FastVecScale(void *, void *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern void part_spawn_random_bubble(void *);
extern void part_l00_spawn_impact_burst(void *, void *, void *);

typedef struct { char pad[0x18]; char *hit; int count; Vec4 point; char gap[0x10]; Vec4 normal; } Collision;
extern u8 g_item_slot_to_record[];
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_shot_l11_model_id __attribute__((sda));
extern int g_shot_ripple_x __attribute__((sda)), g_shot_ripple_y __attribute__((sda));
extern Collision g_collision_l11_result;
extern WeaponRow g_item_l11_record_table[];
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


/* func_L11_002DE9E0 is in the sibling file L11_002DE9E0-decider.c (its own profile). */




typedef struct {
    unsigned char pad00[0x30];
    int mode;
    unsigned char pad34[0x44 - 0x34];
    short count;
    unsigned char pad46[0x18C - 0x46];
    Moby *mobs[1];
} MobList;

extern MobList ref_L11_0030F060_00;
extern int g_current_map_index __attribute__((sda));
extern void anim_start_startup_animations(void);
extern void UpdateEquipmentPieces(void *);
extern void math_store_angle_update_result(void *, void *, int, int, float);
extern void gfx_add_draw_callback_first(void *, void *);
extern void level_start_progress_cue(void *);

/* Walks the level's list of mobs like func_L02_00300CE8; when the game state is 0xB and the
   list's word at +0x30 is 2 it queues func_L11_0030ED58. */
/* Goes through all the objects in the level every frame and flags or updates a few special
   kinds, such as the TV screens. */
void moby_update_list_flags(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < ref_L11_0030F060_00.count; i++) {
        Moby *mob = ref_L11_0030F060_00.mobs[i];

        if (mob != 0 && mob->oclass == 0xE29 /* moby class 3625 */)
            mob->flags |= 0x800;
        if (mob->oclass == 0xD54 /* moby class 3412 */)
            UpdateEquipmentPieces(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && (unsigned int)mob->pvars != 0)
            math_store_angle_update_result(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.0610865355f);
    }
    if (g_current_map_index == 0xB && ref_L11_0030F060_00.mode == 2)
        gfx_add_draw_callback_first(level_start_progress_cue, 0);
}



extern void FastVecSub(void *, void *, void *);
extern int coll_update_controller(char *, char *, void *);

/* Checks a movement from an object toward a point, using the vector between them. */
int coll_check_move_to_point(Moby *moby, void *destination)
{
    char *position = moby->position;
    float offset[4];

    FastVecSub(offset, destination, position);
    return coll_update_controller(moby, position, offset);
}



/* func_L11_00396DC8 is in L11_002DE9E0-g8.c ($gp tuning reads). */

/* func_L11_003973F8 is matched in its own unit, src/levels/11_joba/moby_spawn_linked.c (-frac2-qcopy -frac2-qcopy-barrier). */

/* func_L11_003974A8 is in L11_002DE9E0-g-g8.c (-G8 -g: line labels give retail's pre-div.s padding). */

/* func_L11_003982F0 is in L11_002DE9E0-g8.c ($gp tuning reads). */

/* func_L11_003983F0 is in L11_002DE9E0-effect.c (G8, absolute flag accesses). */

/* Moves a shot, checks what it hits, and when it hits something it bounces or explodes
   with sparks. */
void shot_update_with_sparks(Moby *moby) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    JobaShotVars *vars = moby->pvars;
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
    frame.packet.source = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_item_l11_record_table[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->unk_08 < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_shot_ripple_x, g_shot_ripple_y, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.025000002f;
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_collision_l11_result.point.f[2];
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
            Collision *collision = &g_collision_l11_result;
            char *hit, *model;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit != g_hero.moby && *(short *)(hit + 0xAA) != MOBY_CLASS_BOMB_GLOVE) || vars->timer <= 0x121) {
                    reread = &g_collision_l11_result;
                    model = reread->hit;
                    if (*(int *)(model + 0x64) != g_shot_l11_model_id || *(short *)(model + 0xAA) == 0x336) {
                        moby->command = 1;
                        qcopy(moby->position, &reread->point);
                        reflect_vector(&frame.velocity, vars, &reread->normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                        vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                    }
                }
            } else {
                if (collision->count >= 1) {
                    moby->command = 1;
                    qcopy(moby->position, &collision->point);
                    reflect_vector(&frame.velocity, vars, &collision->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        moby->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (moby->command) {
        table_clear_entry_flag(vars->unk_1C);
        part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
    }
}

/* Moves a shot and checks what it hits; on a hit it picks a small or big explosion based
   on its age. */
void shot_update_explode(Moby *moby) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    JobaShotVars *vars = moby->pvars;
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
    frame.packet.source = moby;
    frame.packet.flags = 0x830000;
    if (vars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_item_l11_record_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    (vars->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        collision = &g_collision_l11_result;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit != g_hero.moby && *(short *)(hit + 0xAA) != MOBY_CLASS_BOMB_GLOVE) || vars->timer < 0x122) {
                reread = &g_collision_l11_result;
                model = reread->hit;
                if (*(int *)(model + 0x64) != g_shot_l11_model_id || *(short *)(model + 0xAA) == 0x336) {
                    moby->command = 1;
                    {
                        void *source = &reread->point;
                        void *dest = moby->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars, &reread->normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                    vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                }
            }
        } else {
            collision = &g_collision_l11_result;
            if (collision->count > 0) {
                moby->command = 1;
                qcopy(position, &collision->point);
                reflect_vector(&frame.velocity, vars, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->timer)) {
        moby->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, vars);
    }
    if (moby->command) {
        table_clear_entry_flag(vars->unk_1C);
        if (vars->unk_14 < 20)
            part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(moby, &frame.velocity, &frame.normal);
    }
}


