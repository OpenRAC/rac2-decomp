#include "include_asm.h"

#include "common.h"
#include "pvars/endako_object_group.h"
#include "structs/moby.h"

extern s32 g_object_group_count[] __attribute__((sda));
extern u8 *g_moby_record_base[] __attribute__((sda));
extern u16 *g_entity_id_lists[];
extern void DeleteMoby(void *);
extern float FastNormalizeAngle(float);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern s32 FastTweenColor(s32, s32, float);

/* State 0 checks the group word of the state block (a group that is out of range, empty or -1
   removes the object); otherwise it sets the step to -3 degrees, turns the +8 word from degrees
   to radians, gives every entity of the group the flag 0x10 and a fresh state block (colour
   words 0x80A0A0A0 and 0x80000000, the angle func_00283C28 wraps from 30 degrees times its
   first word) and moves on to state 1. State 1 advances each entity's angle by the step and
   tints the entity with the two colours blended by the sine of that angle. Both walks keep the
   second `p != 0` guard before the `p[-1]` read. Retail's step is 0xBD567752: the literal
   0.05235988f encodes one ulp less, and the stores of the fresh state block and of the entity's
   flags go in the order below, which is the order retail has them in. */
/* Fades a group of objects between two colours in a pulsing wave (PAL). */
void object_group_pulse_colors_pal(Moby *moby)
{
    EndakoObjectGroupVars *state = moby->pvars;
    u16 *cursor;
    Moby *member;
    u8 *member_vars;

    switch (moby->state) {
    case 0:
        if ((*(s32 *)((u8 *)state + 0x0)) >= g_object_group_count[0] || g_entity_id_lists[(*(s32 *)((u8 *)state + 0x0))] == 0 || (*(s32 *)((u8 *)state + 0x0)) == -1) {
            DeleteMoby(moby);
        } else {
            state->phase_speed = -0.062831864f;
            state->phase_step = state->phase_step * 0.017453294f;
            moby->update_dist = 0xFF;
            for (cursor = g_entity_id_lists[(*(s32 *)((u8 *)state + 0x0))];
                 ((*(s32 *)((u8 *)state + 0x0)) & 0xFF) != 0xFF && (*(s32 *)((u8 *)state + 0x0)) <= g_object_group_count[0] && cursor != 0 &&
                 ((cursor != 0 && (s16)cursor[-1] >= 0) || cursor == g_entity_id_lists[(*(s32 *)((u8 *)state + 0x0))]);
                 cursor++) {
                member = g_moby_record_base[0] + ((*cursor & 0x7FFF) << 8);
                if (member == 0)
                    break;
                member->flags |= MOBY_GLOWS;
                member_vars = member->pvars;
                *(s32 *)(member_vars + 4) = 0x80A0A0A0;
                *(s32 *)(member_vars + 8) = 0x80000000;
                *(f32 *)(member_vars + 0xC) = FastNormalizeAngle((f32)(*(s32 *)member_vars * 30) * 0.017453294f);
                member->draw_dist = 0x1FF;
                member->update_dist = 0xFF;
            }
            moby->state = 1;
        }
        break;
    case 1:
        for (cursor = g_entity_id_lists[(*(s32 *)((u8 *)state + 0x0))];
             ((*(s32 *)((u8 *)state + 0x0)) & 0xFF) != 0xFF && (*(s32 *)((u8 *)state + 0x0)) <= g_object_group_count[0] && cursor != 0 &&
             ((cursor != 0 && (s16)cursor[-1] >= 0) || cursor == g_entity_id_lists[(*(s32 *)((u8 *)state + 0x0))]);
             cursor++) {
            member = g_moby_record_base[0] + ((*cursor & 0x7FFF) << 8);
            if (member == 0)
                break;
            member_vars = member->pvars;
            *(f32 *)(member_vars + 0xC) = FastAddRotations(*(f32 *)(member_vars + 0xC), state->phase_speed);
            member->glow_color =
                FastTweenColor(*(s32 *)(member_vars + 4), *(s32 *)(member_vars + 8),
                              FastSin(*(f32 *)(member_vars + 0xC)) * 0.5f + 0.5f);
        }
        break;
    }
}

