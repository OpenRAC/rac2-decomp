#include "names.h"
#include "moby_classes.h"
extern unsigned short *g_chickenbot_l02_group_lists[];
extern char *g_chickenbot_l02_moby_base __attribute__((sda));

/* Goes through every object in this one's group and alerts each Megacorp Chickenbot. */
void chickenbot_alert_group(char *self)
{
    if (*(unsigned char *)(self + 0x21) != 0xFF) {
        unsigned short *list = g_chickenbot_l02_group_lists[*(unsigned char *)(self + 0x21)];
        if (list != 0) {
            char *base = g_chickenbot_l02_moby_base;
            unsigned short *entry = list;
            int key;
            do {
                char *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if (object[0x20] >= 0 && *(short *)(object + 0xAA) == MOBY_CLASS_MEGACORP_CHICKENBOT)
                    *(short *)(*(char **)(object + 0x68) + 0x316) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_l04_alert_group_lists[];
extern char *g_moby_l04_alert_moby_base __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_l04_set_group_alert_flag(char *self)
{
    if (*(unsigned char *)(self + 0x21) != 0xFF) {
        unsigned short *list = g_moby_l04_alert_group_lists[*(unsigned char *)(self + 0x21)];
        if (list != 0) {
            char *base = g_moby_l04_alert_moby_base;
            unsigned short *entry = list;
            int key;
            do {
                char *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if (object[0x20] >= 0 && *(short *)(object + 0xAA) == 0x8BA /* moby class 2234 */)
                    *(short *)(*(char **)(object + 0x68) + 0x2A6) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_l17_alert_group_lists[];
extern char *g_moby_l17_alert_moby_base __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_l17_set_group_alert_flag(char *self)
{
    if (*(unsigned char *)(self + 0x21) != 0xFF) {
        unsigned short *list = g_moby_l17_alert_group_lists[*(unsigned char *)(self + 0x21)];
        if (list != 0) {
            char *base = g_moby_l17_alert_moby_base;
            unsigned short *entry = list;
            int key;
            do {
                char *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if (object[0x20] >= 0 && *(short *)(object + 0xAA) == 0xB88 /* moby class 2952 */)
                    *(short *)(*(char **)(object + 0x68) + 0x406) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

extern unsigned short *g_moby_l26_alert_group_lists[];
extern char *g_moby_l26_alert_moby_base __attribute__((sda));

/* Goes through every object in this one's group and sets the alert flag on each object of one particular kind. */
void moby_l26_set_group_alert_flag(char *self)
{
    if (*(unsigned char *)(self + 0x21) != 0xFF) {
        unsigned short *list = g_moby_l26_alert_group_lists[*(unsigned char *)(self + 0x21)];
        if (list != 0) {
            char *base = g_moby_l26_alert_moby_base;
            unsigned short *entry = list;
            int key;
            do {
                char *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if (object[0x20] >= 0 && *(short *)(object + 0xAA) == 0xC8E /* moby class 3214 */)
                    *(short *)(*(char **)(object + 0x68) + 0x226) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}
