#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "pvars/notak_path_gunner.h"
#include "pvars/destructible_machine.h"
#include "pvars/notak_wandering_creature.h"
#include "pvars/therm_water.h"
#include "game/render.h"


extern char *g_moby_l06_table __attribute__((sda));

extern u8 *g_group_l06_id_lists[];
extern int g_current_map_index;
extern unsigned char g_moby_group_flags[];
extern char *g_path_list[];
extern int actor_choose_path_goal(char *);
extern void trigger_linked_object(char *);
extern char g_effect_target_records[], g_hero_l06_position[];
extern char g_effect_items[], g_effect_models[], g_effect_data[], g_effect_aux_buffer[], g_effect_more_data[];
extern int g_effect_group_counts[] SDATA(D_L06_001B1858);
extern int g_effect_context_a SDATA(D_L06_001B187C);
extern int g_effect_context_b SDATA(D_L06_001B1880);
extern void effect_pool_clear(void);
typedef struct {
    int kind, count; char *items, *models, *data; int *states; char *aux, *more;
    int *a, *b; unsigned char *owner; void (*update)(void), (*callback)(void);
} Context;

/* Marks every actor in the object's group as alerted. */
void actor_alert_group(Moby *moby)
{
    char *moby_base;
    u8 *id_cursor;
    u8 *id_list;

    if (moby->group == MOBY_NO_GROUP)
        return;
    id_list = g_group_l06_id_lists[moby->group];
    if (id_list == 0)
        return;
    id_cursor = id_list;
    moby_base = g_moby_l06_table;
    for (;;) {
        Moby *other = moby_base + ((*(unsigned short *)id_cursor & 0x7FFF) << 8);

        if ((signed char)other->state >= 0) {
            if (other->oclass == 0xBBA /* moby class 3002 */) {
                *(int *)(other->pvars + 0x258) = 1;
            }
        }
        if (*(short *)id_cursor < 0)
            break;
        id_cursor += 2;
    }
}

extern int g_moby_l06_group_count;
extern char *g_path_record_table;
extern float g_creature_wander_time_a __attribute__((sda));
extern char g_str_notak_debug_a[];
extern char g_str_notak_debug_b[];
extern void STUB_printf(const char *, ...);
/* Alerts the actors in the object's group and tells its marker objects to light up. */
extern void actor_alert_group_and_markers(Moby *);
extern void moby_l06_explode_and_remove(char *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);

/* A Notak enemy's update (spawn-time setup, then the shared distance, target and ground
   checks). The fields are indexed through typed pointers so their MEMs are in-struct: the
   sda and table loads after the angle call may then move above the word stores, as in
   retail. The setup's store order is the one that gives retail's schedule and FP registers. */
#define B(o) (v[o])
#define H(o) (((short *)v)[(o) / 2])
#define I(o) (((int *)v)[(o) / 4])
#define F(o) (((float *)v)[(o) / 4])

