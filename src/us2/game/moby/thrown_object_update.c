#include "common.h"
#include "structs/ui_us2.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/pad.h"
#include "enums/game_mode.h"

#include "structs/moby.h"
#include "structs/hero.h"
extern char g_gravity_direction_l00[] __attribute__((section(".sdata")));
extern int g_spider_bot_timer MACRO_ADDR;
extern char *g_spider_bot_effect_slot[] MACRO_ADDR;
extern char *g_spider_bot_effect_slot_gp SDATA(D_L00_001B2B4C);
extern int g_tracked_moby_flag;
extern int g_surface_probe_skip_l00;
extern float g_spider_bot_timer_rate __attribute__((sda)), g_vehicle_probe_lift_l00 __attribute__((sda)), g_vehicle_probe_radius_l00 __attribute__((sda));
extern int g_hud_timer_a_state_l00 __attribute__((sda)), g_spider_bot_state_value __attribute__((sda));
extern int g_current_game_mode_l00 __attribute__((sda));
extern UiState *g_ui_l00[] MACRO_ADDR;
extern char *g_turret_target_moby_l00[] MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern char g_coll_hit_normal_l00[], g_collision_hit_l00[];
extern float g_wobbling_ball_angles[][2];
extern void ref_L00_003DD6A8_00(char *, char *, int);
extern void ref_L00_003DD6A8_01(char *, char *);
extern void ref_L00_003DD6A8_02(char *, char *, float);
extern void ref_L00_003DD6A8_03(char *, char *, char *);
extern void ref_L00_003DD6A8_06(char *, char *, float);
extern int ref_L00_003DD6A8_04(char *, char *, int, char *, int);
extern int ref_L00_003DD6A8_05(void);
extern int ref_L00_003DD6A8_07(int, int, int);
extern float ref_L00_003DD6A8_08(void), ref_L00_003DD6A8_09(float, float);
extern void ref_L00_003DD6A8_10(int, void (*)(void));
extern void ref_L00_003DD6A8_41(void), ref_L00_003DD6A8_11(void), ref_L00_003DD6A8_12(void);
extern void ref_L00_003DD6A8_13(char *, char *, int);
extern void ref_L00_003DD6A8_14(char *, char *), ref_L00_003DD6A8_15(char *, char *);
extern void ref_L00_003DD6A8_16(char *, char *, float);
extern void ref_L00_003DD6A8_17(char *);
extern void ref_L00_003DD6A8_18(int, int);
extern void ref_L00_003DD6A8_19(char *, char *, char *);
extern void ref_L00_003DD6A8_20(char *, int, int, int);
extern void ref_L00_003DD6A8_21(int, int, char *);
extern void ref_L00_003DD6A8_22(char *), ref_L00_003DD6A8_23(char *), ref_L00_003DD6A8_24(char *), ref_L00_003DD6A8_25(char *);
extern void ref_L00_003DD6A8_26(void);
extern int ref_L00_003DD6A8_27(char *), ref_L00_003DD6A8_28(char *), ref_L00_003DD6A8_29(int);
extern float ref_L00_003DD6A8_30(char *);
extern void ref_L00_003DD6A8_31(char *, char *, char *, float);
extern void ref_L00_003DD6A8_32(char *), ref_L00_003DD6A8_33(int), ref_L00_003DD6A8_34(char *);
extern void ref_L00_003DD6A8_35(void (*)(char *), char *), ref_L00_003DD6A8_42(char *);
extern void ref_L00_003DD6A8_36(char *, char *);
extern void ref_L00_003DD6A8_37(char *, char *);
extern int ref_L00_003DD6A8_38(char *, char *, char *, char *, char *, char *);
extern void ref_L00_003DD6A8_39(char *, char *), ref_L00_003DD6A8_40(char *, float);

