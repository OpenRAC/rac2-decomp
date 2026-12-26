#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "include_asm.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosGfxDrawVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x58];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0x14];
    /* 0x7C */ s32 unk_7C;
} AranosGfxDrawVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosGroupIsVars {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ s32 unk_68;
} AranosGroupIsVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SwingingMoverVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 cuboid_index;
    /* 0x78 */ s32 sound;
    /* 0x7C */ f32 angle_step;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ s32 timer;
    /* 0x90 */ f32 unk_90[4];
    /* 0xA0 */ f32 unk_A0[4];
    /* 0xB0 */ f32 unk_B0[4];
    /* 0xC0 */ f32 unk_C0[4];
} SwingingMoverVars;

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingAwayVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 unk_10;
} FlyingAwayVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPartSpawnVars {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s32 unk_84;
} AranosPartSpawnVars;

extern int g_current_map_index;

extern int g_vram_zbuffer_address;

extern int g_level_record_table_ptr __attribute__((sda));

extern char *g_moby_l14_pool __attribute__((sda));

extern char g_level_record_source[];

extern void func_367708();

extern void func_3674A0();

extern void func_367778();

extern void func_385CB8(unsigned int reg, unsigned long value);

extern void level_init_record_table();

extern void func_2F5CC0(void *dst, void *src, float s);

extern void func_2F5C38(void *dst, void *src, void *src2);

extern void func_420B10();

extern void func_321F58();

extern void func_3DFA10();

extern int flag_is_third_pending_set();

extern int func_3322A0();

extern int func_369AD0();

extern void func_2F5C10();

extern void func_2F5C38(void *dst, void *src, void *src2);

extern void func_2F5D68(void *dst, void *src, void *mtx);

extern void func_2F5F18(void *dst, void *src, float s);

extern float func_2F6C80(float a, float b);

extern float func_2F5B78(float a);

extern void func_317D90();

extern void func_2EE5F0();

extern void gfx_draw_flipbook_billboard();

extern int g_fading_quad_texture __attribute__((sda));

extern float math_random_signed_float_range(float a0, float a1);

extern int FloatToInt(float f);

extern long long GetEffectTextureDescriptor(int a);

extern void euler_to_matrix(void *dst, void *src);

extern void FastVecScale(void *dst, void *src, float s);

extern void draw_world_quad(void *dst, void *src, int c);

extern void coll_reset_box_record(char *a);

extern float g_flying_away_speed __attribute__((sda));

extern float g_flying_away_rate __attribute__((sda));

extern float g_flying_away_scale __attribute__((sda));

/* This unit is built with -G8: these two bodies reach a global through $gp. */

/* Sets up the level's scene at load time and starts the sound and graphics registers. */
void level_init_scene(void) {
    func_367708();
    g_level_record_table_ptr = (int)g_level_record_source;
    if (g_current_map_index == 0xE) {
        level_init_record_table();
    } else {
        func_3674A0();
    }
    func_367778();
    func_385CB8(0x47, 0x5360B);
    func_385CB8(0x4E, 0x1000000 | (g_vram_zbuffer_address >> 13));
}

