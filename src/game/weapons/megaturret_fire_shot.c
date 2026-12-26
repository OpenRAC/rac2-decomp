#include "include_asm.h"
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "pvars/megaturret.h"

typedef float TurretVec4[4] __attribute__((aligned(16)));

extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern s32 g_megaturret_shot_param __attribute__((sda));

extern void moby_get_facing_direction(char *, void *);
extern char *moby_get_private_value_0(char *);
extern void FastVecScale(void *, char *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_add_transformed_or_copy(void *, void *, void *);
extern s32 snd_play_from_class_bank(s32, s32, char *, s32);
extern char *shot_moby_create(void *, void *, float, float, float, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned short, void *);


/* One step of an object's launch routine: fires the pending shot and counts it down. */
void megaturret_fire_shot(Moby *moby)
{
    TurretVec4 up_dir, target_pos, shot_velocity, muzzle_pos, target_motion;
    MegaturretVars *vars = moby->pvars;
    char *target_info;
    Moby *target;
    float speed;
    WeaponRow *weapon_def;
    char *effect;

    moby_transform_joint_to_world(moby, 1, muzzle_pos);
    moby_get_facing_direction(moby->position, up_dir);
    if (vars->recoil == 0.0f) {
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
                snd_play_from_class_bank(0, 0, moby, MOBY_CLASS_MEGATURRET);
                effect = shot_moby_create(muzzle_pos, shot_velocity, 2.0f, 15.0f, 0.5f, 3.0f, 0x50, 0xC8, 1, 0, 0x10E, (void *)vars->target);
                if (effect != 0)
                    *(s32 *)(effect + 0xB8) = vars->damage;
                vars->d_001aec68 = g_megaturret_shot_param;
                vars->unk_44 = 6;
                if (--vars->shot_delay <= 0)
                    moby->state = 8;
                vars->recoil = 0.6666667f;
            }
        }
    }
}
