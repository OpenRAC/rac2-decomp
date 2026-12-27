#include "common.h"
#include "structs/ui_pal.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "moby_classes.h"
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

/* Updates the spider bot: it is thrown, flies and bounces, walks on the ground it hits, and removes itself when its timer runs out (PAL: 50 Hz timings). */
void spider_l00_bot_update_pal(Moby *object)
{
    char oldpos[16], ahead[16], behind[16];
    char *data = object->pvars;
    int i, result;
    float (*randoms)[2];
    if ((unsigned char)(char)object->state >= 2) {
        ref_L00_003DD6A8_00(object, g_gravity_direction_l00, 1);
    } else {
        char *p = (char *)object->position;
        ref_L00_003DD6A8_01(p, g_gravity_direction_l00);
    }
    ref_L00_003DD6A8_02(g_gravity_direction_l00, g_gravity_direction_l00, -1.0f);
    ref_L00_003DD6A8_02(ahead, object->rot_rows[2], g_vehicle_probe_lift_l00);
    ref_L00_003DD6A8_03(ahead, object->position, ahead);
    ref_L00_003DD6A8_02(behind, object->rot_rows[2], -1.0f);
    ref_L00_003DD6A8_03(behind, object->position, behind);
    if (ref_L00_003DD6A8_04(ahead, behind, 2, object, 0)) {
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
    switch ((unsigned char)(char)object->state) {
    case 0: {
        object->state = 1;
        *(int *)(data + 0x18) = 0;
        object->scale = 0.00025f;
        g_spider_bot_timer = 1500;
        object->collision = 0;
        randoms = g_wobbling_ball_angles;
        i = 97;
        do {
            i--;
            (*randoms)[0] = ref_L00_003DD6A8_08();
            (*randoms)[1] = ref_L00_003DD6A8_09(720.0f, 2160.0f) * 0.0003490659f;
            randoms++;
        } while (i >= 0);
        if (g_ui_l00[0]) ref_L00_003DD6A8_10(0, ref_L00_003DD6A8_41);
    }
        /* fall through */
    case 1: {
        if (g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode_l00 == GAME_MODE_CUTSCENE || g_hero.state.current == HERO_STATE_STAND_STILL || g_hero.state.current == HERO_STATE_AT_TARGET_POSE || g_hero.state.current == HERO_STATE_BRAKE_AT_TARGET_POSITION ||
            g_hero.state.current == HERO_STATE_LEDGE_HANG_ENTRY || g_hero.state.current == HERO_STATE_LEDGE_HANG || g_hero.state.current == HERO_STATE_BOUNCE_JUMP || g_hero.state.current == HERO_STATE_GRIND) {
            ref_L00_003DD6A8_11();
            object->state = 7;
            ref_L00_003DD6A8_12();
            *(int *)(data + 0x20) = 0;
            break;
        }
        object->scale += 0.01f;
        if (object->scale > 0.01811f)
            object->scale = 0.01811f;
        qcopy(oldpos, object->position);
        ref_L00_003DD6A8_03(object->position, object->position, data);
        ref_L00_003DD6A8_13(g_spider_bot_effect_slot[0], data, 0);
        ref_L00_003DD6A8_14(object->position, object->position);
        ref_L00_003DD6A8_15(data, data);
        ref_L00_003DD6A8_16(object->position, data, 0.0044f);
        if (ref_L00_003DD6A8_04(oldpos, object->position, 2, object, 0)) {
            char *hitinfo = g_collision_hit_l00;
            Moby *hit = *(char **)(hitinfo + 0x18);
            if (hit && (hit == g_hero.moby || hit->oclass == MOBY_CLASS_SPIDERBOT_GLOVE)) break;
            qcopy(object->position, hitinfo + 0x20);
            ref_L00_003DD6A8_17(data);
            ref_L00_003DD6A8_07(6, 0, 1);
            ref_L00_003DD6A8_18(28, 1);
            ref_L00_003DD6A8_19(object->position, object->rot, object);
            object->state = 2;
            ref_L00_003DD6A8_20(object, 1, 0, 10);
            object->anim_speed = 0;
            return;
        }
        break;
    }
    case 2: {
        object->state = 3;
        ref_L00_003DD6A8_21(2, 0, object);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            ref_L00_003DD6A8_11();
            object->state = 9;
            *(int *)(data + 0x20) = 0;
        }
        break;
    }
    case 3: {
        ref_L00_003DD6A8_22(object);
        ref_L00_003DD6A8_23(object);
        ref_L00_003DD6A8_24(object);
        ref_L00_003DD6A8_25(object);
        ref_L00_003DD6A8_26();
        if (ref_L00_003DD6A8_27((char *)&g_spider_bot_timer)) {
            object->state = 9;
            *(int *)(data + 0x20) = 8;
        }
        if (g_pad_state.pressed & PAD_CIRCLE) {
            object->state = 9;
            *(int *)(data + 0x20) = 8;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            ref_L00_003DD6A8_11();
            object->state = 9;
            *(int *)(data + 0x20) = 0;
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
        qcopy(oldpos, object->position);
        ref_L00_003DD6A8_03(object->position, object->position, data);
        ref_L00_003DD6A8_16(object->position, data, 0.0088f);
        ref_L00_003DD6A8_14(object->position, object->position);
        ref_L00_003DD6A8_15(data, data);
        qcopy(collision.start, oldpos);
        qcopy(collision.end, object->position);
        qcopy(collision.velocity, data);
        collision.radius = 0.2f;
        collision.friction = 0.85f;
        collision.elasticity = 0.75f;
        collision.enabled = 1;
        collision.owner = object;
        collision.flags = 0;
        collision.mode = 0;
        collision.field48 = 0;
        collision.field4c = 0;
        collision.field58 = 0;
        result = ref_L00_003DD6A8_28((char *)&collision);
        qcopy(object->position, collision.end);
        qcopy(data, collision.velocity);
        if (result == 2) {
            if (ref_L00_003DD6A8_29(collision.surface) || collision.surface == 12) {
                object->state = 9;
                *(int *)(data + 0x20) = 8;
            } else {
                object->state = result;
                ref_L00_003DD6A8_17(data);
            }
        } else if (ref_L00_003DD6A8_30(data) > 0.4f) {
            object->state = 9;
            *(int *)(data + 0x20) = 8;
        }
        break;
    }
    case 9: {
        object->state = 5;
        ref_L00_003DD6A8_12();
    }
        /* fall through */
    case 5: {
        char direction[16];
        if (ref_L00_003DD6A8_27(data + 0x20)) {
            ref_L00_003DD6A8_06(direction, object->rot_rows, 1.0f);
            ref_L00_003DD6A8_31(object, object->position, direction, object->position[2]);
            ref_L00_003DD6A8_21(1, 0, object);
            object->state = 6;
            object->flags |= 0x41;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
                ref_L00_003DD6A8_11();
                *(int *)(data + 0x20) = 0;
            } else *(int *)(data + 0x20) = PAL_FRAMES(g_spider_bot_state_value);
            *(int *)(data + 0x24) = 0;
        }
        break;
    }
    case 6: {
        ref_L00_003DD6A8_32(object);
        *(float *)(data + 0x24) += g_spider_bot_timer_rate * (0.020000001f);
        if (ref_L00_003DD6A8_27(data + 0x20) && !*(int *)(data + 0x28)) object->state = 8;
        break;
    }
    case 7: {
        if (ref_L00_003DD6A8_27(data + 0x20)) object->state = 8;
        break;
    }
    case 8: {
        if (g_hero.state.current == HERO_STATE_VISIBOMB) ref_L00_003DD6A8_18(0, 1);
        if (*(short *)((char *)g_camera_l00.current + 0x86) == 27) ref_L00_003DD6A8_11();
        g_hud_timer_a_state_l00 = 0;
        ref_L00_003DD6A8_10(0, 0);
        ref_L00_003DD6A8_33((int)g_spider_bot_effect_slot_gp);
        ref_L00_003DD6A8_34(object);
        return;
    }
    }
    ref_L00_003DD6A8_35(ref_L00_003DD6A8_42, object);
    if ((unsigned char)(char)object->state >= 2 && g_turret_target_moby_l00[0]) {
        char angles[16], adjusted[16], matrix[64];
        ref_L00_003DD6A8_36(matrix, object->rot_rows);
        ref_L00_003DD6A8_37(matrix, angles);
        ref_L00_003DD6A8_38(object, g_turret_target_moby_l00[0], object->position, angles, object->position, adjusted);
        ref_L00_003DD6A8_39(object->rot_rows, adjusted);
    }
    ref_L00_003DD6A8_40(object, g_vehicle_probe_radius_l00);
}
