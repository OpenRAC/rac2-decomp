#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/kilonoid.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"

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
extern void ref_L00_003D4A20_00(char *, int, int, int);
extern int ref_L00_003D4A20_01(int, int, char *);
extern float ref_L00_003D4A20_02(void);
extern float ref_L00_003D4A20_03(void *, void *);
extern void ref_L00_003D4A20_04(void *, void *, void *);
extern void ref_L00_003D4A20_05(void *, void *, void *);
extern void ref_L00_003D4A20_06(int);
extern int ref_L00_003D4A20_07(int, int);
extern float ref_L00_003D4A20_08(float, float);
extern void ref_L00_003D4A20_09(char *, char *);
extern void ref_L00_003D4A20_10(char *, char *);
extern void ref_L00_003D4A20_11(char *, char *);
extern int ref_L00_003D4A20_12(void *);
extern void ref_L00_003D4A20_13(char *);
extern void ref_L00_003D4A20_14(void *, float);
extern void ref_L00_003D4A20_15(void *, int, int, int, int, void *, int, float, float, float);
extern float ref_L00_003D4A20_16(float, float);
extern void ref_L00_003D4A20_17(void *, void *, void *, float);
extern void ref_L00_003D4A20_18(void *, void *, void *, float);
extern void ref_L00_003D4A20_19(void *, void *);
extern void ref_L00_003D4A20_20(char *, float);
extern void ref_L00_003D4A20_21(char *, char *);
extern void ref_L00_003D4A20_22(void *, void *, float);
extern float ref_L00_003D4A20_23(float);
extern void ref_L00_003D4A20_24(void *, void *, float);
extern void ref_L00_003D4A20_25(void *, void *, void *);

