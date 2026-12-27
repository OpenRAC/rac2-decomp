#include "common.h"
#include "enums/item_id.h"
#include "moby_classes.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"

#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "pvars/megaturret.h"
typedef float V4_F307808[4] __attribute__((aligned(16)));
extern s32 g_megaturret_shot_param __attribute__((sda));
extern char *shot_moby_create_pal(void *, void *, float, float, float, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned short, void *);

/* One step of an object's launch routine: fires the pending shot and counts it down. */
void megaturret_fire_shot_pal(Moby *moby)
{
    V4_F307808 up_dir, target_pos, shot_velocity, muzzle_pos, target_motion;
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
                weapon_def = ((char *)&g_weapon_table[g_item_slot_to_record[ITEM_MINITURRET_GLOVE]]);
                speed = weapon_def->shot_speed * PAL_SPEED(PER_SEC(1));
                FastVecSub(shot_velocity, target_pos, muzzle_pos);
                vec_scale_to_length(shot_velocity, shot_velocity, speed);
                snd_play_from_class_bank(0, 0, moby, MOBY_CLASS_MEGATURRET);
                effect = shot_moby_create_pal(muzzle_pos, shot_velocity, 2.0f, 15.0f, 0.5f, 3.0f, 0x50, 0xC8, 1, 0, 0x10E, vars->target);
                if (effect != 0)
                    *(s32 *)(effect + 0xB8) = vars->damage;
                vars->life_timer = PAL_FRAMES(g_megaturret_shot_param);
                vars->burst_frames = 5;
                if (--vars->shot_delay <= 0)
                    moby->state = MEGATURRET_EXPLODES;
                vars->recoil = PER_SEC(40);
            }
        }
    }
}