void notak_enemy_update(Moby *moby)
{
    u8 *v = moby->pvars;
    int hit_result;

    if (moby->state == 0) {
        char *path_record;

        if (g_moby_l06_group_count < moby->group) {
            STUB_printf(g_str_notak_debug_a);
            STUB_printf(g_str_notak_debug_b);
            raise_kernel_trap();
        }
        moby->update_dist = 0x40;
        qcopy(v + 0x2E0, moby->position);
        F(0x324) = 1.0f;
        B(0x48) = FloatToInt(15.0f);
        B(0x4A) = FloatToInt(4.8f);
        H(0x88) = 0;
        B(0x60) = 8;
        I(0x98) = 3;
        F(0x108) = 0.5f;
        F(0x80) = 0.2f;
        F(0x84) = 0.2f;
        B(0x28) = 3;
        F(0x30) = 0.333f;
        F(0x8C) = 0.4f;
        F(0x100) = F(0x324) * 0.6f;
        F(0x134) = 0.05f;
        F(0x104) = F(0x324) * 0.5f;
        F(0x10C) = 0.5f;
        I(0x138) |= 0x80;
        F(0x110) = DEG(90);
        F(0x130) = DEG(30);
        F(0x1DC) = math_random_signed_float_range(18.0f, 22.0f) * DEG(1);
        B(0x1E8) = 7;
        B(0x1E9) = 6;
        H(0x1E2) = 120;
        H(0x1E4) = 180;
        F(0x1D4) = 3.0f;
        F(0x1D0) = g_creature_wander_time_a * PER_SEC(1);
        path_record = g_path_record_table + I(0x210) * 0x30;
        if (*(short *)(path_record + 0x30) != 0)
            I(0x13C) = **(int **)(path_record + 0x3C);
        F(0x328) = math_random_angle();
        if (I(0x214) != 0) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state((char *)moby, 9, 4);
            if (moby->next_seq != 10)
                anim_start_blended((char *)moby, 10, 0, 0);
        } else {
            moby_set_state((char *)moby, 1, 0);
            if (moby->next_seq != 0)
                anim_start_blended((char *)moby, 0, 0, 0);
        }
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_hero_l06_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
    hit_result = moby_apply_damage_to_object((char *)moby, (char *)(v + 0x50), 0);
    if (hit_result != 0) {
        actor_alert_group_and_markers(moby);
        if (hit_result >= 4)
            moby_l06_explode_and_remove((char *)moby);
    }
    if (moby->position[2] < 48.0f) {
        SetDeathBits(moby, 0, 3);
        part_spawn_explosion_with_sparks(moby, moby->position, -1, 1.0f, 13.0f);
        DeleteMoby(moby);
    } else if (moby->behavior != 3 && moby->behavior != 4) {
        H(0x314) = weapon_select_aim_target(moby, I(0x210), 16.0f, 0.0f, 0, 0);
    }
}

#undef B
#undef H
#undef I
#undef F

/* Walks the moby's group and sets the alert flag on every live enemy of class 3002 and the
   light-up flag on every live marker of class 3504. Does nothing if the moby has no group. */
void actor_alert_group_and_markers(Moby *moby)
{
    char *moby_base;
    u8 *id_cursor;
    u8 *id_list;

    if (moby->group == MOBY_NO_GROUP)
        return;
    id_list = g_group_l06_id_lists[moby->group];
    if (id_list == 0)
        return;
    id_cursor = id_list;
    moby_base = g_moby_l06_table;
    for (;;) {
        Moby *other = moby_base + ((*(unsigned short *)id_cursor & 0x7FFF) << 8);

        if ((signed char)other->state >= 0) {
            if (other->oclass == 0xDB0 /* moby class 3504 */) {
                *(short *)((int)other->pvars + 0x316) = 1;
            }
        }
        if ((signed char)other->state >= 0) {
            if (other->oclass == 0xBBA /* moby class 3002 */) {
                *(int *)(other->pvars + 0x258) = 1;
            }
        }
        if (*(short *)id_cursor < 0)
            break;
        id_cursor += 2;
    }
}

/* The id-list walks below read g_moby_l06_table as a bare symbol (a second name for the 4-byte
   `sda` pointer above, declared as a 12-byte array so the assembler keeps its loads absolute),
   while g_moby_l06_group_count is a plain int: its `.extern` comes last in the file, which leaves a load
   in a branch delay slot on $gp and every other load on `lui`/`lw`. */
extern unsigned char *D_L06_001B281C_base[3] __asm__("D_L06_001B281C") __attribute__((sda));
extern int g_moby_l06_group_count;
extern int g_game_l06_frame_counter;

/* Overlays for an owner (L06Obj) and the state block it points to (L06Cfg); only the fields the
   next two functions touch are named. */
typedef struct {
    char pad0[0x220];
    float vec[4];
    char pad1[0x324 - 0x230];
    float scale;
    float angle;
    float blend;
    int stamp;
} L06Cfg;


typedef struct {
    int a;
    int b;
} L06ColorPair;

extern void marker_draw_group(Moby *);
extern L06ColorPair g_marker_color_pairs[];

/* Advances the owner's pulse (the angle, then the blend it gives), tints the owner with the
   colour pair and, when its stamp is not the current one, refreshes every live class-0xDB0
   entity of its group (joint 0 position into +0x220, then the stamp) and queues
   marker_draw_group for the owner. */
