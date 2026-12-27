#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "units.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "pvars/elevator_platform.h"
#include "pvars/flying_away.h"
#include "pvars/swinging_mover.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/particles.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPartSpawnVars {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s32 unk_84;
} AranosPartSpawnVars;

extern int g_current_map_index;

extern int g_vram_zbuffer_address;

extern int g_sky_shell_heights_l14 __attribute__((sda));

extern Moby *g_moby_pool_start_l14 __attribute__((sda));

extern char g_level_record_source[];


extern void level_init_record_table();


extern void path_set_link_blocked_flag();


extern void moby_forward_transform_to_handler();


extern void gfx_draw_flipbook_billboard();

extern int g_fading_quad_texture __attribute__((sda));


extern void coll_reset_box_record(char *a);

extern float g_flying_away_speed __attribute__((sda));

extern float g_flying_away_rate __attribute__((sda));

extern float g_flying_away_scale __attribute__((sda));

/* This unit is built with -G8: these two bodies reach a global through $gp. */

/* Sets up the level's scene at load time and starts the sound and graphics registers. */
void level_init_scene(void) {
    gfx_resident_table_reset();
    g_sky_shell_heights_l14 = (int)g_level_record_source;
    if (g_current_map_index == LEVEL_ARANOS_PRISON) {
        level_init_record_table();
    } else {
        gfx_update_all_view_transforms();
    }
    gfx_link_packet_chain();
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_ZBUF, GS_ZBUF_24(g_vram_zbuffer_address));
}

extern int moby_count_used_child_slots(char *);
extern void moby_wake_children(char *);
extern void moby_place_from_group_matrices(char *, float);
extern void moby_clear_dead_linked(char *);

/* Updates moby class 2788 (no label yet): a door-like part that swings between two positions. */
/* A two-position mover. State 0 stores its two end points (which one is the current
   position depends on word 0x70) and each linked entity's distance to them; state 1 waits on
   IsPointInCuboid; states 3 and 4 re-arm the timer at 0x8C and, once hero_is_current_selected_id says so
   or the player has moved to the other side of the object, start the turn (states 5 and 6),
   which steps moby_place_from_group_matrices until the angle at 0x80 reaches 0 or pi/2 and then stops the
   object's sound. */
