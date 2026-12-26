#include "common.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "pvars/path_follower_ai.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/armed_enemy.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
extern void AttachManipulator(struct Moby *moby, u32 joint_id, struct Manipulator *part);
extern void DeleteMoby(void *object);
extern void moby_copy_joint_transform_to_object(struct Moby *source, struct Moby *dest, int joint_index,
    int flip_mask);
extern float moby_get_anim_value(struct Moby *moby);
extern void moby_set_anim_type_three(void *moby, int unused_a1, int unused_a2);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);
extern void *moby_spawn_scaled_effect(void *data, float scale);
extern int moby_step_controller(struct Moby *self, void *target, float amount);
#include "game/math.h"
extern void part_emit_sparkle(struct Moby *moby);
extern void part_l00_spawn_impact_burst(struct Moby *moby, void *velocity, void *normal);
extern void part_queue_moby_for_glow(void *, int, void *);
extern void part_spawn_big_explosion(struct Moby *object, void *direction, void *axis);
extern struct Moby *part_spawn_flying_fragment(struct Moby *source, int oclass, void *position, void *rotation,
    int life, int flags, void *velocity, void *spin, void *bsphere, float gravity);
extern void part_spawn_random_bubble(struct Moby *moby);
extern struct Particle *part_spawn_water_drop(void *position, void *velocity, int mode, int frames);
extern void part_steer_effect_direction(int, void *, int);
extern int GetCollHitMaterial(void);
extern void UpdateEquipmentPieces(struct Moby *object);
extern void get_moby_color(void *, void *, void *, void *);
extern void reflect_vector(void *, void *, void *);
extern void set_moby_color(void *, int, int, int);
#include "game/collision.h"
#include "game/render.h"
extern void anim_start_blended(struct Moby *object, int animation, int frame, int rate);
extern void anim_start_startup_animations(void);
#include "game/ui.h"
#include "game/audio.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} DebrisVars;

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_l02_model_id __attribute__((sda));
extern int g_ripple_l02_x __attribute__((sda)), g_ripple_l02_y __attribute__((sda));
extern CollisionHit g_collision_l02_result;
extern WeaponRow g_weapon_l02_table[];
extern int CollLine(void *, void *, int, void *, void *);
extern void RippleDisturb(int, int, int, float, float, float, float);


extern void joint_turn_set_cheat_scale(char *, char *, int, int, float);

extern int coll_sweep_from_object(char *, void *, float, int, float, float, int, int, int);


extern void func_31E2E8(char *, int, int);

extern void func_315578(char *, int, void *);

extern void func_2F2A78(void *, void *);

extern void func_2EF388(char *, char *, char *, char *, int);

extern void armed_enemy_release_held_object(Moby *, VecQuad *);

extern void enemy_release_effect_record(char *);

extern void func_3FC1B0(char *, int);

extern void func_315348(char *, char *);

extern void func_2F1CC8(char *, int, int);

extern void func_316220(char *);

extern void func_3152D0(char *, int, char *);


extern void func_32B068(char *, int, char *, int, float, float, float, float);

extern void func_3FC248(char *, int, int);

extern void func_40D7B8(char *, int, void *);

extern int armed_enemy_has_partner_in_group(char *);

extern float func_2F2168(char *, char *, float);

extern float func_2F2648(float, float);

extern float func_2F30E8(float, float);

extern int func_31E770(int);

extern void func_332710(float, float, float, float);


/* Stores the quadword the caller passes into the record at +0xF0. */
/* path_enemy_start_fall is a near miss: nonmatching/levels/func_L02_003CADA8.c */
/* Stores the quadword the caller passes into the record at +0xB0. */
/* platform_start_fall is a near miss: nonmatching/levels/func_L02_003D01F0.c */
/* Callers also supply a candidate pointer; this predicate only inspects arg0. */
/* Tells whether the enemy is holding its extra object and is in one of its attack states. */
int armed_enemy_is_holding_in_attack(Moby *self, void *candidate) {
    int result = 0;
    if ((int)((ArmedEnemyVars *)self->pvars)->child != 0) {
        unsigned char state_byte = self->state;
        if (state_byte == 0x13 || state_byte == 4 || self->behavior == 4 ||
            state_byte == 0x10 || state_byte == 0x11 || state_byte == 0x12)
            result = 1;
    }
    return result;
}