void marker_update_pulse(Moby *self)
{
    NotakWanderingCreatureVars *vars = self->pvars;
    L06ColorPair colors = g_marker_color_pairs[0];
    unsigned short *id_cursor;
    Moby *entity;
    L06Cfg *entity_vars;
    float angle;
    float blend;

    angle = FastAddRotations(vars->angle, PER_SEC(DEG(720)));
    vars->angle = angle;
    blend = FastSin(angle) * 0.5f + 0.5f;
    vars->blend = blend;
    self->glow_color = FastTweenColor(colors.a, colors.b, blend);
    if (vars->stamp != g_game_l06_frame_counter) {
        for (id_cursor = (unsigned short *)g_group_l06_id_lists[self->group];
             self->group != 0xFF && self->group <= g_moby_l06_group_count && id_cursor != 0 &&
             ((id_cursor != 0 && (short)id_cursor[-1] >= 0) || id_cursor == (unsigned short *)g_group_l06_id_lists[self->group]);
             id_cursor++) {
            entity = (Moby *)(D_L06_001B281C_base[0] + ((*id_cursor & 0x7FFF) << 8));
            if (entity == 0)
                break;
            if (entity->in_view != 0) {
                if (entity->oclass == 0xDB0 /* moby class 3504 */) {
                    /* two tests, as retail has them: `!= 0xFE && != 0xFD` is folded into one */
                    if (entity->state != MOBY_FREE) {
                        if (entity->state != MOBY_DELETED) {
                            entity_vars = entity->pvars;
                            moby_transform_joint_point(entity, 0, &entity_vars->vec);
                            entity_vars->stamp = g_game_l06_frame_counter;
                        }
                    }
                }
            }
        }
        gfx_add_draw_callback_first((void *)marker_draw_group, self);
    }
}

/* g_marker_corner_vec is only used for its address, taken through $gp. g_marker_tween_colors is one 8-byte
   object: its first word is loaded in a branch delay slot (so on $gp), its second as a bare
   symbol, which is how retail loads the two colours. */
extern int g_marker_corner_vec __attribute__((sda));
extern int g_marker_tween_colors[2];

/* Draws a pulsing billboard for each live class 0xDB0 moby in the group except kinds 0xFD and
   0xFE. */
void marker_draw_group(Moby *self)
{
    unsigned short *id_cursor;
    unsigned short *id_list;
    Moby *entity;
    L06Cfg *entity_vars;
    float corner[4];

    if (self->group == 0xFF)
        return;
    id_list = (unsigned short *)g_group_l06_id_lists[self->group];
    if (id_list == 0)
        return;
    for (id_cursor = id_list; self->group != 0xFF && self->group <= g_moby_l06_group_count && id_cursor != 0 &&
                ((id_cursor != 0 && (short)id_cursor[-1] >= 0) || id_cursor == (unsigned short *)g_group_l06_id_lists[self->group]);
         id_cursor++) {
        entity = (Moby *)(D_L06_001B281C_base[0] + ((*id_cursor & 0x7FFF) << 8));
        if (entity == 0)
            break;
        if (entity->in_view != 0) {
            if (entity->oclass == 0xDB0 /* moby class 3504 */) {
                if (entity->state != MOBY_FREE) {
                    if (entity->state != MOBY_DELETED) {
                        entity_vars = entity->pvars;
                        FastVecScale(corner, &g_marker_corner_vec, entity_vars->scale);
                        transform_vector(corner, corner, &entity_vars->vec);
                        gfx_l00_draw_billboard_quad(corner,
                                          FastTweenColor(g_marker_tween_colors[0], g_marker_tween_colors[1],
                                                        entity_vars->blend),
                                          entity_vars->scale * 0.2f, 0.08f);
                    }
                }
            }
        }
    }
}

/* The level's three turn angles, in degrees (37, 41 and 70); the step below turns them into
   radians per frame. The first one is read through $gp, the other two absolutely. */
extern float g_ring_spin_speed_x __attribute__((sda));
extern float g_ring_spin_speed_y;
extern float g_ring_spin_speed_z;

