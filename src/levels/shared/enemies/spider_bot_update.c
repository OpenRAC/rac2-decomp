#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpiderBotVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 spider_bot_state;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
} SpiderBotVars;

extern char g_spider_bot_vector[] __attribute__((section(".sdata")));
extern int g_spider_bot_timer MACRO_ADDR;
extern char *g_spider_bot_effect_slot[] MACRO_ADDR;
extern char *D_L00_001B2B4C_gp SDATA(D_L00_001B2B4C);
extern int g_tracked_moby_flag;
extern int g_spider_bot_state_flag;

extern float g_spider_bot_timer_rate __attribute__((sda)), g_ground_probe_distance __attribute__((sda)), g_ground_probe_length __attribute__((sda));
extern int g_spider_bot_moby __attribute__((sda)), g_spider_bot_state_value __attribute__((sda));
extern int g_game_l00_mode __attribute__((sda));
extern int g_bolt_counter_base[] MACRO_ADDR;
extern int g_pad_held_flags[];
extern char *g_active_tether_object[] MACRO_ADDR;
extern char *g_follow_camera_object[];
extern char g_hero_l00_velocity[], g_collision_result[];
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

/* Per-frame update of the thrown Spider Bot. It flies out, lands, walks around and then explodes. */
void spider_bot_update(Moby *object)
{
    char oldpos[16], ahead[16], behind[16];
    SpiderBotVars *data = object->pvars;
    Hero *player;
    int i, result;
    float (*randoms)[2];
    if ((unsigned char)(char)object->state >= 2) {
        ref_L00_003DD6A8_00(object, g_spider_bot_vector, 1);
    } else {
        char *p = object->position;
        ref_L00_003DD6A8_01(p, g_spider_bot_vector);
    }
    ref_L00_003DD6A8_02(g_spider_bot_vector, g_spider_bot_vector, -1.0f);
    ref_L00_003DD6A8_02(ahead, object->rot_rows[2], g_ground_probe_distance);
    ref_L00_003DD6A8_03(ahead, object->position, ahead);
    ref_L00_003DD6A8_02(behind, object->rot_rows[2], -1.0f);
    ref_L00_003DD6A8_03(behind, object->position, behind);
    if (ref_L00_003DD6A8_04(ahead, behind, 2, object, 0)) {
        if (ref_L00_003DD6A8_05() == 2) {
            ref_L00_003DD6A8_02(g_spider_bot_vector, g_hero_l00_velocity, 0.0009765625f);
            ref_L00_003DD6A8_06(g_spider_bot_vector, g_spider_bot_vector, -1.0f);
            *(int *)(g_spider_bot_vector + 0x14) = 1;
        } else g_tracked_moby_flag = 0;
        if (ref_L00_003DD6A8_05() == 6)
            g_spider_bot_state_flag = 1;
        else g_spider_bot_state_flag = 0;
    } else {
        g_tracked_moby_flag = 0;
        *(int *)(g_spider_bot_vector + 0x18) = 0;
    }
    ref_L00_003DD6A8_07(6, 0, 1);
    /* Each case is its own block: the address-taken locals leave their stack slots when the
     * switch ends, and the attachment block below reuses that space. */
    switch ((unsigned char)(char)object->state) {
    case 0: {
        object->state = 1;
        data->unk_18 = 0;
        object->scale = 0.00025f;
        g_spider_bot_timer = 1800;
        object->collision = 0;
        randoms = g_wobbling_ball_angles;
        i = 97;
        do {
            i--;
            (*randoms)[0] = ref_L00_003DD6A8_08();
            (*randoms)[1] = ref_L00_003DD6A8_09(720.0f, 2160.0f) * 0.0002908882452175021f;
            randoms++;
        } while (i >= 0);
        if (g_bolt_counter_base[0]) ref_L00_003DD6A8_10(0, ref_L00_003DD6A8_41);
    }
        /* fall through */
    case 1: {
        player = &g_hero;
        if (player->state.current == HERO_STATE_APPROACH_TARGET_POSE || g_game_l00_mode == 2 || player->state.current == HERO_STATE_STAND_STILL || player->state.current == HERO_STATE_AT_TARGET_POSE || player->state.current == HERO_STATE_BRAKE_AT_TARGET_POSITION ||
            player->state.current == HERO_STATE_LEDGE_HANG_ENTRY || player->state.current == HERO_STATE_LEDGE_HANG || player->state.current == HERO_STATE_BOUNCE_JUMP || player->state.current == HERO_STATE_GRIND) {
            ref_L00_003DD6A8_11();
            object->state = 7;
            ref_L00_003DD6A8_12();
            data->spider_bot_state = 0;
            break;
        }
        object->scale += 0.01f;
        if (object->scale > 0.0181099995970726f)
            object->scale = 0.0181099995970726f;
        qcopy(oldpos, object->position);
        ref_L00_003DD6A8_03(object->position, object->position, data);
        ref_L00_003DD6A8_13(g_spider_bot_effect_slot[0], data, 0);
        ref_L00_003DD6A8_14(object->position, object->position);
        ref_L00_003DD6A8_15(data, data);
        ref_L00_003DD6A8_16(object->position, data, 0.003055555745959282f);
        if (ref_L00_003DD6A8_04(oldpos, object->position, 2, object, 0)) {
            char *hitinfo = g_collision_result;
            char *hit = *(char **)(hitinfo + 0x18);
            if (hit && (hit == player->moby || *(short *)(hit + 0xAA) == MOBY_CLASS_SPIDERBOT_GLOVE)) break;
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
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_game_l00_mode == 2) {
            ref_L00_003DD6A8_11();
            object->state = 9;
            data->spider_bot_state = 0;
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
            data->spider_bot_state = 10;
        }
        if (g_pad_held_flags[0] & 0x20) {
            object->state = 9;
            data->spider_bot_state = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_game_l00_mode == 2) {
            ref_L00_003DD6A8_11();
            object->state = 9;
            data->spider_bot_state = 0;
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
        ref_L00_003DD6A8_16(object->position, data, 0.006111111491918564f);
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
                data->spider_bot_state = 10;
            } else {
                object->state = result;
                ref_L00_003DD6A8_17(data);
            }
        } else if (ref_L00_003DD6A8_30(data) > 0.4f) {
            object->state = 9;
            data->spider_bot_state = 10;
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
        if (ref_L00_003DD6A8_27(&data->spider_bot_state)) {
            ref_L00_003DD6A8_06(direction, object->rot_rows, 1.0f);
            ref_L00_003DD6A8_31(object, object->position, direction, object->position[2]);
            ref_L00_003DD6A8_21(1, 0, object);
            object->state = 6;
            object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_game_l00_mode == 2) {
                ref_L00_003DD6A8_11();
                data->spider_bot_state = 0;
            } else data->spider_bot_state = g_spider_bot_state_value;
            data->unk_24 = 0;
        }
        break;
    }
    case 6: {
        ref_L00_003DD6A8_32(object);
        *(float *)&data->unk_24 += g_spider_bot_timer_rate * (1.0f / 60.0f);
        if (ref_L00_003DD6A8_27((char *)data + 0x20) && !data->unk_28) object->state = 8;
        break;
    }
    case 7: {
        if (ref_L00_003DD6A8_27(&data->spider_bot_state)) object->state = 8;
        break;
    }
    case 8: {
        if (g_hero.state.current == HERO_STATE_VISIBOMB) ref_L00_003DD6A8_18(0, 1);
        if (*(short *)(g_follow_camera_object[0] + 0x86) == 27) ref_L00_003DD6A8_11();
        g_spider_bot_moby = 0;
        ref_L00_003DD6A8_10(0, 0);
        ref_L00_003DD6A8_33((int)D_L00_001B2B4C_gp);
        ref_L00_003DD6A8_34(object);
        return;
    }
    }
    ref_L00_003DD6A8_35(ref_L00_003DD6A8_42, object);
    if ((unsigned char)(char)object->state >= 2 && g_active_tether_object[0]) {
        char angles[16], adjusted[16], matrix[64];
        ref_L00_003DD6A8_36(matrix, object->rot_rows);
        ref_L00_003DD6A8_37(matrix, angles);
        ref_L00_003DD6A8_38(object, g_active_tether_object[0], object->position, angles, object->position, adjusted);
        ref_L00_003DD6A8_39(object->rot_rows, adjusted);
    }
    ref_L00_003DD6A8_40(object, g_ground_probe_length);
}