/* Walks the enemy along its path toward a point and turns it to face the way it is going. Returns the path result. */
int enemy_follow_path_toward_point(Moby *self, int target_point) {
    float turn_angle;
    PathFollowerAiVars *state = self->pvars;
    int result = ComputeRegionRouteHeading(self->position, target_point, &turn_angle, state->route_nodes, state->route_length,
                              &state->route_node, &state->route_next, 0.0f, state->move.radius);
    moby_step_controller(self, target_point, turn_angle);
    return result;
}

/* Sends the enemy back to its idle pose, with or without its held object. */
void armed_enemy_return_to_idle(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    if ((int)(void *)state->child != 0) {
        moby_set_state(self, 4, 2);
        if (self->next_seq != 0)
            anim_start_blended(self, 0, 0, 0xA);
    } else {
        moby_set_state(self, 5, 2);
        if (self->next_seq != 1)
            anim_start_blended(self, 1, 0, 0xA);
    }
}

/* End-of-frame upkeep for the enemy: counts timers, moves the held object and checks for hits. */
void armed_enemy_finish_frame(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    FastDecTimer((short *)&state->timer);
    if (self->state_time < 0xFFFF)
        (self->state_time)++;
    if ((int)(void *)state->child != 0) {
        moby_copy_joint_transform_to_object(self, (void *)state->child, 2, 0);
        state->child->flags &= 0xFFFD;
    }
    joint_turn_set_cheat_scale(self, &state->joint4_turn, 4, 1, 3.5f);
    coll_sweep_from_object(self, self->position, 1.5f, 0x4000000, 1.0f, 1.0f, 0, 1, 0);
}

extern void refresh_moby_spatial_bounds(char *);

/* Creates the extra object (moby class 2520) the enemy carries and copies the enemy's settings to it. */
void armed_enemy_spawn_held_object(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    state->child = CreateMoby(0x9D8 /* moby class 2520 */);
    if ((void *)state->child != 0) {
        state->child->update_dist = self->update_dist;
        state->child->draw_dist = (u16)self->draw_dist;
        state->child->in_view = 1;
        state->child->light =
            *(unsigned long long *)&self->light;
        refresh_moby_spatial_bounds((void *)state->child);
        state->child->collision = 0;
        *(int *)(state->child->pvars + 0x3C) = 1;
    }
}

typedef struct {
    float x, y, z, w;
    float pad[4];
} L02_Record20;

typedef struct {
    float x, y, z, w;
    float pad[12];
} L02_Record40;

/* sda in this -G0 unit gives retail's macro load (`lui $r,%hi ; lw $r,%lo($r)`, one register); a plain
   declaration splits it into two registers and interleaves the loads. */
extern L02_Record20 *g_sky_records __attribute__((sda));

extern L02_Record20 *g_sky_records_end __attribute__((sda));

extern L02_Record40 *g_sky_wide_records __attribute__((sda));

extern int g_sky_wide_record_count __attribute__((sda));

/* Walks the two record tables and shifts each record's x by one period (2000, and 2048000 for the
   second table, whose limit is scaled by 1024): down while x > 0 for the records on the flagged side
   of the limit (z below it when flag is set), up while x < 0 for the others. */
/* Shifts the sky and track records sideways by one full period so they wrap around, depending on which side of the limit they are on. */
void sky_shift_records_by_period(int flag, float limit) {
    L02_Record20 *record;
    int i;

    for (record = g_sky_records; record != g_sky_records_end; record++) {
        int flagged = record->z < limit ? flag : !flag;

        if (flagged) {
            if (record->x > 0.0f)
                record->x -= 2000.0f;
        } else {
            if (record->x < 0.0f)
                record->x += 2000.0f;
        }
    }
    limit *= 1024.0f;
    for (i = 0; i < g_sky_wide_record_count; i++) {
        L02_Record40 *wide_record = &g_sky_wide_records[i];
        int flagged = wide_record->z < limit ? flag : !flag;

        if (flagged) {
            if (wide_record->x > 0.0f)
                wide_record->x -= 2048000.0f;
        } else {
            if (wide_record->x < 0.0f)
                wide_record->x += 2048000.0f;
        }
    }
}

