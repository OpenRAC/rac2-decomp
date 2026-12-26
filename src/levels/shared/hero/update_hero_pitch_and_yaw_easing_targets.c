#include "common.h"
#include "structs/hero.h"

/* Updates the hero idle rotation targets and the two rotation blends. */
extern Hero g_hero_state_base;

typedef struct {
    unsigned char pad0[0x114];
    float f114;
    float f118;
    unsigned char pad11c[0x158];
    float f274;
    float f278;
    unsigned char pad27c[0x9E0];
    float fc5c;
    unsigned char padc60[0xAC];
    float fd0c;
} HeroRotationBlends;
extern HeroRotationBlends g_hero_item_attach_records;

extern unsigned char g_state_flag_b,  g_state_flag_a;
extern float g_glow_angle_a __attribute__((sda));
extern float g_glow_scale __attribute__((sda));
extern float ApproachValue(float *, float, float);
extern int math_random_int_range(int, int);
extern int fast_dec_word_timer(int *);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_lerp_float(float, float, float);
extern int FloatToInt(float);
extern void hero_clear_slot_records(void);
extern void cam_set_limits_fourth(float, float);
extern void cam_set_limits_second(float, float);
extern int hero_slot_item_id(int);
/* Picks new random head and body turn targets while the hero stands idle, and eases toward them. */
void UpdateHeroPitchAndYawEasingTargets(void)
{
    float lookAngle;
    int applyBlend, status;
    int kind;

    if (g_state_flag_b && (int)g_hero_state_base.items[3].moby2)
        g_hero_item_attach_records.fd0c = g_glow_scale;
    g_hero_item_attach_records.fc5c = g_glow_angle_a;
    if (g_state_flag_a)
        ApproachValue(&g_glow_angle_a, 1.57f, 0.05f);
    else
        ApproachValue(&g_glow_angle_a, 0.875f, 0.05f);

    if (g_hero_state_base.not_locked_on_frames < 20)
        return;
    if (g_hero_state_base.item_anim_active || (int)g_hero_state_base.aim_target) {
        hero_clear_slot_records();
        cam_set_limits_fourth(0.03f, 0.2f);
        cam_set_limits_second(0.03f, 0.2f);
        g_hero_state_base.idle_look_timer = math_random_int_range(90, 120);
        g_hero_state_base.fidget_cooldown = math_random_int_range(90, 120);
        return;
    }
    if (g_hero_state_base.edge_ahead && g_hero_state_base.edge_drop_depth > 1.4f &&
        g_hero_state_base.wall_probe_distance > 1.0f) {
        cam_set_limits_fourth(0.015f, 0.3f);
        lookAngle = g_hero_state_base.edge_drop_depth * (1.5f * 0.017453294f) + 0.19198623f;
        if (lookAngle > 0.47123894f)
            lookAngle = 0.47123894f;
        {
            float ratio = (1.0f - g_hero_state_base.edge_probe_offset) * (35.0f * 0.017453294f);
            if (ratio < lookAngle)
                lookAngle = ratio;
        }
        g_hero_item_attach_records.f274 = lookAngle;
        cam_set_limits_second(0.008f, 0.3f);
        g_hero_item_attach_records.f114 = g_hero_item_attach_records.f274 * 0.7f;
        return;
    }

    status = hero_slot_item_id(0);
    applyBlend = 1;
    if (status == 30 || status == 24)
        applyBlend = 0;
    if (g_hero_state_base.state.current)
        return;
    kind = ((unsigned char *)g_hero_state_base.moby)[0x43];
    if ((unsigned char)kind >= 3 && (unsigned char)kind != 58)
        return;
    if ((int)g_hero_state_base.look_target)
        return;
    if ((unsigned)(kind - 1) < 2)
        g_hero_state_base.idle_look_timer = math_random_int_range(40, 70);
    if (fast_dec_word_timer(&g_hero_state_base.idle_look_timer)) {
        g_hero_state_base.idle_look_pitch = -math_random_float_range((-9.0f * 0.017453294f),
                                         (25.0f * 0.017453294f));
        if (g_hero_state_base.wall_probe_distance < 1.5f)
            g_hero_state_base.idle_look_yaw = math_random_signed_float_range((50.0f * 0.017453294f),
                                             (70.0f * 0.017453294f));
        else
            g_hero_state_base.idle_look_yaw = math_random_signed_float_range((20.0f * 0.017453294f),
                                             (57.0f * 0.017453294f));
        {
            float ratio = math_random_float_range(0.0f, 1.0f);
            g_hero_state_base.idle_look_ease_rate = math_lerp_float(0.015f, 0.007f, ratio);
            g_hero_state_base.idle_look_damping = math_lerp_float(0.29f, 0.3f, ratio);
            g_hero_state_base.idle_look_timer = math_random_int_range(90, 200);
            g_hero_state_base.idle_look_timer += FloatToInt(ratio * 80.0f);
        }
    }
    if ((unsigned)(((unsigned char *)g_hero_state_base.moby)[0x43] - 1) < 2) {
        if (g_hero_state_base.idle_look_yaw > (20.0f * 0.017453294f))
            g_hero_state_base.idle_look_yaw = (20.0f * 0.017453294f);
        else if (g_hero_state_base.idle_look_yaw < -(20.0f * 0.017453294f))
            g_hero_state_base.idle_look_yaw = -(20.0f * 0.017453294f);
        if (g_hero_state_base.idle_look_pitch > (15.0f * 0.017453294f))
            g_hero_state_base.idle_look_pitch = (15.0f * 0.017453294f);
        if (g_hero_state_base.idle_look_pitch < 0.0f)
            g_hero_state_base.idle_look_pitch = 0.0f;
    }
    cam_set_limits_fourth(g_hero_state_base.idle_look_ease_rate, g_hero_state_base.idle_look_damping);
    g_hero_item_attach_records.f278 = g_hero_state_base.idle_look_yaw;
    g_hero_item_attach_records.f274 = g_hero_state_base.idle_look_pitch;
    if (applyBlend) {
        cam_set_limits_second(0.008f, 0.3f);
        g_hero_item_attach_records.f118 = g_hero_item_attach_records.f278 * 0.52f;
        g_hero_item_attach_records.f114 = g_hero_item_attach_records.f274 * 0.55f;
    }
}
