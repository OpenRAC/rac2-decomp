#include "common.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "pvars/megaturret.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"

typedef float TurretVec4[4] __attribute__((aligned(16)));

extern s32 g_megaturret_shot_param __attribute__((sda));

extern char *shot_moby_create(void *, void *, float, float, float, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned short, void *);


/* One step of an object's launch routine: fires the pending shot and counts it down. */
void megaturret_fire_shot(Moby *moby)
{
    TurretVec4 up_dir, target_pos, shot_velocity, muzzle_pos, target_motion;
    MegaturretVars *vars = moby->pvars;
    TargetInfo *target_info;
    Moby *target;
    float speed;
    WeaponRow *weapon_def;
    char *effect;

    moby_transform_joint_to_world(moby, 1, muzzle_pos);
    moby_get_facing_direction(moby->position, up_dir);
    if (vars->recoil == 0.0f) {
        if (vars->recoil_frames != 0) {
            if ((void *)vars->target != 0) {
                target_info = moby_get_target_info(vars->target);
                target = vars->target;
                qcopy(target_pos, target->position);
                if ((char *)target_info != 0) {
                    FastVecScale(target_motion, target->rot_rows[2], target_info->aim_height);
                    FastVecAdd(target_pos, target_pos, target_motion);
                }
                weapon_def = ((char *)&g_weapon_table[g_item_slot_to_record[0x29]]);
                speed = weapon_def->shot_speed * PER_SEC(1);
                FastVecSub(shot_velocity, target_pos, muzzle_pos);
                vec_scale_to_length(shot_velocity, shot_velocity, speed);
                snd_play_from_class_bank(0, 0, moby, MOBY_CLASS_MEGATURRET);
                effect = shot_moby_create(muzzle_pos, shot_velocity, 2.0f, 15.0f, 0.5f, 3.0f, 0x50, 0xC8, 1, 0, 0x10E, vars->target);
                if (effect != 0)
                    *(s32 *)(effect + 0xB8) = vars->damage;
                vars->d_001aec68 = g_megaturret_shot_param;
                vars->unk_44 = 6;
                if (--vars->shot_delay <= 0)
                    moby->state = 8;
                vars->recoil = PER_SEC(40);
            }
        }
    }
}
