/* func_L00_003C8A90 (UpdateLockOnWeapon): gathers the mobys in a cone ahead of the weapon, marks
 * each one, fires a shot at the target with a cooldown from the weapon table and sets a muzzle
 * light. It needs its own unit for -frac2-zero-ti-por and -frac2-hazard-labels.
 */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"


typedef struct Moby Moby;
struct Moby {
    u8 pad00[0x10];
    Vec4 position;
    u8 state;
    u8 pad21[3];
    struct { u8 pad00[0x46]; s16 kind; } *model;
    u8 pad28[9];
    u8 alive;
    s16 health;
    u8 pad34[0xE];
    u8 animation;
    u8 pad43[5];
    float scale;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    void *vars;
    u8 pad6C[0x3E];
    s16 objectClass;
    u8 padAC[0xC];
    Moby *owner;
    u8 padBC[4];
    Vec4 right;
    Vec4 forward;
    Vec4 up;
};

typedef struct {
    float cooldown;
    u8 pad04[0xC];
    Moby *target;
    u8 pad14[8];
    s16 light_slot;
    s16 flash_timer;
    int unknown20;
    int sound;
} Vars;

typedef struct { float red, green, blue, pad0C; Vec4 pos; } Light;
typedef struct { u8 pad00[0x54]; float rate; u8 pad58[0x88]; } WeaponEntry;
typedef struct { int unknown00[6]; Moby *hit; } CollisionResult;
typedef struct { int a, b, c; } AimConfig;
typedef float Vec[4] __attribute__((aligned(16)));

extern PadState g_pad_state;
extern u8 g_item_slot_to_record[];
extern int g_game_l00_mode;
extern int g_charge_weapon_fire_held;
extern AimConfig g_charge_aim_config;
extern float g_camera_l00_position[];
extern Moby *g_area_hit_targets[];
extern CollisionResult g_collision_result;
extern WeaponRow g_weapon_l00_table[];
extern Light g_light_table[];
extern u8 g_lock_on_weapon_rumble_waves[];
extern u8 g_default_vector[] __attribute__((sda));