extern void moby_init_between_points(u8 *, void *, void *);

/* Turns the owner's three angles by the level's step, then walks the owner's eight records:
   each gets a fresh object, scaled and blended against the owner's own axes. `axes` is the
   scratch area euler_rotation_basis fills; its first vector is the one the objects are given. */
/* Spins a ring of eight objects around the owner by turning its three angles each frame. */
void object_ring_spin_update(Moby *moby)
{
    float axes[12];
    float v0[4];
    float v1[4];
    DestructibleMachineVars *vars = moby->pvars;
    char *point_ptr = vars->directions;
    char *obj_ptr = vars->effects;
    char *center = moby->position;
    float step = DEG_PER_SEC(1);
    float one = 1.0f;
    int i;

    *(float *)((char *)((u8 *)vars) + 0x120) = FastAddRotations(vars->unk_120[0], g_ring_spin_speed_x * step);
    *(float *)((char *)((u8 *)vars) + 0x124) = FastAddRotations(vars->unk_120[1], g_ring_spin_speed_y * step);
    vars->unk_120[2] = FastAddRotations(vars->unk_120[2], g_ring_spin_speed_z * step);
    euler_rotation_basis(axes, &vars->unk_120[0]);
    for (i = 7; i >= 0; i--) {
        matrix_mul_vec3(v0, point_ptr, axes);
        point_ptr += 0x10;
        FastVecScale((char *)v0, (char *)v0, 3.0f);
        FastVecScale((char *)v1, (char *)v0, PER_SEC(200));
        FastVecAdd((char *)v0, (char *)v0, center);
        FastVecAdd((char *)v1, (char *)v1, center);
        v0[3] = one;
        v1[3] = 2.0f;
        moby_init_between_points(*(u8 **)obj_ptr, v0, v1);
        obj_ptr += 4;
    }
}

/* Sets up the path follower the first time, then handles its hits and keeps its turning in step. */
int follower_init_and_check_hits(Moby *moby)
{
    NotakPathGunnerVars *vars = moby->pvars;
    int hit_result, old_mode;
    if (moby->state == 0) {
        if ((g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 0x80) && vars->unk_33C) return 1;
        vars->shot_count = 0;
        moby->flags |= 0x800;
        vars->sound = -1;
        vars->reaction.behavior = 3;
        ((char *)vars)[0x70] = 7; ((char *)vars)[0x71] = 5; ((char *)vars)[0x72] = 6; ((char *)vars)[0x76] = 6; ((char *)vars)[0x77] = 6;
        vars->reaction.speed = PER_SEC(6);
        vars->reaction.rise_speed = 0;
        vars->reaction.gravity = PER_SEC_SQ(15);
        vars->reaction.fall_gravity = PER_SEC_SQ(30);
        vars->reaction.drag = PER_SEC_SQ(15);
        vars->reaction.radius = 2.5f; vars->reaction.height = 0;
        vars->reaction.bounce = .4f;
        ((char *)vars)[0xCC] = 4; ((char *)vars)[0xCD] = 8; ((char *)vars)[0xCE] = 4; ((char *)vars)[0xCF] = 8;
        ((char *)vars)[0xD2] = 4; ((char *)vars)[0xD3] = 8; ((char *)vars)[0xD4] = 0; ((char *)vars)[0xD6] = 1;
        vars->shot_speed = vars->info.damage;
        ((char *)vars)[0x28] = 3;
        vars->info.aim_height = 0; vars->start_behavior = 0; vars->desired = 0;
        qzero(vars->movement);
        qcopy(vars->goal, g_path_list[vars->current_path] + 0x10);
        moby_set_state((char *)moby, 1, 0);
        if (moby->next_seq != 1) anim_start_blended((char *)moby, 1, 0, 0);
        moby->update_dist = 0x80; moby->draw_dist = 0x80;
        path_l01_compute_segment_lengths(g_path_list[vars->current_path]);
        path_l01_compute_segment_lengths(g_path_list[vars->path]);
        FastMemSet(&vars->joint1_turn, 0, 0x80);
    }
    vars->start_behavior = actor_choose_path_goal((char *)moby);
    moby->scale = moby->pclass->scale;
    old_mode = moby->behavior;
    hit_result = moby_apply_damage_to_object((char *)moby, &vars->reaction, 0);
    if (hit_result) {
        trigger_linked_object((char *)moby);
        if (hit_result < 4) PlayMobySound(2, 0, (char *)moby);
        if (old_mode == 1) vars->attack_delay = math_random_int_range(300, 360);
        if ((unsigned int)(hit_result - 4) < 2) moby_set_state((char *)moby, 8, -1);
    }
    if (vars->reaction.flags & 3) moby->collision = 0;
    moby_bob((char *)moby, &vars->pad_27C[4], &vars->pad_27C[8], .3f, .02327106148f, -1);
    moby_wobble((char *)moby, &vars->pad_27C[12], &vars->pad_27C[16], .1047197655f, .005235988647f, .006108653265982866f);
    return 0;
}