/* Multiplies two 3x3 rotation matrices and keeps the fourth column of the result unchanged. */
ASM_FUNC("asm/levels", func_L02_002F2B88);

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    u32 p68;
    u8 pad6C[0xAA - 0x6C];
    s16 type;
} L02_Mob;


extern MobList g_mob_list;

/* sda in this -G0 unit gives the bare-symbol load: retail has it as `lui`/`lw` after the loop and,
   as the filler of the first branch's delay slot, as the one-instruction `$gp` form gas makes of
   it there. */
extern int g_current_map_index __attribute__((sda));


extern void cutscene_draw_intro_overlays(void *);

/* Walks the level's list of mobs (the same walk as level_update_mob_list_by_type): the ones of type 0xE29 get
   the 0x800 flag, the ones of type 0xD54 are handed to UpdateEquipmentPieces and the ones of type 0xFA0
   that hold a 0x68 pointer give that pointer's block (from +0xC) to math_store_angle_update_result; the 0xD54
   test reads the type without the null check, as retail does. When the game state is 2 and the
   list's word at +0x30 is 2 as well, it then queues cutscene_draw_intro_overlays. */
/* Goes through every moby in the level and flags, updates or sets up the special ones, then queues the intro overlay. */
void level_update_moby_list_effects(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_mob_list.count; i++) {
        L02_Mob *mob = g_mob_list.mobs[i];

        if (mob != 0 && mob->type == 0xE29 /* moby class 3625 */)
            mob->flags |= 0x800;
        if (mob->type == 0xD54 /* moby class 3412 */)
            UpdateEquipmentPieces(mob);
        if (mob != 0 && mob->type == 0xFA0 /* moby class 4000 */ && mob->p68 != 0)
            math_store_angle_update_result(mob, (u8 *)mob->p68 + 0xC, 0x80AAAAD2, 0x80396464, 0.0610865355f);
    }
    if (g_current_map_index == 2 && g_mob_list.mode == 2)
        gfx_add_draw_callback_first(cutscene_draw_intro_overlays, 0);
}

/* Projects the sky effects to the screen and submits them for drawing. */
ASM_FUNC("asm/levels", func_L02_00364A18);

ASM_FUNC("asm/levels", func_L02_00364D3C);

