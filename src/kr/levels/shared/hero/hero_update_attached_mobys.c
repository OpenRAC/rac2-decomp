#include "common.h"
#include "structs/cuboid.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "structs/moby_anim.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/cheat.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/math.h"
#include "globals/ship_trail_state.h"
#include "structs/moby_blocks.h"

extern void cancel_hero_item_animation(void);

extern WeaponRow g_weapon_table_l01[];

extern char g_item_matrix_buffers_l01[];
extern int hero_slot_item_id(int);
extern void initialize_moby_animation_blend(void *, void *, int, int, int, int);

/* The two animation slots of the item in the hero's hands: gives them their pose buffers, starts the animation of the
   item, blends them in or out (and frees one that is out), then copies the hero's rotation to `basis` and `facing`. */
extern HeroEase g_hero_joint_eases_l01[];

void hero_update_attached_mobys_kr(void)
{
    Hero *hero;
    Hero *state;
    VecQuad *matrix;
    WeaponRow *weapon;
    int item_id, animation;
    int i;

    hero = &g_hero;
    if (hero->item_anim_active && hero->item_anim_held && !get_ammo(-1))
        cancel_hero_item_animation();
    for (i = 0; i < 2; i++) {
        Hero *player = &g_hero;
        MobyAnimSlot **slot = &player->held_item_anim_blend[i];

        if (*slot) {
            (*slot)->pose_buffers[0] = g_item_matrix_buffers_l01 + i * 0xC00;
            (*slot)->pose_buffers[1] = g_item_matrix_buffers_l01 + 0x600 + i * 0xC00;
            item_id = hero_slot_item_id(0);
            if (item_id == player->item_anim_item_id) {
                weapon = (WeaponRow *)&g_weapon_table_l01[g_item_slot_to_record[item_id]].is_weapon;
                animation = weapon->fire_anim_arms;
                if (player->state.control_mode == HERO_MODE_CROUCH)
                    animation = weapon->fire_anim_arms_crouch;
                if (animation != -1 && (*slot)->next_seq != animation) {
                    player->item_hold_anim = animation;
                    initialize_moby_animation_blend(player->moby, *slot, animation, 0, 8, 1);
                }
            }
            {
                Hero *owner = &g_hero;

                AdvanceAndDecodeAnimationFrames(owner->moby, *slot);
                if (owner->item_anim_fade) {
                    if (owner->item_anim_fade == 2)
                        ApproachValue(&(*slot)->weight, 0.0f, 0.25f);
                    else
                        ApproachValue(&(*slot)->weight, 0.0f, 0.07f);
                    hero = &g_hero;
                    if ((*slot)->weight == 0.0f) {
                        release_moby_animation_slot(hero->moby, slot);
                        return;
                    }
                } else {
                    ApproachValue(&(*slot)->weight, 1.0f, 0.2f);
                    if (((*slot)->events & MOBY_ANIM_LOOPED) && !owner->item_anim_held) {
                        owner->item_anim_fade = 1;
                        (*slot)->speed = 0.0f;
                        owner->item_anim_active = 0;
                        return;
                    }
                }
            }
        }
    }
    matrix = (VecQuad *)g_hero.basis;
    state = &g_hero;
    {
        Moby *moby = state->moby;
        float tilt = 0.0f;
        Vec4 tilt_basis[3];
        Vec4 tilt_rot;

        matrix[0] = *(VecQuad *)moby->rot_rows[0];
        matrix[1] = *(VecQuad *)moby->rot_rows[1];
        matrix[2] = *(VecQuad *)moby->rot_rows[2];
        if (state->locked_on == 0)
            tilt = FastAddRotations(g_hero_joint_eases_l01[HERO_JOINT_HEAD_BASE].rot.f[2], g_hero_joint_eases_l01[HERO_JOINT_NECK].rot.f[2]);
        qzero_nc(&tilt_rot);
        tilt_rot.f[2] = tilt;
        euler_rotation_basis(tilt_basis, &tilt_rot);
        {
            Hero *owner;
            VecQuad *turned = (VecQuad *)g_hero.basis;

            multiply_matrix3x3(turned, turned, tilt_basis);
            owner = &g_hero;
            vec_clear_128(owner->facing);
            owner->facing[0] = 1.0f;
            matrix_mul_vec3(owner->facing, owner->facing, turned);
            *(VecQuad *)owner->held_pose_rot = *(VecQuad *)owner->motion.rot;
            if (!owner->gravity_mode)
                owner->held_pose_rot[2] = FastAddRotations(owner->held_pose_rot[2], tilt);
        }
    }
}

/* rac1-decomp src/overlays/shared/mobyutil_0026E8E0.c: func_L01_0026F090 */
// Walks a list of moby indices and sets the state byte of each one that is non-negative.

/* Retail compares the vertical speed on landing, then stores the same value on both sides of the
 * test, so this call's arms merge at jump2 and only the comparison stays behind. */
static inline void MotionLandingSpeed(float *speed, float rising, float falling)
{
    if (0 < *speed) {
        *speed = rising;
    } else {
        *speed = falling;
    }
}

/* A moby class of type 0x12 is exempt from the trigger's visibility switches. */
#define SPATIAL_TRIGGER_EXEMPT(p) \
    ((p) && (p)->pclass && (p)->pclass->type == MOBY_TYPE_WATER)

#undef SPATIAL_TRIGGER_EXEMPT