void swinging_mover_update(Moby *self)
{
    float pos[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float movement[4] __attribute__((aligned(16)));
    float offset_from_pivot[4] __attribute__((aligned(16)));
    float end_offset_from_pivot[4] __attribute__((aligned(16)));
    SwingingMoverVars *vars = self->pvars;
    char **child_slot;
    float *child_distance;
    int i;
    float distance;
    int side;
    VoicePoolRow *sound;

    qcopy(pos, self->position);
    qcopy(rot, self->rot);

    switch ((unsigned char)(s8)self->state) {
    case 0:
        self->flags |= MOBY_OWN_MATRIX;
        vars->angle_step = DEG_PER_SEC(30);
        vars->sound = -1;
        vars->ride.flags |= 1;
        if (vars->has_child != 0) {
            qcopy(vars->second_end, self->position);
            qcopy(vars->first_end, vars->start_position);
            vars->swing_time = PI / 2;
            moby_set_state(self, 4, -1);
        } else {
            qcopy(vars->first_end, self->position);
            qcopy(vars->second_end, vars->start_position);
            vars->swing_time = 0.0f;
            moby_set_state(self, 3, -1);
        }
        qcopy(vars->pivot, vars->first_end);
        vars->pivot[2] = vars->second_end[2];
        FastVecSub(offset_from_pivot, vars->first_end, vars->pivot);
        vars->second_length = FastVecLength(offset_from_pivot);
        FastVecSub(end_offset_from_pivot, vars->second_end, vars->pivot);
        vars->first_length = FastVecLength(end_offset_from_pivot);
        FastVecCross(vars->swing_axis, end_offset_from_pivot, offset_from_pivot);
        child_slot = (char **)vars->children;
        child_distance = vars->child_distances;
        /* The four linked-entity ids are the words at st+0xD0, just before the distances at
           st+0xF0, so each one is read eight words back from its distance. */
        for (i = 3; i >= 0; i--) {
            if (*(int *)(child_distance - 8) > 0) {
                *child_slot = &g_moby_pool_start_l14[*(int *)(child_distance - 8)];
                FastVecSub(offset_from_pivot, *child_slot + 0x10, vars->pivot);
                distance = FastVecLength(offset_from_pivot);
                if ((unsigned char)(s8)self->state == 4) {
                    child_distance[0] = distance;
                    child_distance[4] = vars->second_length - vars->first_length + distance;
                } else {
                    child_distance[4] = distance;
                    child_distance[0] = vars->first_length - vars->second_length + distance;
                }
            } else {
                *child_slot = 0;
            }
            child_slot++;
            child_distance++;
        }
        if (moby_count_used_child_slots(self) != 0 && vars->cuboid_index >= 0) {
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        flag_set_first_pending(self);
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        moby_set_state(self, 3, -1);
    case 3:
    case 4:
        if (flag_set_first_pending(self) != 0) {
            moby_wake_children(self);
            vars->timer = 100;
        }
        fast_dec_word_timer((int *)&vars->timer);
        if (hero_is_current_selected_id(self) == 0) {
            if (!(fast_vec_dist(g_hero.motion.pos, self->position) < 30.0f)) {
                break;
            }
            /* Which end the player is nearer; the object's own nearer end must differ. */
            side = fast_vec_dist(g_hero.motion.pos, vars->second_end) > fast_vec_dist(g_hero.motion.pos, vars->first_end);
            if ((side ^ (fast_vec_dist(self->position, vars->second_end) > fast_vec_dist(self->position, vars->first_end))) == 0) {
                break;
            }
        }
        if (moby_count_used_child_slots(self) == 0 && vars->timer <= 0) {
            if ((unsigned char)(s8)self->state == 4) {
                moby_set_state(self, 5, -1);
            } else {
                moby_set_state(self, 6, -1);
            }
        }
        break;
    case 5:
        if (flag_set_first_pending(self) != 0) {
            vars->sound = PlayMobySound(0, 4, self);
        }
        if (vars->swing_time > 0.0f) {
            moby_place_from_group_matrices(self, -vars->angle_step);
        } else {
            if (vars->sound >= 0) {
                if (vars->sound != -1) {
                    sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby == self && sound->voice.state) {
                        snd_stop_voice(vars->sound);
                    }
                }
                vars->sound = -1;
            }
            if (hero_is_current_selected_id(self) == 0) {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(self) != 0) {
            vars->sound = PlayMobySound(0, 4, self);
        }
        if (vars->swing_time < (PI / 2)) {
            moby_place_from_group_matrices(self, vars->angle_step);
        } else {
            if (vars->sound >= 0) {
                if (vars->sound != -1) {
                    sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby == self && sound->voice.state) {
                        snd_stop_voice(vars->sound);
                    }
                }
                vars->sound = -1;
            }
            if (hero_is_current_selected_id(self) == 0) {
                moby_set_state(self, 4, -1);
            }
        }
        break;
    }
    moby_clear_dead_linked(self);
    FastVecSub(movement, self->position, pos);
    moby_ride_from_poses(&vars->ride, movement, rot, self->rot);
}

/* Draws two lines on either side of the object, along its facing direction. */
void gfx_draw_moby_edge_lines(Moby *moby, int is_first) {
    float offset_a[4];
    float offset_b[4];
    ElevatorPlatformVars *vars;
    char *pos;

    vars = moby->pvars;
    FastVecScale(offset_a, moby->rot_rows, 2.0f);
    FastVecScale(offset_b, moby->rot_rows, -2.0f);
    if (vars->goes_up != 0) {
        FastVecScale(offset_a, offset_a, -1.0f);
        FastVecScale(offset_b, offset_b, -1.0f);
    }
    pos = moby->position;
    FastVecAdd(offset_a, offset_a, pos);
    FastVecAdd(offset_b, offset_b, pos);
    path_set_link_blocked_flag(vars->link, offset_a, pos, is_first == 0);
    path_set_link_blocked_flag(vars->link, offset_b, pos, 0);
}

/* The id-list walks of group_is_linked_to_owner and group_is_misaligned read g_moby_pool_start_l14 as a bare
   symbol (the second name: `sda` on an array over 8 bytes), while g_moby_group_count_l14 is a plain int:
   its `.extern` comes last in the file, so the load in a branch delay slot is a $gp access and
   no other load is. */
extern unsigned short *g_moby_group_lists_l14[];
extern int g_moby_group_count_l14;
extern unsigned char *D_L14_001B259C_base[3] __asm__("D_L14_001B259C") __attribute__((sda));

/* 0 when an entity of the owner's group (state word 0x68), other than the two states 0xFE and
   0xFD, has a linked object whose word at +0x88 is not the owner; else 1. */
int group_is_linked_to_owner(Moby *self) {
    ElevatorPlatformVars *vars = self->pvars;
    unsigned short *id_entry;
    Moby *entity;
    MoveController *linked_vars;

    for (id_entry = g_moby_group_lists_l14[vars->group_list];
         (vars->group_list & 0xFF) != 0xFF && vars->group_list <= g_moby_group_count_l14 &&
         id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_moby_group_lists_l14[vars->group_list]);
         id_entry++) {
        entity = D_L14_001B259C_base[0] + ((*id_entry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        /* two tests, as retail has them: `!= 0xFE && != 0xFD` is folded into one range test */
        if (entity->state != MOBY_FREE) {
            if (entity->state != MOBY_DELETED) {
                linked_vars = moby_get_move_controller(entity);
                if ((char *)linked_vars != 0 && (char *)linked_vars->ground_moby != self)
                    return 0;
            }
        }
    }
    return 1;
}


/* 1 when an entity of the owner's group (state word 0x68), other than the two states 0xFE and
   0xFD, is more than 1.5 away from it along the float at +0x18; else 0. */
int group_is_misaligned(Moby *self) {
    ElevatorPlatformVars *vars = self->pvars;
    unsigned short *id_entry;
    Moby *entity;

    for (id_entry = g_moby_group_lists_l14[vars->group_list];
         (vars->group_list & 0xFF) != 0xFF && vars->group_list <= g_moby_group_count_l14 &&
         id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_moby_group_lists_l14[vars->group_list]);
         id_entry++) {
        entity = D_L14_001B259C_base[0] + ((*id_entry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        if (entity->state != MOBY_FREE) {
            if (entity->state != MOBY_DELETED) {
                if (math_fabs(entity->position[2] - self->position[2]) > 1.5f)
                    return 1;
            }
        }
    }
    return 0;
}

/* Moves and spins an object that flies off and is removed once it has gone far enough. */
void flying_away_update(Moby *moby) {
    FlyingAwayVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        if (vars->link != -1) {
            moby_forward_transform_to_handler(moby, 0);
        }
        break;
    case 1:
        if (flag_is_third_pending_set(moby) != 0) {
            if (vars->link != -1) {
                moby_forward_transform_to_handler(moby, 1);
            }
            moby_set_state(moby, 2, -1);
            {
                float speed = g_flying_away_speed * PER_SEC(1);

                vars->speed = speed;
                if (vars->is_leaving != 0) {
                    vars->speed = -speed;
                }
            }
            vars->climb_speed = 0;
        }
        break;
    case 2:
        {
            float step[4];
            float direction[4];

            if (flag_set_first_pending(moby) != 0) {
                PlayMobySound(0, 0, moby);
            }
            set_vector_unit_z(direction);
            FastVecCross(step, moby->rot_rows, direction);
            vec_scale_to_length(step, step, vars->speed);
            FastVecAdd(moby->position, moby->position, step);
            {
                float current_speed = vars->speed;
                float new_speed;

                vars->climb_speed = vars->climb_speed + current_speed;
                if (vars->is_leaving != 0) {
                    new_speed = current_speed - g_flying_away_rate * PER_SEC_SQ(1);
                } else {
                    new_speed = current_speed + g_flying_away_rate * PER_SEC_SQ(1);
                }
                {
                    float spin_step = new_speed * g_flying_away_scale;

                    vars->speed = new_speed;
                    moby->rot[0] = FastAddRotations(moby->rot[0], spin_step);
                }
            }
            if (math_fabs(vars->climb_speed) > 4.0f) {
                DeleteMoby(moby);
                return;
            }
        }
        break;
    }
    if (moby->in_view != 0 && vars->group_list != -1) {
        gfx_add_draw_callback_first(gfx_draw_flipbook_billboard, moby);
    }
}

/* The record coll_reset_box_record resets: four vertices, four words, eight floats,
   then three 64-bit fields. */
typedef struct {
    struct {
        int id;
        float x;
        float y;
        float z;
    } v[4];
    int color[4];
    float uv[8];
    long long q;
    long long r;
    long long s;
} FadingQuadRecord;

/* The record, a 64-bit word, a matrix, a vector and a direction. */
typedef struct {
    FadingQuadRecord rec;
    long long t;
    float mat[12];
    float vec[4];
    float dir[4];
} FadingQuadsFrame;

/* The caller supplies an unused scale in F12; the body replaces it before use. */
/* Builds two ribbon-like quads at the object with random fading colours and draws them. */
void gfx_draw_fading_quads(Moby *moby, float *target, float unused_scale, int color_base, int fade_a, int fade_b) {
    FadingQuadsFrame frame;
    ElevatorPlatformVars *vars;
    long long texture;
    long long sv;
    long long tw;
    long long additive_blend;

    vars = moby->pvars;

    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 5.0f)) << 24);
    coll_reset_box_record(&frame.rec);

    frame.rec.uv[0] = *(float *)&vars->blocks.info;
    frame.rec.uv[1] = 0.0f;
    frame.rec.uv[2] = *(float *)&vars->blocks.info;
    frame.rec.uv[3] = 1.0f;
    frame.rec.uv[4] = *(float *)&vars->blocks.info + 1.0f;
    frame.rec.uv[5] = 0.0f;
    frame.rec.uv[6] = *(float *)&vars->blocks.info + 1.0f;
    frame.rec.uv[7] = 1.0f;

    texture = GetEffectTextureDescriptor(g_fading_quad_texture);
    frame.rec.r = texture;
    frame.rec.s = GS_TEX1_SMOOTH;
    frame.t = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    frame.rec.color[0] = color_base + fade_a;
    frame.rec.q = 0LL;

    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    frame.rec.color[1] = color_base + fade_a;
    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    frame.rec.color[2] = color_base + fade_a;
    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    frame.rec.color[3] = color_base + fade_a;

    frame.dir[2] = moby->rot[2];
    frame.dir[1] = moby->rot[1];
    frame.dir[0] = DEG(90);
    frame.dir[3] = 0.0f;
    euler_to_matrix(frame.mat, frame.dir);

    frame.vec[0] = target[0];
    frame.vec[1] = target[1];
    frame.vec[2] = target[2];
    frame.vec[3] = 1.0f;
    FastVecScale(frame.rec.v, frame.rec.v, 1.0f);
    FastVecScale(&frame.rec.v[1], &frame.rec.v[1], 1.0f);
    FastVecScale(&frame.rec.v[2], &frame.rec.v[2], 1.0f);
    FastVecScale(&frame.rec.v[3], &frame.rec.v[3], 1.0f);
    draw_world_quad(&frame.rec, frame.mat, 0);

    additive_blend = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    frame.rec.uv[0] = *(f32 *)&vars->blocks.ride;
    frame.rec.uv[1] = 0.0f;
    frame.rec.uv[2] = *(f32 *)&vars->blocks.ride;
    frame.rec.uv[3] = 1.0f;
    frame.t = additive_blend;
    fade_b = fade_b - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    frame.rec.color[0] = color_base + fade_b;
    fade_b = fade_b - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    frame.rec.color[1] = color_base + fade_b;
    fade_b = fade_b - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    frame.rec.color[2] = color_base + fade_b;
    fade_b = fade_b - ((int)FloatToInt(math_random_signed_float_range(0.0f, 9.0f)) << 24);
    frame.rec.color[3] = color_base + fade_b;
    frame.rec.uv[4] = *(f32 *)&vars->blocks.ride + 1.0f;
    frame.rec.uv[5] = 0.0f;
    frame.rec.uv[6] = *(f32 *)&vars->blocks.ride + 1.0f;
    frame.rec.uv[7] = 1.0f;
    draw_world_quad(&frame.rec, frame.mat, 0);
}

