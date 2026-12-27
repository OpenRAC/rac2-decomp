#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/kilonoid.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"

/* kilonoid_update_pal, the PAL copy of kilonoid_update: the same C, with
 * two 50 Hz scales, the 10 > 8 and 20 > 17 frame counts, and the two floats
 * rescaled. The two stores above the first scale are indexed, so the global
 * read can move above them and ahead of the division guard, as in retail.
 * Kilonoid update. The four active slots require -G16. This unit also uses
 * the qualified copy, expression-order and unsplit-GCSE profiles. */

extern int g_current_game_mode_l00 __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_turret_target_moby_l00 __attribute__((sda));
extern int g_kilonoid_state_value __attribute__((sda)), g_kilonoid_fade_frames __attribute__((sda)), g_kilonoid_random_min __attribute__((sda)), g_kilonoid_random_max __attribute__((sda)), g_kilonoid_color_alpha __attribute__((sda));
extern float g_kilonoid_vector_scale __attribute__((sda)), g_kilonoid_float_min __attribute__((sda)), g_kilonoid_float_max __attribute__((sda)), g_kilonoid_effect_size __attribute__((sda));
/* The creator scans four pointer slots (003D3E54: index < 4). */
extern unsigned char *g_kilonoid_slots[4] __attribute__((sda));
extern unsigned char g_sound_state[] __attribute__((nosda));
extern void anim_start_blended_pal(char *, int, int, int);
extern int ref_L00_003D4A20_01(int, int, char *);
extern float ref_L00_003D4A20_02(void);
extern float ref_L00_003D4A20_03(void *, void *);
extern void ref_L00_003D4A20_04(void *, void *, void *);
extern void ref_L00_003D4A20_05(void *, void *, void *);
extern void ref_L00_003D4A20_06(int);
extern int ref_L00_003D4A20_07(int, int);
extern float ref_L00_003D4A20_08(float, float);
extern void ref_L00_003D4A20_09(char *, char *);
extern void synthenoid_l00_update_movement_pal(char *, char *);
extern void kilonoid_fire_shot_pal(char *, char *);
extern int ref_L00_003D4A20_12(void *);
extern void ref_L00_003D4A20_13(char *);
extern void ref_L00_003D4A20_14(void *, float);
extern void ref_L00_003D4A20_15(void *, int, int, int, int, void *, int, float, float, float);
extern float ref_L00_003D4A20_16(float, float);
extern void ref_L00_003D4A20_17(void *, void *, void *, float);
extern void ref_L00_003D4A20_18(void *, void *, void *, float);
extern void ref_L00_003D4A20_19(void *, void *);
extern void ref_L00_003D4A20_20(char *, float);
extern void part_emit_drifting_from_moby_pal(char *, char *);
extern void ref_L00_003D4A20_22(void *, void *, float);
extern float ref_L00_003D4A20_23(float);
extern void ref_L00_003D4A20_24(void *, void *, float);
extern void ref_L00_003D4A20_25(void *, void *, void *);

static __inline__ void ReleaseSound(int index, unsigned char *object)
{
    unsigned char *entry;
    if (index != -1) {
        entry = g_sound_state + index * 0x70;
        if (*(unsigned char **)(entry + 0x88) == object && entry[0x74])
            ref_L00_003D4A20_06(index);
    }
}