/* Moves a flying piece of debris, makes sparks where it hits a wall and then breaks it up. */
void debris_update_with_sparks(Moby *moby) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    DebrisVars *vars = moby->pvars;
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
        (&g_weapon_l02_table[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_ripple_l02_x, g_ripple_l02_y, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->unk_14 = 1;
            vec_clear_128(vars);
            vars->unk_08 = -0.025000002f;
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_collision_l02_result.point.f[2];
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
            CollisionHit *collision = &g_collision_l02_result;
            Moby *model;
            Moby *hit;
            hit = collision->moby;
            if (hit) {
                CollisionHit *reread;
                if ((hit != g_hero.moby && hit->oclass != 0xC0) || vars->timer <= 0x121) {
                    reread = &g_collision_l02_result;
                    model = reread->moby;
                    if (((int)model->update) != g_debris_l02_model_id || model->oclass == 0x336) {
                        moby->command = 1;
                        qcopy(moby->position, &reread->point);
                        reflect_vector(&frame.velocity, vars, &reread->normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                        vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
                    }
                }
            } else {
                if (collision->surface >= 1) {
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
        effect_slot_free(vars->unk_1C);
        part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
    }
}

/* Moves a flying piece of debris and breaks it up when it hits something or has bounced too often. */
void debris_l02_update(Moby *moby) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    DebrisVars *vars = moby->pvars;
    char *position = moby->position;
    Moby *hit;
    CollisionHit *collision;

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
    frame.packet.damage = (&g_weapon_l02_table[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    (vars->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        collision = &g_collision_l02_result;
        hit = collision->moby;
        if (hit) {
            CollisionHit *reread;
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != 0xC0) || vars->timer < 0x122) {
                reread = &g_collision_l02_result;
                model = reread->moby;
                if (((int)model->update) != g_debris_l02_model_id || model->oclass == 0x336) {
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
            collision = &g_collision_l02_result;
            if (collision->surface > 0) {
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
        effect_slot_free(vars->unk_1C);
        if (vars->unk_14 < 20)
            part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(moby, &frame.velocity, &frame.normal);
    }
}

extern u16 *g_entity_group_lists[];

/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it in this -G0 unit. */
extern u8 *g_moby_l02_pool[] __attribute__((sda));
extern int g_group_max_index[] __attribute__((sda));

/* Returns the first entity of the group's id list whose state byte is 0x17, or 0. */
u8 *group_find_entity_in_state(int group) {
    u16 *entry;
    Moby *entity;

    for (entry = g_entity_group_lists[group];
         (u8)group != 0xFF && group <= g_group_max_index[0] && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == g_entity_group_lists[group]);
         entry++) {
        entity = g_moby_l02_pool[0] + ((*entry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        if (entity->state == 0x17)
            return entity;
    }
    return 0;
}

/* Resets the actor's aim record and hands its descriptor to the object system. */

extern void part_spawn_dust_pairs(char *, int);

extern void armed_enemy_drop_held_and_reset(Moby *, int, int);

extern void armed_enemy_find_partner(char *);

extern char g_camera_l02_position;


/* Picks the idle variant the actor should play, from its distance and heading. */
/* Starts a close-range attack when the target is near and in front. Returns 1 if an attack began. */
int armed_enemy_try_close_attack(Moby *object) {
    ArmedEnemyVars *state = object->pvars;
    float dist;
    float ang;

    if (armed_enemy_has_partner_in_group(object) != 0)
        return 0;
    dist = 100.0f;
    ang = 1.0f;
    if (state->partner != 0) {
        dist = vec_distance_xy(object->position, ((char *)state->partner) + 0x10);
        ang = fast_arc_tan(*(float *)(((char *)state->partner) + 0x10) - object->position[0],
                            *(float *)(((char *)state->partner) + 0x14) - object->position[1]);
    }
    if (dist < 4.0f) {
        if (FastDiffRots(ang, object->rot[2]) < 0.26179942f) {
            if (math_random_int_below(5) == 0) {
                moby_set_state(object, 0xC, 5);
                if (object->next_seq != 7)
                    anim_start_blended(object, 7, 0, 0xA);
            } else if ((int)(void *)state->child != 0) {
                moby_set_state(object, 0x12, 6);
                if (object->next_seq != 0xD)
                    anim_start_blended(object, 0xD, 8, 0xF);
            } else {
                moby_set_state(object, 0xF, 6);
                if (object->next_seq != 0xA)
                    anim_start_blended(object, 0xA, 8, 0xF);
            }
            return 1;
        }
    }
    return 0;
}

/* Chooses the variant the actor plays from how far along the path it has come. */
void armed_enemy_update_attack_variant(Moby *object) {
    float start[4], end[4], closest[4], remaining[4], span[4];
    ArmedEnemyVars *state;
    float time, fraction;

    time = moby_get_anim_value(object);
    state = object->pvars;
    if (19.0f <= time && time <= 31.0f) {
        moby_transform_joint_to_world(object, 0, start);
        moby_transform_joint_to_world(object, 1, end);
        coll_project_point_on_segment(closest, start, end, ((char *)state->partner) + 0x10);
        FastVecSub(remaining, closest, end);
        FastVecSub(span, start, end);
        fraction = FastVecLength(remaining);
        fraction /= FastVecLength(span);
        if (fraction < 0.0f)
            fraction = 0.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        if (coll_sweep_from_object(object, closest, fraction * 0.35f + 0.15f, 0x10001, (float)state->info.damage, 1.0f, 0, 1, 0) &&
            state->unk_2F8 == 0) {
            PlayMobySound(5, 0, object);
            state->unk_2F8 = 1;
        }
        coll_sweep_from_object(object, end, 0.5f, 0x10001, (float)state->info.damage, 1.0f, 0, 1, 0);
    }
}


/* `sda` on an array of unknown size: each use is a fresh absolute `lui`/`addiu`, as retail has
   it, where a plain declaration is kept in a saved register across the calls. */
extern char g_zero_l02_vector[] __attribute__((sda));

/* When the actor is drawn and still holds its sub-object, builds a vector from 0.1 and 1/6,
   offsets it by the vector at g_zero_l02_vector and passes both to part_spawn_flying_fragment with the
   sub-object's +0x10 and +0xF0 records; then releases the sub-object in every case. The
   caller's quadword is copied to the stack (as retail does) and not read again. */
/* Lets go of the object the enemy holds: spawns a small burst for it and frees it. */
void armed_enemy_release_held_object(Moby *self, VecQuad *pos) {
    ArmedEnemyVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(VecQuad *)copy = *pos;
    if (self->in_view != 0 && (void *)state->child != 0) {
        vec_random_direction((char *)vec, 0.10000000894069672f, 0.16666667163372040f);
        FastVecAdd(vec, vec, g_zero_l02_vector);
        part_spawn_flying_fragment(self, 0x9D8, state->child->position, state->child->rot,
                    0, 0, vec, g_zero_l02_vector, g_zero_l02_vector, 0.0027777778450399637f);
    }
    DeleteMoby((void *)state->child);
    state->child = 0;
}

/* Brings the actor into its armed state and re-registers its sub-object. */
void armed_enemy_setup(Moby *self, int delay) {
    ArmedEnemyVars *state = self->pvars;

    state->unk_2F6 = 0;
    state->info.health = (float)state->info.max_health;
    func_332710(0.0055555556900799274f, 0.10333333909511566f, 0.0034906589426100254f,
                0.41887909173965454f);
    moby_set_state(self, 3, 1);
    if (self->next_seq != 0)
        anim_start_blended(self, 0, 0, 0xA);
    self->collision = self->pclass->collision;
    state->reaction.phase = 0;
    state->info.morph = 1;
    self->unk_7F = 0;
    self->in_view = 1;
    self->flags = (self->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    armed_enemy_spawn_held_object(self);
    state->delay = delay;
    state->reaction.flags = 0;
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(self, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                    state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
    if ((void *)state->child != 0) {
        int red, green, blue;

        get_moby_color(self, &red, &green, &blue);
        set_moby_color((void *)state->child, red, green, blue);
    }
}


extern void part_spawn_masked_debris(char *, int, char *, float, float, float, float, int);


/* Re-arms the actor: passes a copy of its sub-object's +0x10 quadword to armed_enemy_release_held_object and,
   while the effect record at +0x290 is not yet set up (byte +0x291 clear), resets and registers
   it, scales it by 0.0001 and starts the effect; then clears the word at +0x98. A clear flag1
   also calls moby_set_anim_type_three; a clear flag2 hands enemy_release_effect_record to part_queue_moby_for_glow,
   otherwise enemy_release_effect_record runs at once. */
/* Puts the enemy down: drops its held object, shrinks its effect and hides it. */
void armed_enemy_drop_held_and_reset(Moby *self, int flag1, int flag2) {
    ArmedEnemyVars *state = self->pvars;
    float vec[4];

    if ((void *)state->child != 0) {
        *(VecQuad *)vec = *(VecQuad *)state->child->position;
        armed_enemy_release_held_object(self, (VecQuad *)vec);
    }
    if (state->joint3_part.attached == 0) {
        FastMemSet(&state->joint3_part, 0, 0x40);
        AttachManipulator(self, 3, &state->joint3_part);
        state->joint3_part.scale[0] = state->joint3_part.scale[1] = state->joint3_part.scale[2] = 0.0001f;
        state->joint3_part.scale_on = 1;
        vec_random_direction((char *)vec, 0.016666668f, 0.050000004f);
        part_spawn_masked_debris(self, 0x20, (char *)vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    self->collision = 0;
    if (flag1 == 0)
        moby_set_anim_type_three(self, 0, -1);
    if (flag2 == 0)
        part_queue_moby_for_glow(self, 0, enemy_release_effect_record);
    else
        enemy_release_effect_record(self);
}


/* Same body as actor_pick_approach_point, with this function's own callees. */
/* Picks a random spot a few steps away from the target point for the enemy to walk to. */
void armed_enemy_pick_point_near_target(Moby *self, char *target_point) {
    ArmedEnemyVars *state;
    float angle;
    float radius;

    angle = fast_arc_tan(self->position[0] - *(float *)target_point,
                          self->position[1] - *(float *)(target_point + 4));
    angle += math_random_float_range(-0.78539824f, 0.78539824f);
    radius = math_random_float_range(-2.0f, 2.0f) + 8.0f;
    state = self->pvars;
    qcopy(state->goal, target_point);
    state->goal[0] += radius * FastCos(angle);
    state->goal[1] += radius * FastSin(angle);
}
