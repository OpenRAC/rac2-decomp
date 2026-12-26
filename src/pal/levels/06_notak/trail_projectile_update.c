#include "names.h"
/* func_PAL_L06_0045D908 (1,572 bytes, Notak): the PAL copy of func_L06_004587E8
 * (src/levels/06_notak/trail_projectile_update.c) with its spin rate for 50 Hz: pi/25 per frame
 * instead of pi/30. Built with the v1.01 unit's flags (config/cflags.txt); its set-once `base`
 * local is allowed by the same owner ruling.
 */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct NotakTrailProjectileVars {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ f32 distance;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 sound_slot;
} NotakTrailProjectileVars;

extern short g_trail_active_timers[] __attribute__((sda));
extern short g_trail_alpha_timers[] __attribute__((sda));
extern char g_trail_vertex_buffer[];
extern float FastAddRotations(float, float);
typedef unsigned int NotakQuad __attribute__((mode(TI)));
extern char g_sound_state[];
extern char g_effect_vector[] __attribute__((sda));
extern void snd_stop_voice(int);
extern int fast_dec_word_timer(void *);
extern char g_hero_l06_position[];
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern int math_random_int_below(int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);
extern void moby_set_state(char *, int, int);
extern float math_random_float_range(float, float);
extern void func_00350388(char *);
typedef struct {
    char prefix[0x18];
    char *hit;
    int count;
    float point[4];
} NotakCollision;
extern NotakCollision g_collision_l06_result;
extern char g_trail_slot_table[];
extern int g_child_slot_light_ids[] __attribute__((sda));
extern int g_child_slot_used[];
extern void make_hit_descriptor(void *, char *, int, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int func_0031EBF8(float, void *, int, void *);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void part_emit_paired_spin(float *, int);
extern void gfx_free_point_light(int);
extern void part_spawn_random_direction_effect(void *, float, float);
extern float FastVecLength(void *);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void gfx_add_draw_callback_third(void *, void *);
extern void projectile_draw_trails(char *);

/* Updates a flying projectile: it moves, leaves a twisting trail and bursts when it hits something (PAL: 50 Hz timings). */
void trail_l06_projectile_update_pal(Moby *moby) {
    float pos[4];
    typedef union { NotakQuad q; float f[4]; } Vec;
    NotakTrailProjectileVars *vars = moby->pvars;
    char *hit;
    float *impact;
    char *sound_record;
    int snd, index, row, col;
    char *slot;
    int k, j, sign;
    int count = 6;
    typedef NotakQuad Trail[6][4];
    float direction;
    float size;
    int i;
    int one = 1;
    int type = moby->state;
    {
    if (type == 0) goto c0;
    if (type == one) goto c1;
    goto def;
    c0: {
        char collision[112];
        moby->rot[0] = FastAddRotations(moby->rot[0], 0.125663728f);
        FastVecAdd(pos, moby->position, vars);
        make_hit_descriptor(collision, moby, 1, vars, vars->distance);
        *(unsigned short *)(collision + 0x1A) = (u16)moby->oclass;
        if (CollLine(moby->position, pos, 0, moby, collision) ||
            func_0031EBF8(0.3f, moby->position, 0, moby) || fast_dec_word_timer((char *)vars + 0x38)) {
            hit = g_collision_l06_result.hit;
            if (hit) {
                if (hit == vars->unk_3C) goto update_position;
                if (*(short *)(hit + 0xAA) != 0x4E)
                    coll_sweep_from_object(moby, moby->position, 0x10001, 0, 1, 0, 0.5f, vars->distance, 1.0f);
                impact = moby->position;
            } else {
                impact = g_collision_l06_result.point;
            }
            part_emit_paired_spin(impact, 20);
            snd = vars->sound_slot;
            if (snd != -1) {
                sound_record = g_sound_state + snd * 0x70;
                if (*(char **)(sound_record + 0x88) == moby && *(unsigned char *)(sound_record + 0x74)) snd_stop_voice(snd);
            }
            vars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
            return;
        }
    update_position:
        qcopy(moby->position, pos);
        goto def;
    }
    c1: {
        index = g_child_slot_light_ids[vars->unk_48];
        if (index >= 0) {
            slot = g_trail_slot_table + index * 32;
            *(float *)(slot + 0x1C) -= 0.166666672f;
            if (!(*(float *)(slot + 0x1C) <= 0)) return;
            gfx_free_point_light(g_child_slot_light_ids[vars->unk_48]);
            g_child_slot_light_ids[vars->unk_48] = -1;
            g_child_slot_used[vars->unk_48] = 0;
            for (row = 0; row < 6; row++) {
                for (col = 1; col < 4; col++)
                    qzero_nc(&((NotakQuad *)(g_trail_vertex_buffer + vars->unk_48 * 0x180 + (row << 6)))[col]);
            }
            func_00350388(moby);
            return;
        }
        g_child_slot_used[vars->unk_48] = 0;
        func_00350388(moby);
        return;
    }
    }
def:
    qcopy(pos, moby->position);
    {
        k = 0;
        if (g_trail_active_timers[k]) goto scanned;
    next:
        k++;
        while (k < 6) {
            if (!g_trail_active_timers[k]) goto next;
            break;
        }
    scanned:;
    }
    for (i = 0; i < count; i++) {
        Vec velocity, axis;
        short *base = g_trail_active_timers; short *t = &base[i];
        if (--*t < 0) *t = 0;
        *t = 2;
        g_trail_alpha_timers[i] = 64;
        part_spawn_random_direction_effect(velocity.f, 0.2f, 0.2f);
        if (FastVecLength(velocity.f) > 0.2f) vec_scale_to_length((char *)velocity.f, (char *)velocity.f, 0.2f);
        qcopy(&((Trail *)g_trail_vertex_buffer)[vars->unk_48][i][0], pos);
        direction = 1.0f;
        for (j = 1; j < 4; j++) {
            float *prev = (float *)(&((Trail *)g_trail_vertex_buffer)[vars->unk_48][i][j - 1]);
            FastVecSub(axis.f, prev, (float *)g_hero_l06_position);
            math_apply_axis_rotation_to_quat(velocity.f, velocity.f, axis.f, math_random_float_range(0.17453295f, 0.7853982448577881f) * direction);
            direction = -direction;
            FastVecAdd(&((Trail *)g_trail_vertex_buffer)[vars->unk_48][i][j], &((Trail *)g_trail_vertex_buffer)[vars->unk_48][i][j - 1], velocity.f);
        }
    }
    if (!math_random_int_below(2)) {
        size = math_random_float_range(0.2f, 0.9f);
        sign = math_random_int_below(2);
        if (!sign) sign--;
        part_spawn_ground_effect(moby->position, 2, size * 0.1f, size, 0x7F7F2020, 0, sign, g_effect_vector, 0, 0);
        part_spawn_ground_effect(moby->position, 2, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, g_effect_vector, 0, 0);
    }
    if (!snd_is_voice_playing_for_owner(moby, vars->sound_slot))
        vars->sound_slot = snd_play_from_class_bank(7, 4, moby, *(short *)(((char *)vars->unk_3C) + 0xAA));
    gfx_add_draw_callback_third(projectile_draw_trails, moby);
}
