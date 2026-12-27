#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/kilonoid.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

/* Kilonoid update. The four active slots require -G16. This unit also uses
 * the qualified copy, expression-order and unsplit-GCSE profiles. */

extern int g_current_game_mode_l00 __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_turret_target_moby_l00 __attribute__((sda));
extern int g_kilonoid_state_value __attribute__((sda)), g_kilonoid_fade_frames __attribute__((sda)), g_kilonoid_random_min __attribute__((sda)), g_kilonoid_random_max __attribute__((sda)), g_kilonoid_color_alpha __attribute__((sda));
extern float g_kilonoid_vector_scale __attribute__((sda)), g_kilonoid_float_min __attribute__((sda)), g_kilonoid_float_max __attribute__((sda)), g_kilonoid_effect_size __attribute__((sda));
/* The creator scans four pointer slots (003D3E54: index < 4). */
extern unsigned char *g_kilonoid_slots[4] __attribute__((sda));
extern unsigned char g_sound_state[] __attribute__((nosda));
extern void part_place_around_hero(char *, char *);
extern void kilonoid_fire_shot(char *, char *);
extern void *part_spawn_ground_effect(void *, int, int, int, int, void *, int, float, float, float);
extern void math_blend_vector_sine_ease(void *, void *, void *, float);
extern void part_emit_drifting_from_moby(char *, char *);

/* Releases sound slot index, but only if it is in use and still belongs to the given object. */
static __inline__ void ReleaseSound(int slot, unsigned char *owner)
{
    unsigned char *sound;
    if (slot != -1) {
        sound = g_sound_state + slot * 0x70;
        if (*(unsigned char **)(sound + 0x88) == owner && sound[0x74])
            snd_stop_voice(slot);
    }
}

/* Per-frame update of a kilonoid: it follows the hero, runs its shooting helpers while it has
   shots left, then fades out and frees its slot. A jump of the hero too large for one frame also
   removes it, except on map 7 next to a moby of class 4569. */
