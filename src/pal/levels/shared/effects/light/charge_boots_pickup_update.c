#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/item_id.h"
#include "pal_frames.h"
#include "pvars/charge_boots_pickup.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/ui.h"

/* glow_effect_init_vars_pal, the PAL copy of glow_effect_init_vars: four random floats, four fixed ones,
   then the fade table at +0x20 scaled to 50 Hz, which turns its loop into a count-up one. */
void glow_effect_init_vars_pal(Moby *self)
{
    ChargeBootsPickupVars *vars = self->pvars;
    float *writePtr = vars;
    int *timers;
    int i;
    int j;

    for (i = 3; i >= 0; i--)
    {
        *writePtr = (float)math_random_int_below(255);
        writePtr++;
    }

    vars->rate[0] = -1.0f;
    vars->rate[1] = -2.25f;
    vars->rate[2] = 1.25f;
    vars->rate[3] = 2.5f;

    timers = (int *)((float *)vars + 8);
    for (j = 0; j < 4; j++)
    {
        timers[j] = PAL_FRAMES(j * 64 + 63);
    }

    vars->size[0] = 2.5f;
    vars->size[1] = 3.0f;
    vars->size[3] = 2.5f;
    vars->size[2] = 3.0f;
}

extern void glow_effect_init_vars_pal(Moby *arg);
extern void glow_ring_effect_update_pal(char *arg);
extern void msg_box_show_short_text_id_pal(int arg, int value);
extern unsigned char g_has_charge_boots __attribute__((sda));

/* two-state update on a record: state 0 marks a byte with 255 and either runs a shared two-call teardown when a global latch byte is set and a sub-object field is non-zero, or plays a mode/value pair plus a call; state 1 runs a setup call and two float queries against a stored table and, when both are below 2.0, plays three fixed calls and either tears down or writes 120 into a sub-object field */
void charge_boots_pickup_update_pal(Moby *arg)
{
    ChargeBootsPickupVars *object = arg->pvars;
    unsigned char phase = arg->state;

    switch (phase) {
    case 0:
        arg->update_dist = 255;
        if (g_has_charge_boots != 0 && object->message != 0) {
            DeleteMoby((char *)object->message);
            DeleteMoby(arg);
            return;
        } else {
            moby_set_state(arg, CHARGE_BOOTS_WAITS, -1);
            glow_effect_init_vars_pal(arg);
        }
        break;
    case 1:
        glow_ring_effect_update_pal(arg);
        if (vec_distance_xy(arg->position, g_hero.motion.pos) < 2.0f) {
            if (math_fabs(arg->position[2] - g_hero.motion.pos[2]) < 2.0f) {
                msg_box_show_short_text_id_pal(TEXT_YOU_GOT_THE_CHARGE_BOOTS, -1);
                give_item(ITEM_CHARGE_BOOTS);
                hero_equip_item(ITEM_CHARGE_BOOTS);
                if (object->message != 0) {
                    DeleteMoby((char *)object->message);
                    DeleteMoby(arg);
                    return;
                }
                object->message_frames = 100;
            }
        }
        break;
    }
}