/* Runs a group of effect objects for the owner: sets them up, updates each step and hides them when the hero is too close. */
void effect_group_update(Moby *moby)
{
    ThermWaterVars *vars;
    Context context;
    float position[4];
    int count, id, allowed;
    Moby *player = g_hero.ship_moby;
    if (player && player->oclass == 0x45 /* moby class 69 */ && player->state != MOBY_FREE && player->state != MOBY_DELETED && g_hero.state.current == HERO_STATE_RIDE) return;
    vars = moby->pvars;
    if (!vars) return;
    count = 1;
    if (vars->unk_18 != -1) count = g_effect_group_counts[vars->unk_18];
    count += vars->unk_10;
    context.kind = 48; context.count = count;
    context.a = &g_effect_context_a; context.b = &g_effect_context_b;
    context.items = g_effect_items; context.models = g_effect_models; context.data = g_effect_data;
    context.states = g_effect_group_counts; context.aux = g_effect_aux_buffer; context.more = g_effect_more_data;
    context.update = effect_pool_clear; context.callback = gfx_add_draw_callback_third;
    context.owner = moby;
    if (vars->unk_14 == 0 && vars->unk_18 != -1) {
        char *firstTarget = g_effect_target_records + vars->sound * 0x70;
        if (*(unsigned char **)(firstTarget + 0x88) != moby || *(unsigned char *)(firstTarget + 0x74) == 0)
            vars->sound = snd_start_in_slot(20, 4, (char *)moby);
    } else {
        id = vars->sound;
        if (id != -1) {
            char *secondTarget = g_effect_target_records + id * 0x70;
            if (*(unsigned char **)(secondTarget + 0x88) == moby && *(unsigned char *)(secondTarget + 0x74)) snd_stop_voice(id);
        }
        vars->sound = -1;
    }
    switch (moby->state) {
    case 0:
        water_init_object(&context);
        water_add_splash_entry((char *)moby, vars->unk_34);
        if (vars->cuboid_index != -1) {
            int alpha = 255;

            moby->update_dist = alpha;
        }
        /* fall through */
    case 1:
        water_update_controller(&context);
        break;
    case 2:
        water_advance_controller_state(&context);
        if (math_fabs(moby->position[2] - vars->unk_2C) <= 2 && vars->unk_18 != -1)
            math_step_value_toward_target(&moby->position[2], &vars->rise_velocity, vars->unk_2C, .0016666667070239782f, .0016666667070239782f, .10000000894f);
        break;
    }
    water_update_ripple_patches(&context);
    if (vars->cuboid_index != -1 && !IsPointInCuboid(g_hero_l06_position, vars->cuboid_index)) {
        allowed = 1;
        if (*(int *)(g_hero_l06_position + 0x2C0)) {
            qcopy(position, g_hero_l06_position);
            position[2] = *(float *)vars;
            if (IsPointInCuboid((char *)position, vars->cuboid_index)) allowed = 0;
        }
        if (allowed) {
            for (id = vars->unk_10; id < context.count; ++id)
                *(short *)(context.items + id * 0x1190 + 0x1E) = 0;
        }
    }
}
