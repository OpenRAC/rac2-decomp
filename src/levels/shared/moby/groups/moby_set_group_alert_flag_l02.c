#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/chickenbot.h"
#include "pvars/barlow_creature.h"
#include "pvars/grulch.h"
#include "pvars/flying_creature.h"

extern unsigned short *g_chickenbot_group_lists_l02[];
extern char *g_chickenbot_moby_base_l02 __attribute__((sda));

/* Goes through every object in this one's group and alerts each Megacorp Chickenbot. */
void moby_set_group_alert_flag_l02(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_chickenbot_group_lists_l02[self->group];
        if (list != 0) {
            char *base = g_chickenbot_moby_base_l02;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == MOBY_CLASS_MEGACORP_CHICKENBOT)
                    ((ChickenbotVars *)object->pvars)->is_alerted = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_alert_group_lists_l04[];
extern char *g_moby_alert_moby_base_l04 __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_set_group_alert_flag_l04(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_alert_group_lists_l04[self->group];
        if (list != 0) {
            char *base = g_moby_alert_moby_base_l04;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == MOBY_CLASS_BARLOW_CREATURE)
                    ((BarlowCreatureVars *)object->pvars)->was_hit = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_alert_group_lists_l17[];
extern char *g_moby_alert_moby_base_l17 __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_set_group_alert_flag_l17(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_alert_group_lists_l17[self->group];
        if (list != 0) {
            char *base = g_moby_alert_moby_base_l17;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == MOBY_CLASS_GRULCH)
                    ((GrulchVars *)object->pvars)->was_hit = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_alert_group_lists_l26[];
extern char *g_moby_alert_moby_base_l26 __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_set_group_alert_flag_l26(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_alert_group_lists_l26[self->group];
        if (list != 0) {
            char *base = g_moby_alert_moby_base_l26;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == MOBY_CLASS_CREATURE)
                    ((FlyingCreatureVars *)object->pvars)->was_hit = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}