extern float g_wobble_quad_offset __attribute__((sda));
extern float g_wobble_frequency __attribute__((sda));
extern float g_wobble_phase_divisor __attribute__((sda));
extern float math_wrap_angle_two_pi(float);

/* The caller fills four vertices (indices 0..3), colors at +0x40,
 * and four UV pairs at +0x50 in its quad packet. */
typedef struct {
    float rows[4][4];
    unsigned int colors[4];
    float pairs[4][2];
} L14Swing;

/* Works out corner `index` of a wobbling quad: its position is `origin` plus `column` eighths of
   one edge and `row` eighths of the other. Its texture coordinates come from the screen
   projection, offset by a sine wobble that dies away as the object's state progresses, and
   clamped to 0..1. */
void gfx_calc_wobble_quad_corner(char *object, L14Swing *packet, int index, float *origin, float *column_edge, float *row_edge,
                       int row, int column)
{
    float offset[4];

    FastVecScale(offset, column_edge, (float)column * 0.125f);
    FastVecAdd(packet->rows[index], origin, offset);
    FastVecScale(offset, row_edge, (float)row * 0.125f);
    FastVecAdd(packet->rows[index], packet->rows[index], offset);
    gfx_world_to_screen_unit(packet->rows[index], packet->pairs[index], &packet->pairs[index][1]);
    packet->pairs[index][0] += (1.0f - moby_get_state_progress(object)) * g_wobble_quad_offset
        * FastSin(math_wrap_angle_two_pi((g_wobble_frequency + g_wobble_frequency) * (moby_get_state_progress(object) * 3.1415927f)
                                          + (float)row * PI / g_wobble_phase_divisor));
    packet->pairs[index][1] += (1.0f - moby_get_state_progress(object)) * g_wobble_quad_offset
        * FastSin(math_wrap_angle_two_pi((g_wobble_frequency + g_wobble_frequency) * (moby_get_state_progress(object) * 3.1415927f)
                                          + (float)column * PI / g_wobble_phase_divisor));
    if (1.0f < packet->pairs[index][0])
        packet->pairs[index][0] = 1.0f;
    else if (packet->pairs[index][0] < 0.0f)
        packet->pairs[index][0] = 0.0f;
    if (1.0f < packet->pairs[index][1])
        packet->pairs[index][1] = 1.0f;
    else if (packet->pairs[index][1] < 0.0f)
        packet->pairs[index][1] = 0.0f;
}

