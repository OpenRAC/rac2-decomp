#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* func_US2_L00_003F51EC, the USA v2.00 copy of func_L00_003F3D70: the same C, where each of the three
 * shots passes a fifth argument to func_US2_L00_003AB8F8: 5, then 5 or 10, then 5 or 15 with a target. */

typedef int HeroQ __attribute__((mode(TI)));
typedef union { unsigned char b[0x2600]; signed char c[0x2600]; short h[0x1300]; unsigned short uh[0x1300]; int i[0x980]; unsigned int u[0x980]; float f[0x980]; char *ptr[0x980]; HeroQ q[0x260]; } HeroView;
extern unsigned char g_pad_state[];

typedef int ShotWord128 __attribute__((mode(TI)));
typedef union { ShotWord128 word; float f[4]; } ShotVector;
typedef struct { char prefix[0x50]; float speed, cooldown; char suffix[0xE0-0x58]; } ShotTuning;
extern ShotTuning g_weapon_l00_table[];

extern unsigned char g_item_slot_to_record[];

extern float g_hk22_speed_scale __attribute__((sda));
extern float g_weapon_effect_scale[];
extern void ReleaseDeadOrExpiredSlots(void *);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern int hero_l00_set_move_state_us2(int, int);
extern void hud_add_moby_marker(void *, unsigned int, int, int, int, int, float, float, float);
extern int fast_dec_word_timer(void *);
extern int fast_dec_float_timer(void *);
extern int weapon_spend_ammo(int, int);
extern int get_ammo(int);
extern int PlayMobySound(int, int, char *);
extern void vec_scale_to_length(void *, void *, float);
extern void math_compute_aim_direction(char *, char *, float, float, float);
extern void vec_compute_object_to_target(char *, char *, char *, float);
extern char *effect_spawn_owned_moby_us2(void *, void *, void *, void *, int);
extern void gravity_get_up_direction(char *, char *, int);
extern void math_build_axis_angle_quat(void *, int, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);

/* Updates the HK22: keeps its aim and ammo marker, and fires three spread shots when the button is pressed (US2 copy of hk22_update). */
void hk22_update_us2(Moby *hk22) {
    char *vars = hk22->pvars;
    ShotVector aim, velocity, position, direction, rotation, rotated;
    char *spawn, *target;
    unsigned int color;
    int allowed;
    float speed;
    ShotTuning *entry;
    int second, third;
    if (hk22->state == 0)
        hk22->state = 1;
    ReleaseDeadOrExpiredSlots(g_hero.moby);
    if (hk22->seq == hk22->next_seq && (hk22->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(hk22, 1, 0, 2, 0);
    hk22->scale = hk22->pclass->scale * g_hk22_speed_scale;
    g_weapon_effect_scale[0] = 0.1f;
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_l00_set_move_state_us2(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (*(float *)vars > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else color = 0x600FFF0F;
        hud_add_moby_marker(hk22, color, 0, 0x27, -1, 4, 2.0f, 0.0f, 90.0f);
    }
    if (g_hero.lock_target)
        g_hero.unk_BF8 = g_hero.lock_target;
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) allowed = 0;
    } else g_hero.weapon_cooldown = 0x28;
    if (fast_dec_float_timer(vars) && !g_hero.item_use_locked && g_hero.items[0].ready_frames > 22 && allowed) {
        if ((((HeroView *)g_pad_state)->u[104] & g_hero.items[0].button_mask) && weapon_spend_ammo(-1, 1)) {
            moby_transform_joint_to_world((char *)hk22, 0, (char *)&aim);
            PlayMobySound(0, 0, (char *)hk22);
            anim_start_blended_with_flags(hk22, 2, 0, 2, 0);
            speed = (g_weapon_l00_table + g_item_slot_to_record[0x18])->speed * 0.016666668f;
            if (g_hero.item_near_wall == 1) {
                vec_scale_to_length(&velocity, hk22->rot_rows[1], -speed);
                qcopy(&position, &aim);
            } else {
                vec_scale_to_length(&velocity, &(*(ShotVector *)g_hero.facing), speed);
                qcopy(&position, &aim);
                if (g_hero.item_mode)
                    math_compute_aim_direction((char *)&velocity, (char *)&position, speed, 32.0f, 0.6981318f);
            }
            target = 0;
            second = 5;
            third = 5;
            if (g_hero.unk_BF8) {
                vec_compute_object_to_target(g_hero.unk_BF8, (char *)&position, (char *)&velocity, speed);
                second = 10;
                target = g_hero.unk_BF8;
                third = 15;
            }
            spawn = effect_spawn_owned_moby_us2(&position, &velocity, hk22, target, 5);
            if (spawn)
                *(unsigned char **)(spawn + 0xB8) = hk22;
            if (g_hero.magnet_mode != 0)
                qcopy(&direction, g_hero.moby->rot_rows[2]);
            else
                gravity_get_up_direction(hk22->position, (char *)&direction, 1);
            math_build_axis_angle_quat(&rotation, (int)&direction, -0.122173056f);
            vec_rotate_by_quaternion(&rotated, &velocity, &rotation);
            spawn = effect_spawn_owned_moby_us2(&position, &rotated, hk22, target, second);
            if (spawn)
                *(unsigned char **)(spawn + 0xB8) = hk22;
            math_build_axis_angle_quat(&rotation, (int)&direction, 0.122173056f);
            vec_rotate_by_quaternion(&rotated, &velocity, &rotation);
            spawn = effect_spawn_owned_moby_us2(&position, &rotated, hk22, target, third);
            if (spawn)
                *(unsigned char **)(spawn + 0xB8) = hk22;
            entry = g_weapon_l00_table + g_item_slot_to_record[0x18];
            *(float *)vars = 1.0f / entry->cooldown;
        } else if ((((HeroView *)g_pad_state)->u[105] & g_hero.items[0].button_mask) && !get_ammo(-1) && !g_hero.item_use_locked) {
            PlayMobySound(0, 0, (char *)hk22);
        }
    }
}
