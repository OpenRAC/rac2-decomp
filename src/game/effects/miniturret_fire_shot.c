#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "pvars/miniturret.h"

typedef float V4_F305058[4] __attribute__((aligned(16)));

extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern s32 g_miniturret_shot_param __attribute__((sda));

extern void moby_get_facing_direction(char *, void *);
extern char *moby_get_private_value_0(char *);
extern void FastVecScale(void *, char *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_add_transformed_or_copy(void *, void *, void *);
extern void part_add_trail_entry(char *, void *);
extern s32 PlayMobySound(s32, s32, char *);


/* One step of an object's launch routine: aims the pending hit and counts it down. */
/* Fires the Miniturret's shot at its target and uses up one round. */
void miniturret_fire_shot(Moby *moby)
{
    V4_F305058 up_dir, target_pos, shot_velocity, muzzle_pos, target_motion;
    MiniturretVars *vars = moby->pvars;
    char *target_info;
    Moby *target;
    float speed;
    WeaponRow *weapon_def;

    moby_transform_joint_to_world(moby, 1, muzzle_pos);
    moby_get_facing_direction(moby->position, up_dir);
    if (vars->timer_5C == 0.0f) {
        if (vars->recoil_frames != 0) {
            if ((void *)vars->target != 0) {
                target_info = moby_get_private_value_0((void *)vars->target);
                target = (void *)vars->target;
                qcopy(target_pos, target->position);
                if (target_info != 0) {
                    FastVecScale(target_motion, target->rot_rows[2], *(float *)(target_info + 0x10));
                    FastVecAdd(target_pos, target_pos, target_motion);
                }
                weapon_def = ((char *)&g_weapon_table[g_item_slot_to_record[0x29]]);
                speed = weapon_def->shot_speed * 0.016666668f;
                FastVecSub(shot_velocity, target_pos, muzzle_pos);
                vec_scale_to_length(shot_velocity, shot_velocity, speed);
                vec_add_transformed_or_copy(shot_velocity, shot_velocity, muzzle_pos);
                part_add_trail_entry(moby, shot_velocity);
                PlayMobySound(0, 0, moby);
                vars->timer_40 = g_miniturret_shot_param;
                vars->unk_44 = 6;
                if (--vars->shot_delay <= 0)
                    moby->state = 8;
                weapon_def = ((char *)&g_weapon_table[g_item_slot_to_record[0x29]]);
                vars->timer_5C = 1.0f / weapon_def->shots_per_second;
            }
        }
    }
}