/* Updates the spider bot: it is thrown, flies, lands and walks around with a timer, then is removed (USA v2.00 copy of the level 0 bot code). */
void thrown_object_update_us2(Moby *moby)
{
    char old_pos[16], ahead[16], behind[16];
    char *vars = moby->pvars;
    int i, result;
    float (*randoms)[2];
    if ((unsigned char)(char)moby->state >= 2) {
        ref_L00_003DD6A8_00(moby, g_gravity_direction_l00, 1);
    } else {
        char *pos_ptr = (char *)moby->position;
        ref_L00_003DD6A8_01(pos_ptr, g_gravity_direction_l00);
    }
    ref_L00_003DD6A8_02(g_gravity_direction_l00, g_gravity_direction_l00, -1.0f);
    ref_L00_003DD6A8_02(ahead, moby->rot_rows[2], g_vehicle_probe_lift_l00);
    ref_L00_003DD6A8_03(ahead, moby->position, ahead);
    ref_L00_003DD6A8_02(behind, moby->rot_rows[2], -1.0f);
    ref_L00_003DD6A8_03(behind, moby->position, behind);
    if (ref_L00_003DD6A8_04(ahead, behind, 2, moby, 0)) {
        if (ref_L00_003DD6A8_05() == 2) {
            ref_L00_003DD6A8_02(g_gravity_direction_l00, g_coll_hit_normal_l00, 0.0009765625f);
            ref_L00_003DD6A8_06(g_gravity_direction_l00, g_gravity_direction_l00, -1.0f);
            *(int *)(g_gravity_direction_l00 + 0x14) = 1;
        } else g_tracked_moby_flag = 0;
        if (ref_L00_003DD6A8_05() == 6)
            g_surface_probe_skip_l00 = 1;
        else g_surface_probe_skip_l00 = 0;
    } else {
        g_tracked_moby_flag = 0;
        *(int *)(g_gravity_direction_l00 + 0x18) = 0;
    }
    ref_L00_003DD6A8_07(6, 0, 1);
    /* Each case is its own block: the address-taken locals leave their stack slots when the
     * switch ends, and the attachment block below reuses that space. */
    switch ((unsigned char)(char)moby->state) {
    case 0: {
        moby->state = 1;
        *(int *)(vars + 0x18) = 0;
        moby->scale = 0.00025f;
        g_spider_bot_timer = 1800;
        moby->collision = 0;
        randoms = g_wobbling_ball_angles;
        i = 97;
        do {
            i--;
            (*randoms)[0] = ref_L00_003DD6A8_08();
            (*randoms)[1] = ref_L00_003DD6A8_09(720.0f, 2160.0f) * DEG_PER_SEC(1);
            randoms++;
        } while (i >= 0);
        if (g_ui_l00[0]) ref_L00_003DD6A8_10(0, ref_L00_003DD6A8_41);
    }
        /* fall through */
    case 1: {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode_l00 == GAME_MODE_CUTSCENE || g_hero.state.current == HERO_STATE_STAND_STILL || g_hero.state.current == HERO_STATE_AT_TARGET_POSE || g_hero.state.current == HERO_STATE_BRAKE_AT_TARGET_POSITION ||
            g_hero.state.current == HERO_STATE_LEDGE_HANG_ENTRY || g_hero.state.current == HERO_STATE_LEDGE_HANG || g_hero.state.current == HERO_STATE_BOUNCE_JUMP || g_hero.state.current == HERO_STATE_GRIND) {
            ref_L00_003DD6A8_11();
            moby->state = 7;
            ref_L00_003DD6A8_12();
            *(int *)(vars + 0x20) = 0;
            break;
        }
        moby->scale += 0.01f;
        if (moby->scale > 0.01811f)
            moby->scale = 0.01811f;
        qcopy(old_pos, moby->position);
        ref_L00_003DD6A8_03(moby->position, moby->position, vars);
        ref_L00_003DD6A8_13(g_spider_bot_effect_slot[0], vars, 0);
        ref_L00_003DD6A8_14(moby->position, moby->position);
        ref_L00_003DD6A8_15(vars, vars);
        ref_L00_003DD6A8_16(moby->position, vars, PER_SEC_SQ(11));
        if (ref_L00_003DD6A8_04(old_pos, moby->position, 2, moby, 0)) {
            char *hit_info = g_collision_hit_l00;
            Moby *hit = *(char **)(hit_info + 0x18);
            if (hit && (hit == g_hero.moby || hit->oclass == MOBY_CLASS_SPIDERBOT_GLOVE)) break;
            qcopy(moby->position, hit_info + 0x20);
            ref_L00_003DD6A8_17(vars);
            ref_L00_003DD6A8_07(6, 0, 1);
            ref_L00_003DD6A8_18(28, 1);
            ref_L00_003DD6A8_19(moby->position, moby->rot, moby);
            moby->state = 2;
            ref_L00_003DD6A8_20(moby, 1, 0, 10);
            moby->anim_speed = 0;
            return;
        }
        break;
    }
    case 2: {
        moby->state = 3;
        ref_L00_003DD6A8_21(2, 0, moby);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            ref_L00_003DD6A8_11();
            moby->state = 9;
            *(int *)(vars + 0x20) = 0;
        }
        break;
    }
    case 3: {
        ref_L00_003DD6A8_22(moby);
        ref_L00_003DD6A8_23(moby);
        ref_L00_003DD6A8_24(moby);
        ref_L00_003DD6A8_25(moby);
        ref_L00_003DD6A8_26();
        if (ref_L00_003DD6A8_27((char *)&g_spider_bot_timer)) {
            moby->state = 9;
            *(int *)(vars + 0x20) = 10;
        }
        if (g_pad_state.pressed & PAD_CIRCLE) {
            moby->state = 9;
            *(int *)(vars + 0x20) = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            ref_L00_003DD6A8_11();
            moby->state = 9;
            *(int *)(vars + 0x20) = 0;
        }
        break;
    }
    case 4: {
        struct {
            char start[16], end[16], velocity[16];
            char *owner;
            int flags, mode;
            float radius, friction, elasticity;
            int field48, field4c, enabled, surface, field58;
        } collision;
        qcopy(old_pos, moby->position);
        ref_L00_003DD6A8_03(moby->position, moby->position, vars);
        ref_L00_003DD6A8_16(moby->position, vars, PER_SEC_SQ(22));
        ref_L00_003DD6A8_14(moby->position, moby->position);
        ref_L00_003DD6A8_15(vars, vars);
        qcopy(collision.start, old_pos);
        qcopy(collision.end, moby->position);
        qcopy(collision.velocity, vars);
        collision.radius = 0.2f;
        collision.friction = 0.85f;
        collision.elasticity = 0.75f;
        collision.enabled = 1;
        collision.owner = moby;
        collision.flags = 0;
        collision.mode = 0;
        collision.field48 = 0;
        collision.field4c = 0;
        collision.field58 = 0;
        result = ref_L00_003DD6A8_28((char *)&collision);
        qcopy(moby->position, collision.end);
        qcopy(vars, collision.velocity);
        if (result == 2) {
            if (ref_L00_003DD6A8_29(collision.surface) || collision.surface == 12) {
                moby->state = 9;
                *(int *)(vars + 0x20) = 10;
            } else {
                moby->state = result;
                ref_L00_003DD6A8_17(vars);
            }
        } else if (ref_L00_003DD6A8_30(vars) > 0.4f) {
            moby->state = 9;
            *(int *)(vars + 0x20) = 10;
        }
        break;
    }
    case 9: {
        moby->state = 5;
        ref_L00_003DD6A8_12();
    }
        /* fall through */
    case 5: {
        char direction[16];
        if (ref_L00_003DD6A8_27(vars + 0x20)) {
            ref_L00_003DD6A8_06(direction, moby->rot_rows, 1.0f);
            ref_L00_003DD6A8_31(moby, moby->position, direction, moby->position[2]);
            ref_L00_003DD6A8_21(1, 0, moby);
            moby->state = 6;
            moby->flags |= 0x41;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
                ref_L00_003DD6A8_11();
                *(int *)(vars + 0x20) = 0;
            } else *(int *)(vars + 0x20) = g_spider_bot_state_value;
            *(int *)(vars + 0x24) = 0;
        }
        break;
    }
    case 6: {
        ref_L00_003DD6A8_32(moby);
        *(float *)(vars + 0x24) += g_spider_bot_timer_rate * (1.0f / 60.0f);
        if (ref_L00_003DD6A8_27(vars + 0x20) && !*(int *)(vars + 0x28)) moby->state = 8;
        break;
    }
    case 7: {
        if (ref_L00_003DD6A8_27(vars + 0x20)) moby->state = 8;
        break;
    }
    case 8: {
        if (g_hero.state.current == HERO_STATE_VISIBOMB) ref_L00_003DD6A8_18(0, 1);
        if (*(short *)((char *)g_camera_l00.current + 0x86) == 27) ref_L00_003DD6A8_11();
        g_hud_timer_a_state_l00 = 0;
        ref_L00_003DD6A8_10(0, 0);
        ref_L00_003DD6A8_33((int)g_spider_bot_effect_slot_gp);
        ref_L00_003DD6A8_34(moby);
        return;
    }
    }
    ref_L00_003DD6A8_35(ref_L00_003DD6A8_42, moby);
    if ((unsigned char)(char)moby->state >= 2 && g_turret_target_moby_l00[0]) {
        char angles[16], adjusted[16], matrix[64];
        ref_L00_003DD6A8_36(matrix, moby->rot_rows);
        ref_L00_003DD6A8_37(matrix, angles);
        ref_L00_003DD6A8_38(moby, g_turret_target_moby_l00[0], moby->position, angles, moby->position, adjusted);
        ref_L00_003DD6A8_39(moby->rot_rows, adjusted);
    }
    ref_L00_003DD6A8_40(moby, g_vehicle_probe_radius_l00);
}
