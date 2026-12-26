#include "common.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "pvars/maktar_beam_emitter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/math.h"

extern char g_sound_l02_record_table[];
extern char g_camera_l02_position[];
extern u8 g_unlock_flag_c __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern u8 g_message_queue[];
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u16 g_beam_emitter_id;
extern void part_throw_front_sparks_pal(u8 *);
extern void beam_draw_wavy_to_target_pal(u8 *);
extern s32 g_hovering_object_count __attribute__((sda));
extern u8 g_moby_nibble_table[];
extern int g_current_map_index __attribute__((sda));

/* Steps the actor by its kind byte (+0x20). Kind 0 releases it (DeleteMoby) when the table byte
   of its owner (g_moby_group_flags, indexed by the byte at +0xB0 and g_current_map_index) has bit 7 set; otherwise
   it takes twice the size at +0x24 of its type record, sets or clears bit 15 of its flags at +0x34
   by math_random_int_below(2), starts state 1 and draws the block's two phases (+4 and +0x14) with
   math_random_angle. Kind 1 keeps its slot record (the index at +0x18 of the block) alive, eases the
   block's float at +0xC to 0 or 1 by whether vec_distance_xy puts the actor farther than 64.0 from
   g_camera_l02_position, registers beam_draw_wavy_to_target_pal while it is nonzero, and when the entity found by
   moby_get_hit (a record whose halfword at +0xAA is 0x9C8) is within 5.0 starts state 2 and gives
   the slot up. Kind 2 only runs the common tail, which steps the two phases (FastAddRotations), puts
   0.5 * sin(phase) + the base at +8 into the actor's float at +0x18 and runs the counter at +0x10
   down by 1/15, wrapping it into [-1, 1]. The first slot lookup is a separate block-local pointer
   from the one in the state-2 arm (retail keeps them in different registers). */
void beam_emitter_update_pal(Moby *moby) {
    MaktarBeamEmitterVars *vars = moby->pvars;
    Impact *contact;
    Moby *target;
    s32 slot;
    float value;

    switch (moby->state) {
    case 0:
        if (g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80) {
            DeleteMoby(moby);
            return;
        }
        moby->scale = moby->pclass->scale * 2.0f;
        if (math_random_int_below(2))
            moby->flags |= MOBY_MIRRORED;
        else
            moby->flags &= ~MOBY_MIRRORED;
        moby_set_state(moby, 1, -1);
        vars->base_z = moby->position[2];
        vars->angle = math_random_angle();
        vars->angle_2 = math_random_angle();
        break;
    case 1:
        if (moby->in_view != 0)
            part_throw_front_sparks_pal(moby);
        {
            u8 *own_record = (u8 *)g_sound_l02_record_table + vars->sound * 0x70;

            if (*(u8 **)(own_record + 0x88) != moby || own_record[0x74] == 0)
                vars->sound = PlayMobySound(0, 4, moby);
        }
        value = vec_distance_xy(moby->position, g_camera_l02_position);
        if (value > 64.0f)
            ApproachValue(&vars->power, 0.0f, PAL_SPEED(PER_SEC(1)));
        else
            ApproachValue(&vars->power, 1.0f, PAL_SPEED(PER_SEC(1)));
        if (vars->power != 0.0f)
            gfx_add_draw_callback_first((void *)beam_draw_wavy_to_target_pal, moby);
        contact = moby_get_hit(moby, 0x10000, 0);
        if (contact != 0) {
            target = contact->source;
            if (target != 0 && target->oclass == 0x9C8 &&
                fast_vec_dist(moby->position, target->position) < 5.0f) {
                g_beam_emitter_id = 0xFFFF;
                moby_set_state(moby, 2, -1);
                moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
                moby->collision = 0;
                slot = vars->sound;
                if (slot != -1) {
                    u8 *sound_record = (u8 *)g_sound_l02_record_table + slot * 0x70;

                    if (*(u8 **)(sound_record + 0x88) == moby && sound_record[0x74] != 0)
                        snd_stop_voice(slot);
                }
                vars->sound = -1;
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        break;
    }
    vars->angle = FastAddRotations(vars->angle, 0.06981318f);
    vars->angle_2 = FastAddRotations(vars->angle_2, -PAL_SPEED(PER_SEC(DEG(360))));
    moby->position[2] = FastSin(vars->angle) * 0.5f + vars->base_z;
    value = vars->fall + -PAL_SPEED(PER_SEC(4));
    vars->fall = value;
    if (value > 1.0f)
        vars->fall = value - 1.0f;
    else if (value < -1.0f)
        vars->fall = value + 1.0f;
}
