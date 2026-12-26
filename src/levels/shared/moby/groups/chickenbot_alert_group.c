#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"

extern unsigned short *g_chickenbot_l02_group_lists[];
extern char *g_chickenbot_l02_moby_base __attribute__((sda));

/* Goes through every object in this one's group and alerts each Megacorp Chickenbot. */
void chickenbot_alert_group(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_chickenbot_l02_group_lists[self->group];
        if (list != 0) {
            char *base = g_chickenbot_l02_moby_base;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == MOBY_CLASS_MEGACORP_CHICKENBOT)
                    *(short *)(object->pvars + 0x316) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_l04_alert_group_lists[];
extern char *g_moby_l04_alert_moby_base __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_l04_set_group_alert_flag(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_l04_alert_group_lists[self->group];
        if (list != 0) {
            char *base = g_moby_l04_alert_moby_base;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == 0x8BA /* moby class 2234 */)
                    *(short *)(object->pvars + 0x2A6) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_l17_alert_group_lists[];
extern char *g_moby_l17_alert_moby_base __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_l17_set_group_alert_flag(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_l17_alert_group_lists[self->group];
        if (list != 0) {
            char *base = g_moby_l17_alert_moby_base;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == MOBY_CLASS_GRULCH)
                    *(short *)(object->pvars + 0x406) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_l26_alert_group_lists[];
extern char *g_moby_l26_alert_moby_base __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_l26_set_group_alert_flag(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_l26_alert_group_lists[self->group];
        if (list != 0) {
            char *base = g_moby_l26_alert_moby_base;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == 0xC8E /* moby class 3214 */)
                    *(short *)(object->pvars + 0x226) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}