void kilonoid_update(Moby *moby)
{
    float scratch[4];
    VecQuad zero;
    KilonoidVars *vars;
    Moby *hero_moby;
    int displaced, r, g, b, color, spin_direction, n;
    float f;
    if (!moby)
        return;
    vars = moby->pvars;
    if (!vars)
        return;
    if (g_current_game_mode_l00) {
        vars->is_fading = 1;
        ((Moby *)moby)->flags |= 0x41;
        return;
    }
    if (vars->is_fading == 1) ((Moby *)moby)->flags &= 0xffbe;
    moby->scale += (moby->pclass->scale-moby->scale)*0.1f;
    switch (moby->state) {
    case 0:
        qzero_nc(vars);
        qzero_nc(&vars->unk_10);
        vars->unk_26 = 0;
        vars->fade_frames = 0;
        vars->is_fading = 0;
        if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
        moby->update_dist = 255;
        moby->draw_dist = 255;
        vars->hits = 0;
        vars->unk_30 = 0;
        vars->kilonoid_state = g_kilonoid_state_value;
        vec_copy(vars->hero_position, &g_hero.motion);
        {
            unsigned char *current = g_sound_state + (signed char)vars->sound_slot * 0x70;
            if (*(unsigned char **)(current+0x88) != moby || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                vars->sound_slot = -1;
                if (*(unsigned char **)(fallback+0x88) != moby || !fallback[0x74])
                    vars->sound_slot = PlayMobySound(1, 4, moby);
            }
        }
        qzero_nc(&vars->unk_10);
        vars->height = math_random_angle();
        vars->speed = math_random_angle();
        vars->radius = math_random_angle();
        vars->unk_50 = 0;
        moby->state = 1;
        break;
    case 1:
        if ((moby->anim_flags&2) && moby->next_seq != 1) anim_start_blended(moby, 1, 0, 10);
        {
            unsigned char *current = g_sound_state + (signed char)vars->sound_slot * 0x70;
            if (*(unsigned char **)(current+0x88) != moby || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                vars->sound_slot = -1;
                if (*(unsigned char **)(fallback+0x88) != moby || !fallback[0x74])
                    vars->sound_slot = PlayMobySound(1, 4, moby);
            }
        }
        displaced = 0;
        if (g_hero.state.current != HERO_STATE_BOUNCE_JUMP && vec_dist_squared(vars->hero_position, g_hero.motion.pos)>400.0f) displaced = 1;
        if (displaced) {
            if (g_current_map_index == LEVEL_SIBERIUS && g_hero.ground_moby && g_hero.ground_moby->oclass == MOBY_CLASS_SIBERIUS_SHIP) {
                FastVecSub(scratch, g_hero.motion.pos, vars->hero_position);
                FastVecAdd(moby->position, moby->position, scratch);
            } else {
                ReleaseSound((signed char)vars->sound_slot, moby);
                vars->sound_slot = -1;
                moby->alpha = 128;
                qzero_nc(&vars->unk_10);
                goto destroy;
            }
        }
        vec_copy(vars->hero_position, &g_hero.motion);
        if (vars->fade_frames>20 && (moby->anim_flags&2)) {
            if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, math_random_int_range(7, 12));
            moby->anim_speed = math_random_float_range(0.95f, 1.05f);
        }
        if ((unsigned char)vars->hits<vars->max_hits && g_hero.state.control_mode != 22 && g_hero.state.control_mode != HERO_MODE_DYING && !g_hero.vehicle_mode) {
            part_place_around_hero(moby, vars);
            moby_keep_near_target_or_hero(moby, vars);
        } else {
            qzero_nc(&vars->unk_10);
            vars->fade_frames = g_kilonoid_fade_frames;
            ReleaseSound((signed char)vars->sound_slot, moby);
            vars->sound_slot = -1;
            PlayMobySound(2, 0, moby);
            moby->state = 2;
        }
        kilonoid_fire_shot(moby, vars);
        break;
    case 2:
        ReleaseSound((signed char)vars->sound_slot, moby);
        vars->sound_slot = -1;
        if (fast_dec_word_timer(&vars->fade_frames)) {
            ReleaseSound((signed char)vars->sound_slot, moby);
            vars->sound_slot = -1;
            moby->alpha = 128;
            qzero_nc(&vars->unk_10);
destroy:
            ((Moby *)moby)->flags &= 0xfdff;
            if (vars->slot != -1)
                g_kilonoid_slots[vars->slot] = 0;
            DeleteMoby(moby);
            return;
        }
        zero = 0;
        qcopy(scratch, moby->position);
        vec_add_random_offset(scratch, g_kilonoid_vector_scale);
        r = (rand()+48)&63;
        g = (rand()+32)&63;
        b = rand()&47;
        r |= g << 8;
        r |= b << 16;
        color = r | (g_kilonoid_color_alpha << 24);
        spin_direction = rand()%2;
        if (vars->fade_frames&1) spin_direction = -spin_direction;
        n = math_random_int_range(g_kilonoid_random_min, g_kilonoid_random_max);
        f = math_random_float_range(g_kilonoid_float_min, g_kilonoid_float_max);
        part_spawn_ground_effect(scratch, n, color, 2, spin_direction, &zero, 0, f, 0.001f, g_kilonoid_effect_size*PER_SEC_SQ(1));
        ((Moby *)moby)->flags |= 0x200;
        moby->alpha -= 128/g_kilonoid_fade_frames;
        moby->rot[2] = FastAddRotations(moby->rot[2], PER_SEC(DEG(1440)));
        break;
    }
    if (moby->state) {
        {
            unsigned char *position = moby->position;
            if (!g_turret_target_moby_l00) {
                if (g_hero.state.current == HERO_STATE_GRIND) FastVecAdd(position, position, g_hero.motion.resolved_velocity);
                else {
                    FastVecAdd(scratch, position, g_hero.motion.platform_carry);
                    math_blend_vector_sine_ease(position, position, scratch, 0.4f);
                    lerp_vector(position, position, scratch, 0.625f);
                }
            }
            vec_transform_or_copy(position, position);
            part_queue_ground_shadow(moby, 0.3f);
            part_emit_drifting_from_moby(moby, vars);
        }
    }
    hero_moby = g_hero.moby;
    /* Take the hero's orientation, then turn it by the angles at +0xF0 to +0xF8. */
    qcopy(moby->rot_rows, hero_moby->rot_rows);
    qcopy(moby->rot_rows[1], hero_moby->rot_rows[1]);
    qcopy(moby->rot_rows[2], hero_moby->rot_rows[2]);
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        qcopy(moby->rot_rows, hero_moby->rot_rows[1]);
        FastVecScale(moby->rot_rows[1], hero_moby->rot_rows, -1.0f);
    }
    f = moby->rot[2];
    if (math_fabs(f)>0.00001f) {
        math_build_axis_angle_quat(scratch, moby->rot_rows[2], f);
        vec_rotate_by_quaternion(moby->rot_rows, moby->rot_rows, scratch);
        vec_rotate_by_quaternion(moby->rot_rows[1], moby->rot_rows[1], scratch);
    }
    f = moby->rot[1];
    if (math_fabs(f)>0.00001f) {
        math_build_axis_angle_quat(scratch, moby->rot_rows[1], f);
        vec_rotate_by_quaternion(moby->rot_rows, moby->rot_rows, scratch);
        vec_rotate_by_quaternion(moby->rot_rows[2], moby->rot_rows[2], scratch);
    }
    f = moby->rot[0];
    if (math_fabs(f)>0.00001f) {
        math_build_axis_angle_quat(scratch, moby->rot_rows, f);
        vec_rotate_by_quaternion(moby->rot_rows[1], moby->rot_rows[1], scratch);
        vec_rotate_by_quaternion(moby->rot_rows[2], moby->rot_rows[2], scratch);
    }
    ((Moby *)moby)->rot_rows[0][3] = ((Moby *)moby)->rot_rows[1][3] = ((Moby *)moby)->rot_rows[2][3] = 0.0f;
    return;
}