extern SoundVoices g_sound_state;
extern void moby_set_state(void *, int, int);
extern void FastVecSub(void *dst, void *a, void *b);
extern float FastVecLength(void *);
extern void FastVecCross(void *dst, void *a, void *b);
extern int moby_count_used_child_slots(char *);
extern int flag_set_first_pending(void *);
extern int IsPointInCuboid(void *, int);
extern void moby_wake_children(char *);
extern int fast_dec_word_timer(int *);
extern int hero_is_current_selected_id(void *);
extern float fast_vec_dist(void *, void *);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern void moby_place_from_group_matrices(char *, float);
extern void moby_clear_dead_linked(char *);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Updates moby class 2788 (no label yet): a door-like part that swings between two positions. */
/* A two-position mover. State 0 stores its two end points (which one is the current
   position depends on word 0x70) and each linked entity's distance to them; state 1 waits on
   func_002ACBC8; states 3 and 4 re-arm the timer at 0x8C and, once func_L00_00324120 says so
   or the player has moved to the other side of the object, start the turn (states 5 and 6),
   which steps func_L14_003DE360 until the angle at 0x80 reaches 0 or pi/2 and then stops the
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
        vars->angle_step = 0.0087266471f;
        vars->sound = -1;
        vars->unk_5C |= 1;
        if (vars->unk_70 != 0) {
            qcopy(vars->unk_90, self->position);
            qcopy(vars->unk_A0, vars->unk_60);
            vars->unk_80 = 1.5707964f;
            moby_set_state(self, 4, -1);
        } else {
            qcopy(vars->unk_A0, self->position);
            qcopy(vars->unk_90, vars->unk_60);
            vars->unk_80 = 0.0f;
            moby_set_state(self, 3, -1);
        }
        qcopy(vars->unk_B0, vars->unk_A0);
        vars->unk_B0[2] = vars->unk_90[2];
        FastVecSub(offset_from_pivot, vars->unk_A0, vars->unk_B0);
        vars->unk_84 = FastVecLength(offset_from_pivot);
        FastVecSub(end_offset_from_pivot, vars->unk_90, vars->unk_B0);
        vars->unk_88 = FastVecLength(end_offset_from_pivot);
        FastVecCross(vars->unk_C0, end_offset_from_pivot, offset_from_pivot);
        child_slot = (char **)((char *)vars + 0xE0);
        child_distance = (float *)((char *)vars + 0xF0);
        /* The four linked-entity ids are the words at st+0xD0, just before the distances at
           st+0xF0, so each one is read eight words back from its distance. */
        for (i = 3; i >= 0; i--) {
            if (*(int *)(child_distance - 8) > 0) {
                *child_slot = g_moby_l14_pool + (*(int *)(child_distance - 8) << 8);
                FastVecSub(offset_from_pivot, *child_slot + 0x10, vars->unk_B0);
                distance = FastVecLength(offset_from_pivot);
                if ((unsigned char)(s8)self->state == 4) {
                    child_distance[0] = distance;
                    child_distance[4] = vars->unk_84 - vars->unk_88 + distance;
                } else {
                    child_distance[4] = distance;
                    child_distance[0] = vars->unk_88 - vars->unk_84 + distance;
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
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index) != 0) {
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
            side = fast_vec_dist(g_hero.motion.pos, vars->unk_90) > fast_vec_dist(g_hero.motion.pos, vars->unk_A0);
            if ((side ^ (fast_vec_dist(self->position, vars->unk_90) > fast_vec_dist(self->position, vars->unk_A0))) == 0) {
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
        if (vars->unk_80 > 0.0f) {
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
        if (vars->unk_80 < 1.5707964f) {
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
    mat_combine_and_store((char *)vars + 0x20, movement, rot, self->rot);
}

/* func_L14_003E5030 is matched in its own unit, src/levels/shared/moby/moby_store_pos_lookup_links.c (-O2 -G8 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */

/* Draws two lines on either side of the object, along its facing direction. */
void gfx_draw_moby_edge_lines(Moby *moby, int is_first) {
    float offset_a[4];
    float offset_b[4];
    AranosGfxDrawVars *vars;
    char *pos;

    vars = moby->pvars;
    func_2F5CC0(offset_a, moby->rot_rows, 2.0f);
    func_2F5CC0(offset_b, moby->rot_rows, -2.0f);
    if (vars->unk_7C != 0) {
        func_2F5CC0(offset_a, offset_a, -1.0f);
        func_2F5CC0(offset_b, offset_b, -1.0f);
    }
    pos = moby->position;
    func_2F5C38(offset_a, offset_a, pos);
    func_2F5C38(offset_b, offset_b, pos);
    func_420B10(vars->unk_64, offset_a, pos, is_first == 0);
    func_420B10(vars->unk_64, offset_b, pos, 0);
}

/* The id-list walks of func_L14_003DF440 and func_L14_003DF540 read D_L14_001B259C as a bare
   symbol (the second name: `sda` on an array over 8 bytes), while D_L14_001B25B8 is a plain int:
   its `.extern` comes last in the file, so the load in a branch delay slot is a $gp access and
   no other load is. */
extern unsigned short *g_group_entity_lists[];
extern int g_group_link_limit;
extern unsigned char *D_L14_001B259C_base[3] __asm__("D_L14_001B259C") __attribute__((sda));
extern void *moby_get_vars_word_18(char *a0);

/* 0 when an entity of the owner's group (state word 0x68), other than the two states 0xFE and
   0xFD, has a linked object whose word at +0x88 is not the owner; else 1. */
int group_is_linked_to_owner(Moby *self) {
    AranosGroupIsVars *vars = self->pvars;
    unsigned short *id_entry;
    unsigned char *entity;
    char *linked_vars;

    for (id_entry = g_group_entity_lists[vars->unk_68];
         (vars->unk_68 & 0xFF) != 0xFF && vars->unk_68 <= g_group_link_limit &&
         id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[vars->unk_68]);
         id_entry++) {
        entity = D_L14_001B259C_base[0] + ((*id_entry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        /* two tests, as retail has them: `!= 0xFE && != 0xFD` is folded into one range test */
        if (entity[0x20] != 0xFE) {
            if (entity[0x20] != 0xFD) {
                linked_vars = moby_get_vars_word_18(entity);
                if (linked_vars != 0 && *(char **)(linked_vars + 0x88) != self)
                    return 0;
            }
        }
    }
    return 1;
}

extern float math_fabs(float x);

/* 1 when an entity of the owner's group (state word 0x68), other than the two states 0xFE and
   0xFD, is more than 1.5 away from it along the float at +0x18; else 0. */
int group_is_misaligned(Moby *self) {
    AranosGroupIsVars *vars = self->pvars;
    unsigned short *id_entry;
    unsigned char *entity;

    for (id_entry = g_group_entity_lists[vars->unk_68];
         (vars->unk_68 & 0xFF) != 0xFF && vars->unk_68 <= g_group_link_limit &&
         id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[vars->unk_68]);
         id_entry++) {
        entity = D_L14_001B259C_base[0] + ((*id_entry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        if (entity[0x20] != 0xFE) {
            if (entity[0x20] != 0xFD) {
                if (math_fabs(*(float *)(entity + 0x18) - self->position[2]) > 1.5f)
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
        func_321F58(moby, 1, -1);
        if (vars->unk_00 != -1) {
            func_3DFA10(moby, 0);
        }
        break;
    case 1:
        if (flag_is_third_pending_set(moby) != 0) {
            if (vars->unk_00 != -1) {
                func_3DFA10(moby, 1);
            }
            func_321F58(moby, 2, -1);
            {
                float speed = g_flying_away_speed * 0.016666668f;

                vars->speed = speed;
                if (vars->unk_08 != 0) {
                    vars->speed = -speed;
                }
            }
            vars->unk_10 = 0;
        }
        break;
    case 2:
        {
            float step[4];
            float direction[4];

            if (func_3322A0(moby) != 0) {
                func_369AD0(0, 0, moby);
            }
            func_2F5C10(direction);
            func_2F5D68(step, moby->rot_rows, direction);
            func_2F5F18(step, step, vars->speed);
            func_2F5C38(moby->position, moby->position, step);
            {
                float current_speed = vars->speed;
                float new_speed;

                vars->unk_10 = vars->unk_10 + current_speed;
                if (vars->unk_08 != 0) {
                    new_speed = current_speed - g_flying_away_rate * 0.00027777778f;
                } else {
                    new_speed = current_speed + g_flying_away_rate * 0.00027777778f;
                }
                {
                    float spin_step = new_speed * g_flying_away_scale;

                    vars->speed = new_speed;
                    moby->rot[0] = func_2F6C80(moby->rot[0], spin_step);
                }
            }
            if (func_2F5B78(vars->unk_10) > 4.0f) {
                func_317D90(moby);
                return;
            }
        }
        break;
    }
    if (moby->in_view != 0 && vars->unk_04 != -1) {
        func_2EE5F0(gfx_draw_flipbook_billboard, moby);
    }
}

/* The record func_L14_003F0E98 resets: four vertices, four words, eight floats,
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
void gfx_draw_fading_quads(Moby *moby, char *target, float unused_scale, int color_base, int fade_a, int fade_b) {
    FadingQuadsFrame frame;
    AranosGfxDrawVars *vars;
    long long texture;
    long long sv;
    long long tw;
    long long additive_blend;

    vars = moby->pvars;

    fade_a = fade_a - ((int)FloatToInt(math_random_signed_float_range(0.0f, 5.0f)) << 24);
    coll_reset_box_record(&frame.rec);

    frame.rec.uv[0] = *(float *)vars;
    frame.rec.uv[1] = 0.0f;
    frame.rec.uv[2] = *(float *)vars;
    frame.rec.uv[3] = 1.0f;
    frame.rec.uv[4] = *(float *)(char *)vars + 1.0f;
    frame.rec.uv[5] = 0.0f;
    frame.rec.uv[6] = *(float *)(char *)vars + 1.0f;
    frame.rec.uv[7] = 1.0f;

    texture = GetEffectTextureDescriptor(g_fading_quad_texture);
    frame.rec.r = texture;
    frame.rec.s = 280993940374112LL;
    frame.t = 0x8000000048LL;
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
    frame.dir[0] = 1.5707965f;
    frame.dir[3] = 0.0f;
    euler_to_matrix(frame.mat, frame.dir);

    frame.vec[0] = *(float *)target;
    frame.vec[1] = *(float *)(target + 4);
    frame.vec[2] = *(float *)(target + 8);
    frame.vec[3] = 1.0f;
    FastVecScale(frame.rec.v, frame.rec.v, 1.0f);
    FastVecScale(&frame.rec.v[1], &frame.rec.v[1], 1.0f);
    FastVecScale(&frame.rec.v[2], &frame.rec.v[2], 1.0f);
    FastVecScale(&frame.rec.v[3], &frame.rec.v[3], 1.0f);
    draw_world_quad(&frame.rec, frame.mat, 0);

    additive_blend = 0x8000000044LL;
    frame.rec.uv[0] = vars->unk_08;
    frame.rec.uv[1] = 0.0f;
    frame.rec.uv[2] = vars->unk_08;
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
    frame.rec.uv[4] = vars->unk_08 + 1.0f;
    frame.rec.uv[5] = 0.0f;
    frame.rec.uv[6] = vars->unk_08 + 1.0f;
    frame.rec.uv[7] = 1.0f;
    draw_world_quad(&frame.rec, frame.mat, 0);
}

extern float g_wobble_quad_offset __attribute__((sda));
extern float g_wobble_frequency __attribute__((sda));
extern float g_wobble_phase_divisor __attribute__((sda));
extern void FastVecAdd(void *, void *, void *);
extern void gfx_world_to_screen_unit(void *, float *, float *);
extern float FastSin(float);
extern float moby_get_state_progress(char *);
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
                                          + (float)row * 3.1415927f / g_wobble_phase_divisor));
    packet->pairs[index][1] += (1.0f - moby_get_state_progress(object)) * g_wobble_quad_offset
        * FastSin(math_wrap_angle_two_pi((g_wobble_frequency + g_wobble_frequency) * (moby_get_state_progress(object) * 3.1415927f)
                                          + (float)column * 3.1415927f / g_wobble_phase_divisor));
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
extern char g_identity_l14_matrix[] MACRO_ADDR;

extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);
extern int FastTweenColor(int, int, float);
extern char *part_spawn_size_changing(char *pos, char *vel, int life, int color, int speed, int alpha, int endAlpha,
                           float size, float endSize, float gravity, int kind);

/* Spawns a flash particle: jitters the position at random within the object's scaled radius, blends a
   random opaque colour toward the record's colour (rec+0x84) by the object's fade factor, and spawns it
   with a random life and speed. */
void part_l14_spawn_flash(Moby *obj)
{
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    AranosPartSpawnVars *rec = obj->pvars;
    int argb, color, life, red, green, blue;

    qcopy(pos, obj->position);
    pos[0] += math_random_float_range(g_flash_spread * -moby_get_state_progress(obj), g_flash_spread * moby_get_state_progress(obj));
    pos[1] += math_random_float_range(g_flash_spread * -moby_get_state_progress(obj), g_flash_spread * moby_get_state_progress(obj));
    pos[2] += math_random_float_range(g_flash_spread * -moby_get_state_progress(obj), 0.0f);
    qcopy(vel, g_identity_l14_matrix);
    red = math_random_int_range(0, g_flash_red_max);
    green = math_random_int_range(0, g_flash_green_max);
    blue = math_random_int_range(0, g_flash_blue_max);
    argb = 0xFF000000 | (green << 8);
    color = FastTweenColor((red << 16) | argb | blue, rec->unk_84, moby_get_state_progress(obj));
    life = math_random_int_range(g_flash_life / 2, g_flash_life);
    part_spawn_size_changing((char *)pos, (char *)vel, life, color, math_random_int_range(0, g_flash_random_size), 0x80, 0,
                  g_flash_size_start, g_flash_size_end, g_flash_spawn_param_float, g_flash_spawn_param_int);
}
