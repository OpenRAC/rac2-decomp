#include "common.h"
#include "enums/item_id.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"

#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "pvars/miniturret.h"
typedef float V4_F305058[4] __attribute__((aligned(16)));
extern s32 g_miniturret_shot_param __attribute__((sda));
extern void part_add_trail_entry_pal(char *, void *);

/* One step of an object's launch routine: aims the pending hit and counts it down. */
void miniturret_fire_shot_pal(Moby *moby)
{
    V4_F305058 up_dir, target_pos, shot_velocity, muzzle_pos, target_motion;
    MiniturretVars *vars = moby->pvars;
    TargetInfo *target_info;
    Moby *target;
    float speed;
    WeaponRow *weapon_def;

    moby_transform_joint_to_world(moby, 1, muzzle_pos);
    moby_get_facing_direction(moby->position, up_dir);
    if (vars->timer_5C == 0.0f) {
        if (vars->recoil_frames != 0) {
            if ((void *)vars->target != 0) {
                target_info = moby_get_target_info(vars->target);
                target = vars->target;
                qcopy(target_pos, target->position);
                if ((char *)target_info != 0) {
                    FastVecScale(target_motion, target->rot_rows[2], target_info->aim_height);
                    FastVecAdd(target_pos, target_pos, target_motion);
                }
                weapon_def = ((char *)&g_weapon_table[g_item_slot_to_record[ITEM_MINITURRET_GLOVE]]);
                speed = weapon_def->shot_speed * PAL_SPEED(PER_SEC(1));
                FastVecSub(shot_velocity, target_pos, muzzle_pos);
                vec_scale_to_length(shot_velocity, shot_velocity, speed);
                vec_add_transformed_or_copy(shot_velocity, shot_velocity, muzzle_pos);
                part_add_trail_entry_pal(moby, shot_velocity);
                PlayMobySound(0, 0, moby);
                vars->timer_40 = PAL_FRAMES(g_miniturret_shot_param);
                vars->unk_44 = 5;
                if (--vars->shot_delay <= 0)
                    moby->state = MINITURRET_EXPLODES;
                weapon_def = ((char *)&g_weapon_table[g_item_slot_to_record[ITEM_MINITURRET_GLOVE]]);
                vars->timer_5C = 1.0f / weapon_def->shots_per_second;
            }
        }
    }
}
