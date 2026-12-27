#include "common.h"
#include "units.h"
#include "pvars/hk22.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/audio.h"
#include "game/collision.h"

extern float g_hk22_speed_scale __attribute__((sda));
extern float g_beam_damping_factor_l00[];
extern int hero_set_move_state_l00_us2(int, int);
extern void hud_add_moby_marker(void *, unsigned int, int, int, int, int, float, float, float);
extern Moby *effect_spawn_owned_moby_us2(void *, void *, void *, void *, int);

/* Updates the HK22: keeps its aim and ammo marker, and fires three spread shots when the button is pressed (US2 copy of hk22_update). */
void hk22_update_us2(Moby *object) {
    Hk22Vars *vars = object->pvars;
    Vec4 aim, velocity, position, direction, rotation, rotated;
    Moby *spawn;
    Moby *target;
    unsigned int color;
    int allowed;
    float speed;
    WeaponRow *entry;
    int second, third;
    if (object->state == 0)
        object->state = 1;
    ReleaseDeadOrExpiredSlots(g_hero.moby);
    if (object->seq == object->next_seq && (object->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(object, 1, 0, 2, 0);
    object->scale = object->pclass->scale * g_hk22_speed_scale;
    g_beam_damping_factor_l00[0] = 0.1f;
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_set_move_state_l00_us2(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (vars->cooldown_left > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else color = 0x600FFF0F;
        hud_add_moby_marker(object, color, 0, 0x27, -1, 4, 2.0f, 0.0f, 90.0f);
    }
    if (g_hero.lock_target)
        g_hero.aim_target = g_hero.lock_target;
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) allowed = 0;
    } else g_hero.weapon_cooldown = 0x28;
    if (fast_dec_float_timer(vars) && !g_hero.item_use_locked && g_hero.items[0].ready_frames > 22 && allowed) {
        if ((g_pad_state.held & g_hero.items[0].button_mask) && weapon_spend_ammo(-1, 1)) {
            moby_transform_joint_to_world(object, 0, &aim);
            PlayMobySound(0, 0, object);
            anim_start_blended_with_flags(object, 2, 0, 2, 0);
            speed = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_SEEKER_GUN]])->shot_speed * PER_SEC(1);
            if (g_hero.item_near_wall == 1) {
                vec_scale_to_length(&velocity, object->rot_rows[1], -speed);
                qcopy(&position, &aim);
            } else {
                vec_scale_to_length(&velocity, &(*g_hero.facing), speed);
                qcopy(&position, &aim);
                if (g_hero.item_mode)
                    math_compute_aim_direction((char *)&velocity, &position, speed, 32.0f, DEG(40));
            }
            target = 0;
            second = 5;
            third = 5;
            if (g_hero.aim_target) {
                vec_compute_object_to_target(g_hero.aim_target, &position, &velocity, speed);
                second = 10;
                target = g_hero.aim_target;
                third = 15;
            }
            spawn = effect_spawn_owned_moby_us2(&position, &velocity, object, target, 5);
            if (spawn)
                spawn->parent = object;
            if (g_hero.magnet_mode != 0)
                qcopy(&direction, g_hero.moby->rot_rows[2]);
            else
                gravity_get_up_direction(object->position, &direction, 1);
            math_build_axis_angle_quat(&rotation, (int)&direction, -DEG(7));
            vec_rotate_by_quaternion(&rotated, &velocity, &rotation);
            spawn = effect_spawn_owned_moby_us2(&position, &rotated, object, target, second);
            if (spawn)
                spawn->parent = object;
            math_build_axis_angle_quat(&rotation, (int)&direction, DEG(7));
            vec_rotate_by_quaternion(&rotated, &velocity, &rotation);
            spawn = effect_spawn_owned_moby_us2(&position, &rotated, object, target, third);
            if (spawn)
                spawn->parent = object;
            entry = &g_weapon_table_l00[g_item_slot_to_record[ITEM_SEEKER_GUN]];
            vars->cooldown_left = 1.0f / entry->shots_per_second;
        } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1) && !g_hero.item_use_locked) {
            PlayMobySound(0, 0, object);
        }
    }
}