/* Releases sound slot index, but only if it is in use and still belongs to the given object. */
static __inline__ void ReleaseSound(int slot, unsigned char *owner)
{
    unsigned char *sound;
    if (slot != -1) {
        sound = g_sound_state + slot * 0x70;
        if (*(unsigned char **)(sound + 0x88) == owner && sound[0x74])
            ref_L00_003D4A20_06(slot);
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
        if (moby->next_seq) ref_L00_003D4A20_00(moby, 0, 0, 10);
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
                    vars->sound_slot = ref_L00_003D4A20_01(1, 4, moby);
            }
        }
        qzero_nc(&vars->unk_10);
        vars->height = ref_L00_003D4A20_02();
        vars->speed = ref_L00_003D4A20_02();
        vars->radius = ref_L00_003D4A20_02();
        vars->unk_50 = 0;
        moby->state = 1;
        break;
    case 1:
        if ((moby->anim_flags&2) && moby->next_seq != 1) ref_L00_003D4A20_00(moby, 1, 0, 10);
        {
            unsigned char *current = g_sound_state + (signed char)vars->sound_slot * 0x70;
            if (*(unsigned char **)(current+0x88) != moby || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                vars->sound_slot = -1;
                if (*(unsigned char **)(fallback+0x88) != moby || !fallback[0x74])
                    vars->sound_slot = ref_L00_003D4A20_01(1, 4, moby);
            }
        }
        displaced = 0;
        if (g_hero.state.current != HERO_STATE_BOUNCE_JUMP && ref_L00_003D4A20_03(vars->hero_position, g_hero.motion.pos)>400.0f) displaced = 1;
        if (displaced) {
            if (g_current_map_index == LEVEL_SIBERIUS && g_hero.ground_moby && g_hero.ground_moby->oclass == MOBY_CLASS_SIBERIUS_SHIP) {
                ref_L00_003D4A20_04(scratch, g_hero.motion.pos, vars->hero_position);
                ref_L00_003D4A20_05(moby->position, moby->position, scratch);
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
            if (moby->next_seq != 1) ref_L00_003D4A20_00(moby, 1, 0, ref_L00_003D4A20_07(7, 12));
            moby->anim_speed = ref_L00_003D4A20_08(0.95f, 1.05f);
        }
        if ((unsigned char)vars->hits<vars->max_hits && g_hero.state.control_mode != 22 && g_hero.state.control_mode != HERO_MODE_DYING && !g_hero.vehicle_mode) {
            ref_L00_003D4A20_09(moby, vars);
            ref_L00_003D4A20_10(moby, vars);
        } else {
            qzero_nc(&vars->unk_10);
            vars->fade_frames = g_kilonoid_fade_frames;
            ReleaseSound((signed char)vars->sound_slot, moby);
            vars->sound_slot = -1;
            ref_L00_003D4A20_01(2, 0, moby);
            moby->state = 2;
        }
        ref_L00_003D4A20_11(moby, vars);
        break;
    case 2:
        ReleaseSound((signed char)vars->sound_slot, moby);
        vars->sound_slot = -1;
        if (ref_L00_003D4A20_12(&vars->fade_frames)) {
            ReleaseSound((signed char)vars->sound_slot, moby);
            vars->sound_slot = -1;
            moby->alpha = 128;
            qzero_nc(&vars->unk_10);
destroy:
            ((Moby *)moby)->flags &= 0xfdff;
            if (vars->slot != -1)
                g_kilonoid_slots[vars->slot] = 0;
            ref_L00_003D4A20_13(moby);
            return;
        }
        zero = 0;
        qcopy(scratch, moby->position);
        ref_L00_003D4A20_14(scratch, g_kilonoid_vector_scale);
        r = (rand()+48)&63;
        g = (rand()+32)&63;
        b = rand()&47;
        r |= g << 8;
        r |= b << 16;
        color = r | (g_kilonoid_color_alpha << 24);
        spin_direction = rand()%2;
        if (vars->fade_frames&1) spin_direction = -spin_direction;
        n = ref_L00_003D4A20_07(g_kilonoid_random_min, g_kilonoid_random_max);
        f = ref_L00_003D4A20_08(g_kilonoid_float_min, g_kilonoid_float_max);
        ref_L00_003D4A20_15(scratch, n, color, 2, spin_direction, &zero, 0, f, 0.001f, g_kilonoid_effect_size*PER_SEC_SQ(1));
        ((Moby *)moby)->flags |= 0x200;
        moby->alpha -= 128/g_kilonoid_fade_frames;
        moby->rot[2] = ref_L00_003D4A20_16(moby->rot[2], PER_SEC(DEG(1440)));
        break;
    }
    if (moby->state) {
        {
            unsigned char *position = moby->position;
            if (!g_turret_target_moby_l00) {
                if (g_hero.state.current == HERO_STATE_GRIND) ref_L00_003D4A20_05(position, position, g_hero.motion.resolved_velocity);
                else {
                    ref_L00_003D4A20_05(scratch, position, g_hero.motion.platform_carry);
                    ref_L00_003D4A20_17(position, position, scratch, 0.4f);
                    ref_L00_003D4A20_18(position, position, scratch, 0.625f);
                }
            }
            ref_L00_003D4A20_19(position, position);
            ref_L00_003D4A20_20(moby, 0.3f);
            ref_L00_003D4A20_21(moby, vars);
        }
    }
    hero_moby = g_hero.moby;
    /* Take the hero's orientation, then turn it by the angles at +0xF0 to +0xF8. */
    qcopy(moby->rot_rows, hero_moby->rot_rows);
    qcopy(moby->rot_rows[1], hero_moby->rot_rows[1]);
    qcopy(moby->rot_rows[2], hero_moby->rot_rows[2]);
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        qcopy(moby->rot_rows, hero_moby->rot_rows[1]);
        ref_L00_003D4A20_22(moby->rot_rows[1], hero_moby->rot_rows, -1.0f);
    }
    f = moby->rot[2];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(scratch, moby->rot_rows[2], f);
        ref_L00_003D4A20_25(moby->rot_rows, moby->rot_rows, scratch);
        ref_L00_003D4A20_25(moby->rot_rows[1], moby->rot_rows[1], scratch);
    }
    f = moby->rot[1];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(scratch, moby->rot_rows[1], f);
        ref_L00_003D4A20_25(moby->rot_rows, moby->rot_rows, scratch);
        ref_L00_003D4A20_25(moby->rot_rows[2], moby->rot_rows[2], scratch);
    }
    f = moby->rot[0];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(scratch, moby->rot_rows, f);
        ref_L00_003D4A20_25(moby->rot_rows[1], moby->rot_rows[1], scratch);
        ref_L00_003D4A20_25(moby->rot_rows[2], moby->rot_rows[2], scratch);
    }
    ((Moby *)moby)->rot_rows[0][3] = ((Moby *)moby)->rot_rows[1][3] = ((Moby *)moby)->rot_rows[2][3] = 0.0f;
    return;
}
