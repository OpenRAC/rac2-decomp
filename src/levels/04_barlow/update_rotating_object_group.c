#include "common.h"
#include "units.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/animation.h"
#include "pvars/rotating_object_group.h"



extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern char g_str_debug_stub_message[];
/* Integer and FP parameters retain their order within each EE argument bank. */
extern f32 math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern void STUB_printf(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *part_vars;
    /* 0x6C */ u8 pad_6C[0x8C];
    /* 0xF8 */ f32 unk_F8;
} UpdateRotatingObjectGroupPart;

/* Turns a ring of four linked objects a quarter turn at a time, pausing between turns and playing a sound while they turn. */
void UpdateRotatingObjectGroup(Moby *moby_ptr)
{
    RotatingObjectGroupVars *vars = moby_ptr->pvars;
    unsigned char part_pos[16] __attribute__((aligned(16))),
        old_pos[16] __attribute__((aligned(16))),
        delta[16] __attribute__((aligned(16))),
        rot[16] __attribute__((aligned(16)));

    switch (moby_ptr->state) {
    case 0: {
        float initialZ = moby_ptr->position[2];

        moby_ptr->update_dist = 128;
        moby_ptr->draw_dist = 128;
        vars->initial_height = initialZ;
        vars->stop_frame = 30;
        vars->selected = 2;
        vars->sound = -1;
        vars->target_angle = FastAddRotations(moby_ptr->rot[2], DEG(90));
        if (vars->direction)
            vars->target_angle = fast_subtract_rotations(moby_ptr->rot[2], DEG(90));
        anim_start_blended(moby_ptr, 1, 0, 0);
        moby_set_state(moby_ptr, 1, -1);
        {
            int i;
            for (i = 0; i < 4; i++) {
                Moby *part;
                char *part_vars;
                part = &g_moby_pool_start_l04[vars->ids[i]];
                part_vars = part->pvars;
                ((RotatingObjectGroupVars *)part_vars)->unk_5C |= 1;
                part->update_dist = 128;
                part->draw_dist = 128;
            }
        }
        if (vars->direction)
            anim_start_blended(moby_ptr, 2, 0, 0);
        moby_ptr->anim_speed = 1.0f / 3;
        break;
    }
    case 1: {
        VoicePoolRow *part;
        float frame;

        frame = moby_get_anim_value(moby_ptr);
        part = VOICE_ROW(vars->sound);
        if ((char *)part->voice.moby != moby_ptr || !part->voice.state)
            vars->sound = PlayMobySound(0, 4, moby_ptr);
        if (!vars->direction)
            math_approach_target_with_direction_mode(&moby_ptr->rot[2], vars->target_angle, &vars->turn_speed,
                         DEG_PER_SEC_SQ(40), DEG_PER_SEC_SQ(40), PER_SEC(DEG(240)), 0);
        else
            math_approach_target_with_direction_mode(&moby_ptr->rot[2], vars->target_angle, &vars->turn_speed,
                         DEG_PER_SEC_SQ(40), DEG_PER_SEC_SQ(40), PER_SEC(DEG(240)), 0);
        euler_rotation_basis(moby_ptr->rot_rows, moby_ptr->rot);
        {
            int i;
            for (i = 0; i < 4; i++) {
                char *part, *part_vars;
                part = &g_moby_pool_start_l04[vars->ids[i]];
                part_vars = ((UpdateRotatingObjectGroupPart *)part)->part_vars;
                /* oldPos is a separate stack vector; subsequent accesses use part. */
                qcopy_nc(old_pos, part + 0x10);
                moby_transform_joint_to_world(moby_ptr, i, part_pos);
                vec_copy(part + 0x10, part_pos);
                vec_copy(rot, part + 0xF0);
                if (vars->direction)
                    ((UpdateRotatingObjectGroupPart *)part)->unk_F8 = FastAddRotations(moby_ptr->rot[2], 0.008726647f);
                FastVecSub(delta, part + 0x10, old_pos);
                if (vars->selected == i && vars->direction)
                    moby_ride_from_poses(part_vars + 0x20, delta, rot, part + 0xF0);
                else
                    moby_ride_from_poses(part_vars + 0x20, delta, rot, rot);
            }
        }
        if (frame == vars->stop_frame) {
            vars->timer = vars->duration;
            moby_ptr->anim_speed = 0;
            vars->stop_frame += 30;
            if (vars->stop_frame >= 120)
                vars->stop_frame = 0;
            moby_set_state(moby_ptr, 2, -1);
            vars->turn_speed = 0;
        }
        break;
    }
    case 2: {
        {
            int i = vars->sound;
            VoicePoolRow *part;

            if (i != -1) {
                part = VOICE_ROW(i);
                if ((char *)part->voice.moby == moby_ptr && part->voice.state)
                    snd_stop_voice(i);
            }
            vars->sound = -1;
        }
        if (fast_dec_word_timer(&vars->timer)) {
            if (++vars->selected >= 4) {
                STUB_printf(g_str_debug_stub_message);
                vars->selected = 0;
            }
            vars->target_angle = FastAddRotations(moby_ptr->rot[2], DEG(90));
            if (vars->direction)
                vars->target_angle = fast_subtract_rotations(moby_ptr->rot[2], DEG(90));
            moby_set_state(moby_ptr, 1, -1);
            moby_ptr->position[2] = vars->initial_height;
            moby_ptr->anim_speed = 1.0f / 3;
        } else if (vars->timer < 25) {
            moby_ptr->position[2] = vars->initial_height;
            moby_ptr->position[2] += -FastSin(IntToFloat(vars->timer) * 0.12566361f) * 0.25f;
        }
        {
            int i;
            for (i = 0; i < 4; i++) {
                char *part, *part_vars;
                part = &g_moby_pool_start_l04[vars->ids[i]];
                part_vars = ((UpdateRotatingObjectGroupPart *)part)->part_vars;
                qcopy_nc(old_pos, part + 0x10);
                moby_transform_joint_to_world(moby_ptr, i, part_pos);
                vec_copy(part + 0x10, part_pos);
                FastVecSub(delta, part + 0x10, old_pos);
                moby_ride_from_poses(part_vars + 0x20, delta, part + 0xF0, part + 0xF0);
            }
        }
        break;
    }
    }
    if (moby_ptr->state_time <= 0xFFFE)
        ++moby_ptr->state_time;
}