void kilonoid_update_pal(Moby *object)
{
    float temp[4];
    VecQuad zero;
    KilonoidVars *state;
    Moby *hero_moby;
    int displaced, r, g, b, color, flip, n;
    float f;
    if (!object)
        return;
    state = object->pvars;
    if (!state)
        return;
    if (g_current_game_mode_l00) {
        state->is_fading = 1;
        ((Moby *)object)->flags |= 0x41;
        return;
    }
    if (state->is_fading == 1) ((Moby *)object)->flags &= 0xffbe;
    object->scale += (object->pclass->scale-object->scale)*0.1f;
    switch (object->state) {
    case 0:
        qzero_nc(state);
        qzero_nc(&state->unk_10);
        state->unk_26 = 0;
        state->fade_frames = 0;
        state->is_fading = 0;
        if (object->next_seq) anim_start_blended_pal(object, 0, 0, 8);
        object->update_dist = 255;
        ((short *)object)[0x32/2] = 255;
        state->hits = 0;
        state->unk_30 = 0;
        state->kilonoid_state = PAL_FRAMES(g_kilonoid_state_value);
        vec_copy(state->hero_position, g_hero.motion.pos);
        {
            unsigned char *current = g_sound_state + (signed char)state->sound_slot * 0x70;
            if (*(unsigned char **)(current+0x88) != object || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                state->sound_slot = -1;
                if (*(unsigned char **)(fallback+0x88) != object || !fallback[0x74])
                    state->sound_slot = ref_L00_003D4A20_01(1, 4, object);
            }
        }
        qzero_nc(&state->unk_10);
        state->height = ref_L00_003D4A20_02();
        state->speed = ref_L00_003D4A20_02();
        state->radius = ref_L00_003D4A20_02();
        state->unk_50 = 0;
        object->state = 1;
        break;
    case 1:
        if ((object->anim_flags&MOBY_ANIM_ENDED) && object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 10);
        {
            unsigned char *current = g_sound_state + (signed char)state->sound_slot * 0x70;
            if (*(unsigned char **)(current+0x88) != object || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                state->sound_slot = -1;
                if (*(unsigned char **)(fallback+0x88) != object || !fallback[0x74])
                    state->sound_slot = ref_L00_003D4A20_01(1, 4, object);
            }
        }
        displaced = 0;
        if (g_hero.state.current != HERO_STATE_BOUNCE_JUMP && ref_L00_003D4A20_03(state->hero_position, g_hero.motion.pos)>400.0f) displaced = 1;
        if (displaced) {
            if (g_current_map_index == LEVEL_SIBERIUS && g_hero.ground_moby && g_hero.ground_moby->oclass == MOBY_CLASS_SIBERIUS_SHIP) {
                ref_L00_003D4A20_04(temp, g_hero.motion.pos, state->hero_position);
                ref_L00_003D4A20_05(object->position, object->position, temp);
            } else {
                ReleaseSound((signed char)state->sound_slot, object);
                state->sound_slot = -1;
                object->alpha = 128;
                qzero_nc(&state->unk_10);
                goto destroy;
            }
        }
        vec_copy(state->hero_position, g_hero.motion.pos);
        if (state->fade_frames>17 && (object->anim_flags&MOBY_ANIM_ENDED)) {
            if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, PAL_FRAMES(ref_L00_003D4A20_07(7, 12)));
            object->anim_speed = ref_L00_003D4A20_08(0.95f, 1.05f);
        }
        if ((unsigned char)state->hits<state->max_hits && g_hero.state.control_mode != 22 && g_hero.state.control_mode != HERO_MODE_DYING && !g_hero.vehicle_mode) {
            ref_L00_003D4A20_09(object, state);
            synthenoid_l00_update_movement_pal(object, state);
        } else {
            qzero_nc(&state->unk_10);
            state->fade_frames = g_kilonoid_fade_frames;
            ReleaseSound((signed char)state->sound_slot, object);
            state->sound_slot = -1;
            ref_L00_003D4A20_01(2, 0, object);
            object->state = 2;
        }
        kilonoid_fire_shot_pal(object, state);
        break;
    case 2:
        ReleaseSound((signed char)state->sound_slot, object);
        state->sound_slot = -1;
        if (ref_L00_003D4A20_12(&state->fade_frames)) {
            ReleaseSound((signed char)state->sound_slot, object);
            state->sound_slot = -1;
            object->alpha = 128;
            qzero_nc(&state->unk_10);
destroy:
            ((Moby *)object)->flags &= 0xfdff;
            if (state->slot != -1)
                g_kilonoid_slots[state->slot] = 0;
            ref_L00_003D4A20_13(object);
            return;
        }
        zero = 0;
        qcopy(temp, object->position);
        ref_L00_003D4A20_14(temp, g_kilonoid_vector_scale);
        r = (rand()+48)&63;
        g = (rand()+32)&63;
        b = rand()&47;
        r |= g << 8;
        r |= b << 16;
        color = r | (g_kilonoid_color_alpha << 24);
        flip = rand()%2;
        if (state->fade_frames&1) flip = -flip;
        n = ref_L00_003D4A20_07(g_kilonoid_random_min, g_kilonoid_random_max);
        f = ref_L00_003D4A20_08(g_kilonoid_float_min, g_kilonoid_float_max);
        ref_L00_003D4A20_15(temp, n, color, 2, flip, &zero, 0, f, 0.001f, g_kilonoid_effect_size*PAL_ACCEL(PER_SEC_SQ(1)));
        ((Moby *)object)->flags |= 0x200;
        object->alpha -= 128/g_kilonoid_fade_frames;
        object->rot[2] = ref_L00_003D4A20_16(object->rot[2], PAL_SPEED(PER_SEC(DEG(1440))));
        break;
    }
    if (object->state) {
        {
            unsigned char *position = object->position;
            if (!g_turret_target_moby_l00) {
                if (g_hero.state.current == HERO_STATE_GRIND) ref_L00_003D4A20_05(position, position, g_hero.motion.resolved_velocity);
                else {
                    ref_L00_003D4A20_05(temp, position, g_hero.motion.platform_carry);
                    ref_L00_003D4A20_17(position, position, temp, 0.4f);
                    ref_L00_003D4A20_18(position, position, temp, 0.625f);
                }
            }
            ref_L00_003D4A20_19(position, position);
            ref_L00_003D4A20_20(object, 0.3f);
            part_emit_drifting_from_moby_pal(object, state);
        }
    }
    hero_moby = g_hero.moby;
    qcopy(object->rot_rows, hero_moby->rot_rows[0]);
    qcopy(object->rot_rows[1], hero_moby->rot_rows[1]);
    qcopy(object->rot_rows[2], hero_moby->rot_rows[2]);
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        qcopy(object->rot_rows, hero_moby->rot_rows[1]);
        ref_L00_003D4A20_22(object->rot_rows[1], hero_moby->rot_rows[0], -1.0f);
    }
    f = object->rot[2];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(temp, object->rot_rows[2], f);
        ref_L00_003D4A20_25(object->rot_rows, object->rot_rows, temp);
        ref_L00_003D4A20_25(object->rot_rows[1], object->rot_rows[1], temp);
    }
    f = object->rot[1];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(temp, object->rot_rows[1], f);
        ref_L00_003D4A20_25(object->rot_rows, object->rot_rows, temp);
        ref_L00_003D4A20_25(object->rot_rows[2], object->rot_rows[2], temp);
    }
    f = object->rot[0];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(temp, object->rot_rows, f);
        ref_L00_003D4A20_25(object->rot_rows[1], object->rot_rows[1], temp);
        ref_L00_003D4A20_25(object->rot_rows[2], object->rot_rows[2], temp);
    }
    ((Moby *)object)->rot_rows[0][3] = ((Moby *)object)->rot_rows[1][3] = ((Moby *)object)->rot_rows[2][3] = 0.0f;
    return;
}