extern int fast_dec_float_timer(void *);
extern int hero_l00_set_move_state(int, int);
extern int fast_dec_word_timer(void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastMemZero16(void *, int);
extern void ReleaseDeadOrExpiredSlots(void *);
extern char *SelectBestTargetInCone(void *, void *, float, float, void *, void *, int, int, float, float, float, int, void *);
extern char *moby_get_private_value_0(void *);
extern float fast_vec_dist(void *, void *);
extern float math_fabs(float);
extern void hud_add_moby_marker(void *, float, unsigned int, void *, int, float, int, float, int);
extern int get_ammo(int);
extern void start_equipped_item_animation(void);
extern int coll_process_hit(float, void *, int, void *, void *);
extern int moby_is_in_special_class_range(void *);
extern int PlayMobySound(int, int, void *);
extern void weapon_spawn_muzzle_burst(void *);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern int actuator_play_waves(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern char *pair_choose_owner_for_key(void *, void *, int, int *, int);
extern void KeyOwnerTableInsert(void *, void *, int);
extern Moby *SpawnAimedProjectile(void *, void *, void *, void *, float, float, float, float);
extern int weapon_spend_ammo(int, int);
extern void actuator_end_looping_waves(int);
extern void cancel_hero_item_animation(void);
extern float IntToFloat(int);
extern int part_l00_alloc_effect_slot_2(void *, float, float, float, float, float);
extern int FastDecTimer(void *);
extern void gfx_free_point_light(int);


/* Passes its arguments straight on to hud_add_moby_marker to put a marker on a target. */
static __inline__ void MarkTarget(void *moby, float alpha, unsigned int color, void *position, int kind, float a, int b, float c, int d)
{
    hud_add_moby_marker(moby, alpha, color, position, kind, a, b, c, d);
}

/* Per-frame update of a lock-on weapon moby: marks the mobys in a cone ahead, fires a shot at
   the chosen target when the fire button is held and the cooldown is over, and runs the muzzle
   light. */
void UpdateLockOnWeapon(Moby *moby)
{
    Vars *vars = moby->vars;
    Vec4 aim_dir, origin, marker_pos;
    Moby *candidates[32];
    int candidate_count;
    int can_fire;
    int i, j;
    Moby *target;
    int animation;
    Moby **candidate_list;

    if (moby->state == 0) {
        vars->flash_timer = 0;
        vars->light_slot = -1;
        vars->target = 0;
        vars->unknown20 = 0;
        moby->state = 1;
        vars->sound = -1;
    }
    fast_dec_float_timer(vars);
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_l00_set_move_state(HERO_STATE_LOOK_WITH_WEAPON, 1);
    can_fire = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (fast_dec_word_timer(&g_hero.weapon_cooldown) == 0)
            can_fire = 0;
    } else {
        g_hero.weapon_cooldown = 0x28;
    }
    if ((s32)g_hero.lock_target != 0)
        *(s32 *)&g_hero.unk_BF8 = (s32)g_hero.lock_target;
    vars->unknown20 = 0;
    if (g_hero.item_near_wall != 0) {
        FastVecScale(&aim_dir, &moby->forward, -1.0f);
    } else {
        qcopy(&aim_dir, g_hero.facing);
    }
    FastVecScale(&origin, ((char *)g_hero.moby) + 0xE0, 0.75f);
    FastVecAdd(&origin, g_hero.motion.pos, &origin);
    candidate_count = 0;
    FastMemZero16(candidates, 0x80);
    ReleaseDeadOrExpiredSlots(moby);
    /* Two scopes: config shares its slot with the vectors declared further down. */
    {
    {
        AimConfig config = g_charge_aim_config;

        SelectBestTargetInCone(&moby->position, &aim_dir, 0.436332345f, 0.436332345f, &candidate_count, candidates, 0x20, 0, 48.0f, 0.785398245f, 0.785398245f, 1, &config);
    }
    }
    i = 0;
    candidate_list = candidates;
    if (candidate_count > 0) {
        do {
            float height = 0.0f;
            float *info = (float *)moby_get_private_value_0(candidate_list[i]);

            if (info != 0)
                height = info[4];
            if ((s32)g_hero.lock_target == 0) {
                float scaled_distance = fast_vec_dist(g_camera_l00_position, &candidate_list[i]->position) * 0.00666666683f;

                FastVecScale(&marker_pos, &candidate_list[i]->up, height);
                FastVecAdd(&marker_pos, &candidate_list[i]->position, &marker_pos);
                MarkTarget(moby, math_fabs(0.9f - scaled_distance * 0.65f), 0xFF0FFF0F, &marker_pos, 0x26, 0.0f, -1, 90.0f, 4);
            }
            i++;
        } while (i < candidate_count);
    }
    target = 0;
    if (g_game_l00_mode == 0 && vars->cooldown == 0.0f && g_hero.item_use_locked == 0 &&
        ((u32)g_pad_state.held &g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 0x17 && can_fire != 0) {
        if ((s32)g_hero.lock_target != 0)
            *(s32 *)&g_hero.unk_BF8 = (s32)g_hero.lock_target;
        if (get_ammo(-1)) {
            Vec start, side_offset, muzzle, offset;
            int hit_count;
            float target_height;
            float *info;
            Moby *shot;

            start_equipped_item_animation();
            FastVecScale(start, &moby->forward, -1.0f);
            FastVecAdd(start, start, &moby->position);
            FastVecScale(side_offset, &moby->right, 0.275f);
            FastVecAdd(start, start, side_offset);
            hit_count = coll_process_hit(1.0f, start, 1, g_hero.moby, 0);
            if (hit_count != 0) {
                for (j = 0; j < hit_count; j++) {
                    Moby *hit = g_area_hit_targets[j];
                    float *hp = (float *)moby_get_private_value_0(hit);

                    if (hit->alive != 0 && hit->health > 0 && hit != 0 && hit->state != 0xFE && hit->state != 0xFD &&
                        hit->objectClass != 0xC87 /* moby class 3207 */ && hit->objectClass != 0xECC /* moby class 3788 */ && hp != 0 &&
                        (*hp > 0.0f || moby_is_in_special_class_range(hit) != 0) && (hit->model == 0 || hit->model->kind != 5)) {
                        target = g_collision_result.hit;
                        vars->target = target;
                        break;
                    }
                }
            }
            target_height = 0.0f;
            PlayMobySound(1, 0, moby);
            vars->flash_timer = 0xF;
            weapon_spawn_muzzle_burst(moby);
            anim_start_blended_with_flags(moby, 2, 0, 1, 0);
            moby->scale = 0.9f;
            vars->sound = actuator_play_waves(g_lock_on_weapon_rumble_waves);
            *(VecQuad *)offset = 0;
            offset[0] = 0.513000011f;
            offset[1] = -1.0f;
            offset[2] = 0.182999998f;
            offset[3] = 1.0f;
            matrix_mul_vec3(offset, offset, &moby->right);
            FastVecAdd(muzzle, &moby->position, offset);
            if (target == 0) {
                int locked = 0;

                target = (Moby *)pair_choose_owner_for_key(moby, candidates, candidate_count, &locked, -1);
                if (target == 0)
                    goto fire;
                if (locked != 0)
                    KeyOwnerTableInsert(moby, target, 0x14);
            }
            info = (float *)moby_get_private_value_0(target);
            if (info != 0)
                target_height = info[4];
        fire:
            if (g_hero.unk_BF8 != 0)
                shot = SpawnAimedProjectile(moby, muzzle, g_hero.unk_BF8, g_default_vector, target_height, 2.0f, 5.0f, 0.6f);
            else
                shot = SpawnAimedProjectile(moby, muzzle, target, g_default_vector, target_height, 2.0f, 5.0f, 0.6f);
            if (shot != 0)
                shot->owner = moby;
            weapon_spend_ammo(-1, 1);
            g_charge_weapon_fire_held = 1;
        } else if (((u32)g_pad_state.pressed &g_hero.items[0].button_mask) || g_charge_weapon_fire_held == 1) {
            PlayMobySound(2, 0, moby);
            g_charge_weapon_fire_held = 0;
        }
        if (!((u32)g_pad_state.held &g_hero.items[0].button_mask) || g_hero.item_anim_active == 0) {
            if (vars->sound >= 0) {
                actuator_end_looping_waves(vars->sound);
                vars->sound = -1;
                cancel_hero_item_animation();
            }
        }
        {
            WeaponEntry *weapon = (WeaponEntry *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_RYNO_II]].is_weapon;

            vars->cooldown = 1.0f / weapon->rate;
        }
    }
    animation = moby->animation;
    if (animation == 2) {
        if (moby->flags & 2)
            anim_start_blended_with_flags(moby, 1, 0, 1, 0);
        if (moby->animation == animation)
            goto done;
    }
    if (vars->flash_timer > 0) {
        float red, green, blue, t;
        Vec light_pos, light_dir, offset;

        if (vars->flash_timer >= 0xD) {
            float scale = 1.0f / IntToFloat(3);

            red = IntToFloat(0xF - vars->flash_timer) * scale;
            green = IntToFloat(0xF - vars->flash_timer) * (scale * 0.8f);
            t = IntToFloat(0xF - vars->flash_timer);
            scale *= 0.5f;
            blue = t * scale;
        } else {
            float scale = 1.0f / IntToFloat(0xC);

            red = IntToFloat(vars->flash_timer) * scale;
            green = IntToFloat(vars->flash_timer) * (scale * 0.8f);
            t = IntToFloat(vars->flash_timer);
            scale *= 0.5f;
            blue = t * scale;
        }
        if (g_hero.item_near_wall != 0) {
            FastVecScale(light_dir, &moby->forward, -1.0f);
            *(VecQuad *)offset = 0;
            offset[0] = 0.513000011f;
            offset[1] = -1.0f;
            offset[2] = 0.182999998f;
            offset[3] = 1.0f;
            matrix_mul_vec3(offset, offset, &moby->right);
            FastVecAdd(light_pos, &moby->position, offset);
        } else {
            qcopy(light_dir, g_hero.facing);
            *(VecQuad *)offset = 0;
            offset[0] = 0.513000011f;
            offset[1] = -1.0f;
            offset[2] = 0.182999998f;
            offset[3] = 1.0f;
            matrix_mul_vec3(offset, offset, &moby->right);
            FastVecAdd(light_pos, &moby->position, offset);
        }
        FastVecAdd(light_pos, light_pos, light_dir);
        FastVecScale(offset, ((char *)g_hero.moby) + 0xE0, 0.3f);
        FastVecAdd(light_pos, light_pos, offset);
        if (vars->light_slot == -1) {
            vars->light_slot = part_l00_alloc_effect_slot_2(light_pos, 8.0f, 0.0f, red, green, blue);
        } else {
            Light *light = &g_light_table[vars->light_slot];

            qcopy(&light->pos, light_pos);
            light->pos.f[3] = 8.0f;
            light->red = red;
            light->green = green;
            light->blue = blue;
        }
        FastDecTimer(&vars->flash_timer);
        return;
    }
done:
    if (vars->light_slot != -1) {
        gfx_free_point_light(vars->light_slot);
        vars->light_slot = -1;
        vars->flash_timer = 0;
    }
}
