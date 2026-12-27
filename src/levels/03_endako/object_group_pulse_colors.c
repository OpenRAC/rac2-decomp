#include "common.h"
#include "units.h"
#include "pvars/endako_object_group.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/pulse_member.h"
#include "game/moby.h"
#include "game/math.h"

/* The group count and the entity table's base, read as bare symbols (an `sda` array of unknown
   size keeps the `lui`/`lw` pair here, and the assembler turns the count's load into a $gp
   access when it lands in a branch delay slot), and the table of id lists: halfwords whose low
   15 bits index the 256-byte records, the last one with its sign bit set. */
extern s32 g_moby_group_count_l03[] __attribute__((sda));
extern Moby *g_moby_pool_start_l03[] __attribute__((sda));
extern u16 *g_moby_group_lists_l03[];


/* State 0 checks the group word of the state block (a group that is out of range, empty or -1
   removes the object); otherwise it sets the step to -3 degrees, turns the +8 word from degrees
   to radians, gives every entity of the group the flag 0x10 and a fresh state block (colour
   words 0x80A0A0A0 and 0x80000000, the angle FastNormalizeAngle wraps from 30 degrees times its
   first word) and moves on to state 1. State 1 advances each entity's angle by the step and
   tints the entity with the two colours blended by the sine of that angle. Both walks keep the
   second `p != 0` guard before the `p[-1]` read. Retail's step is 0xBD567752: the literal
   0.05235988f encodes one ulp less, and the stores of the fresh state block and of the entity's
   flags go in the order below, which is the order retail has them in. */
/* Fades a group of objects between two colours in a pulsing wave. */
void object_group_pulse_colors(Moby *moby)
{
    EndakoObjectGroupVars *state = moby->pvars;
    u16 *p;
    Moby *member;
    PulseMemberVars *member_vars;

    switch (moby->state) {
    case 0:
        if ((*(s32 *)((u8 *)state + 0x0)) >= g_moby_group_count_l03[0] || g_moby_group_lists_l03[(*(s32 *)((u8 *)state + 0x0))] == 0 || (*(s32 *)((u8 *)state + 0x0)) == -1) {
            DeleteMoby(moby);
        } else {
            state->phase_speed = -PER_SEC(DEG(180));
            state->phase_step = state->phase_step * DEG(1);
            moby->update_dist = 0xFF;
            for (p = g_moby_group_lists_l03[(*(s32 *)((u8 *)state + 0x0))];
                 ((*(s32 *)((u8 *)state + 0x0)) & 0xFF) != 0xFF && (*(s32 *)((u8 *)state + 0x0)) <= g_moby_group_count_l03[0] && p != 0 &&
                 ((p != 0 && (s16)p[-1] >= 0) || p == g_moby_group_lists_l03[(*(s32 *)((u8 *)state + 0x0))]);
                 p++) {
                member = &g_moby_pool_start_l03[0][*p & 0x7FFF];
                if (member == 0)
                    break;
                member->flags |= MOBY_GLOWS;
                member_vars = member->pvars;
                member_vars->color = 0x80A0A0A0;
                member_vars->dark_color = 0x80000000;
                member_vars->angle = FastNormalizeAngle((f32)(member_vars->number * 30) * 0.017453294f);
                member->draw_dist = 0x1FF;
                member->update_dist = 0xFF;
            }
            moby->state = 1;
        }
        break;
    case 1:
        for (p = g_moby_group_lists_l03[(*(s32 *)((u8 *)state + 0x0))];
             ((*(s32 *)((u8 *)state + 0x0)) & 0xFF) != 0xFF && (*(s32 *)((u8 *)state + 0x0)) <= g_moby_group_count_l03[0] && p != 0 &&
             ((p != 0 && (s16)p[-1] >= 0) || p == g_moby_group_lists_l03[(*(s32 *)((u8 *)state + 0x0))]);
             p++) {
            member = &g_moby_pool_start_l03[0][*p & 0x7FFF];
            if (member == 0)
                break;
            member_vars = member->pvars;
            member_vars->angle = FastAddRotations(member_vars->angle, state->phase_speed);
            member->glow_color =
                FastTweenColor(member_vars->color, member_vars->dark_color,
                              FastSin(member_vars->angle) * 0.5f + 0.5f);
        }
        break;
    }
}

/* Return the constant signed integer one. */
/* Returns the constant integer 1. Matches FUN_0012F940 disassembly and decompilation. */
int return_one(void) {
    return 1;
}