extern float g_flash_spread __attribute__((sda));
extern s32 g_flash_life __attribute__((sda));
extern float g_flash_size_start __attribute__((sda));
extern float g_flash_size_end __attribute__((sda));
extern s32 g_flash_random_size __attribute__((sda));
extern s32 g_flash_blue_max __attribute__((sda));
extern s32 g_flash_green_max __attribute__((sda));
extern s32 g_flash_red_max __attribute__((sda));
extern s32 g_flash_spawn_param_int __attribute__((sda));
extern float g_flash_spawn_param_float __attribute__((sda));
extern Vec4 g_zero_vector_l14 MACRO_ADDR;


/* Spawns a flash particle: jitters the position at random within the object's scaled radius, blends a
   random opaque colour toward the record's colour (rec+0x84) by the object's fade factor, and spawns it
   with a random life and speed. */
void part_spawn_flash_l14(Moby *obj)
{
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    AranosPartSpawnVars *rec = obj->pvars;
    int argb, color, life, red, green, blue;

    qcopy(pos, obj->position);
    pos[0] += math_random_float_range(g_flash_spread * -moby_get_state_progress(obj), g_flash_spread * moby_get_state_progress(obj));
    pos[1] += math_random_float_range(g_flash_spread * -moby_get_state_progress(obj), g_flash_spread * moby_get_state_progress(obj));
    pos[2] += math_random_float_range(g_flash_spread * -moby_get_state_progress(obj), 0.0f);
    qcopy(vel, &g_zero_vector_l14);
    red = math_random_int_range(0, g_flash_red_max);
    green = math_random_int_range(0, g_flash_green_max);
    blue = math_random_int_range(0, g_flash_blue_max);
    argb = 0xFF000000 | (green << 8);
    color = FastTweenColor((red << 16) | argb | blue, rec->unk_84, moby_get_state_progress(obj));
    life = math_random_int_range(g_flash_life / 2, g_flash_life);
    part_spawn_size_changing(pos, vel, life, color, math_random_int_range(0, g_flash_random_size), 0x80, 0,
                  g_flash_size_start, g_flash_size_end, g_flash_spawn_param_float, g_flash_spawn_param_int);
}
