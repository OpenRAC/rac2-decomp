#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarBeamEmitterVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 sound;
} MaktarBeamEmitterVars;

extern void moby_set_state();
extern float FastSin(float);
extern char g_sound_l02_record_table[];
extern void snd_stop_voice(int);
extern int math_random_int_below(int);
extern float fast_vec_dist(void *, void *);
extern void *moby_get_hit(void *, int, int);
extern char g_camera_l02_position[];
extern u8 g_unlock_flag_c __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern u8 g_message_queue[];
extern s32 req_push_queue(u8 *, s32);
extern s32 req_launch_queued(u8 *);
extern void DeleteMoby(u8 *);
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u16 g_beam_emitter_id;
extern int math_random_int_below(int);
extern float math_random_angle(void);
extern float ApproachValue(float *, float, float);
extern float vec_distance_xy(void *, void *);
extern float fast_vec_dist(void *, void *);
extern float FastAddRotations(float, float);
extern void *moby_get_hit(void *, int, int);
extern int PlayMobySound(int, int, void *);
extern void gfx_add_draw_callback_first(void *, void *);
extern void part_throw_front_sparks_pal(u8 *);
extern void beam_draw_wavy_to_target_pal(u8 *);
extern int math_random_int_below(int);
extern s32 g_hovering_object_count __attribute__((sda));
extern void gfx_add_draw_callback_first(void *, void *);
extern u8 g_moby_nibble_table[];
extern int g_current_map_index __attribute__((sda));
extern int PlayMobySound(int, int, void *);

/* Steps the actor by its kind byte (+0x20). Kind 0 releases it (func_0029F338) when the table byte
   of its owner (D_0019B2E8, indexed by the byte at +0xB0 and D_001A79F0) has bit 7 set; otherwise
   it takes twice the size at +0x24 of its type record, sets or clears bit 15 of its flags at +0x34
   by func_002A77E0(2), starts state 1 and draws the block's two phases (+4 and +0x14) with
   func_002A7940. Kind 1 keeps its slot record (the index at +0x18 of the block) alive, eases the
   block's float at +0xC to 0 or 1 by whether func_00282E80 puts the actor farther than 64.0 from
   D_L02_001BA500, registers func_PAL_L02_004176A8 while it is nonzero, and when the entity found by
   func_002A9640 (a record whose halfword at +0xAA is 0x9C8) is within 5.0 starts state 2 and gives
   the slot up. Kind 2 only runs the common tail, which steps the two phases (func_00283B98), puts
   0.5 * sin(phase) + the base at +8 into the actor's float at +0x18 and runs the counter at +0x10
   down by 1/15, wrapping it into [-1, 1]. The first slot lookup is a separate block-local pointer
   from the one in the state-2 arm (retail keeps them in different registers). */
void beam_emitter_update_pal(Moby *moby) {
    MaktarBeamEmitterVars *vars = moby->pvars;
    u8 *contact;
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
        vars->unk_08 = moby->position[2];
        vars->unk_04 = math_random_angle();
        vars->unk_14 = math_random_angle();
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
            ApproachValue(&vars->unk_0C, 0.0f, 0.020000001f);
        else
            ApproachValue(&vars->unk_0C, 1.0f, 0.020000001f);
        if (vars->unk_0C != 0.0f)
            gfx_add_draw_callback_first((void *)beam_draw_wavy_to_target_pal, moby);
        contact = moby_get_hit(moby, 0x10000, 0);
        if (contact != 0) {
            target = *(u8 **)(contact + 0x20);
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
    vars->unk_04 = FastAddRotations(vars->unk_04, 0.06981318f);
    vars->unk_14 = FastAddRotations(vars->unk_14, -0.12566373f);
    moby->position[2] = FastSin(vars->unk_04) * 0.5f + vars->unk_08;
    value = vars->unk_10 + -0.080000006f;
    vars->unk_10 = value;
    if (value > 1.0f)
        vars->unk_10 = value - 1.0f;
    else if (value < -1.0f)
        vars->unk_10 = value + 1.0f;
}

