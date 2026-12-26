#include "include_asm.h"

#include "common.h"
#include "pvars/hk22.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"
typedef union { unsigned char b[0x2600]; signed char c[0x2600]; short h[0x1300]; unsigned short uh[0x1300]; int i[0x980]; unsigned int u[0x980]; float f[0x980]; char *ptr[0x980]; VecQuad q[0x260]; } HeroView;
extern PadState g_pad_state;
#define PAD ((HeroView *)D_00138180)
typedef struct { char prefix[0x50]; float speed, cooldown; char suffix[0xE0-0x58]; } ShotTuning;
extern WeaponRow g_weapon_l00_table[];
extern u8 g_item_slot_to_record[];
extern float g_hk22_speed_scale __attribute__((sda));
extern float g_weapon_effect_scale[];
extern void ReleaseDeadOrExpiredSlots(void *);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern s32 hero_l00_set_move_state_pal(int, int);
extern void hud_add_moby_marker(void *, unsigned int, int, int, int, int, float, float, float);
extern int fast_dec_word_timer(void *);
extern int fast_dec_float_timer(void *);
extern int weapon_spend_ammo(int, int);
extern int get_ammo(int);
extern int PlayMobySound(int, int, char *);
extern void vec_scale_to_length(void *, void *, float);
extern void math_compute_aim_direction(char *, char *, float, float, float);
extern void vec_compute_object_to_target(char *, char *, char *, float);
extern char *effect_spawn_owned_moby_pal(void *, void *, void *, void *);
extern void gravity_get_up_direction(char *, char *, int);
extern void math_build_axis_angle_quat(void *, int, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);

/* Updates the HK-22: when the fire button is pressed and the weapon is ready, it fires three shots in a small spread, aimed at the locked-on target if there is one, and starts the cooldown (PAL: 50 Hz). */
void hk22_update_pal(Moby *object) {
    Hk22Vars *state = object->pvars;
    Vec4 aim, velocity, position, direction, rotation, rotated;
    char *spawn, *target;
    unsigned int color;
    int allowed;
    float speed;
    ShotTuning *entry;
    if (object->state == 0)
        object->state = 1;
    ReleaseDeadOrExpiredSlots(g_hero.moby);
    if (object->seq == object->next_seq && (object->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(object, 1, 0, 2, 0);
    object->scale = object->pclass->scale * g_hk22_speed_scale;
    g_weapon_effect_scale[0] = 0.1f;
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_l00_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (state->cooldown_left > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else color = 0x600FFF0F;
        hud_add_moby_marker(object, color, 0, 0x27, -1, 4, 2.0f, 0.0f, 90.0f);
    }
    if (g_hero.lock_target)
        g_hero.aim_target = g_hero.lock_target;
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) allowed = 0;
    } else g_hero.weapon_cooldown = 0x21;
    if (fast_dec_float_timer(state) && !g_hero.item_use_locked && g_hero.items[0].ready_frames > 18 && allowed) {
        if ((g_pad_state.held & g_hero.items[0].button_mask) && weapon_spend_ammo(-1, 1)) {
            moby_transform_joint_to_world((char *)object, 0, (char *)&aim);
            PlayMobySound(0, 0, (char *)object);
            anim_start_blended_with_flags(object, 2, 0, 2, 0);
            speed = (&g_weapon_l00_table[g_item_slot_to_record[ITEM_SEEKER_GUN]])->shot_speed * 0.020000001f;
            if (g_hero.item_near_wall == 1) {
                vec_scale_to_length(&velocity, object->rot_rows[1], -speed);
                qcopy(&position, &aim);
            } else {
                vec_scale_to_length(&velocity, &(*(Vec4 *)g_hero.facing), speed);
                qcopy(&position, &aim);
                if (g_hero.item_mode)
                    math_compute_aim_direction((char *)&velocity, (char *)&position, speed, 32.0f, 0.6981318f);
            }
            target = 0;
            if (g_hero.aim_target) {
                vec_compute_object_to_target(g_hero.aim_target, (char *)&position, (char *)&velocity, speed);
                target = g_hero.aim_target;
            }
            spawn = effect_spawn_owned_moby_pal(&position, &velocity, object, target);
            if (spawn)
                *(unsigned char **)(spawn + 0xB8) = object;
            if (g_hero.magnet_mode != 0)
                qcopy(&direction, g_hero.moby->rot_rows[2]);
            else
                gravity_get_up_direction(object->position, (char *)&direction, 1);
            math_build_axis_angle_quat(&rotation, (int)&direction, -0.122173056f);
            vec_rotate_by_quaternion(&rotated, &velocity, &rotation);
            spawn = effect_spawn_owned_moby_pal(&position, &rotated, object, target);
            if (spawn)
                *(unsigned char **)(spawn + 0xB8) = object;
            math_build_axis_angle_quat(&rotation, (int)&direction, 0.122173056f);
            vec_rotate_by_quaternion(&rotated, &velocity, &rotation);
            spawn = effect_spawn_owned_moby_pal(&position, &rotated, object, target);
            if (spawn)
                *(unsigned char **)(spawn + 0xB8) = object;
            entry = (ShotTuning *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_SEEKER_GUN]];
            state->cooldown_left = 1.0f / entry->cooldown;
        } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1) && !g_hero.item_use_locked) {
            PlayMobySound(0, 0, (char *)object);
        }
    }
}
