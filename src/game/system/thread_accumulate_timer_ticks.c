#include "ps2_hw.h"
#include "common.h"
#include "include_asm.h"

/* Both accumulator words live in small data, so this file is built with -G8.
   They differ from program to program, so they carry no level. */
extern int g_timer_sample_count __attribute__((sda));
extern float g_timer_sample_sum __attribute__((sda));

/* Counts one tick and folds the hardware timer, converted from unsigned, into
   the small-data float accumulator. */
void thread_accumulate_timer_ticks(void)
{
    unsigned int ticks = T0_COUNT;

    g_timer_sample_count = g_timer_sample_count + 1;
    g_timer_sample_sum = g_timer_sample_sum + (float)ticks;
}

typedef struct Node Node;

struct Node {
    unsigned char pad0[0x20];
    signed char flag20;
    unsigned char pad21[7];
    Node *next;
    unsigned char pad2c[8];
    unsigned short flags;
    unsigned char pad36[0x2E];
    void (*vfunc)(Node *);
};

extern Node *func_002A08A0(void);
extern void func_002A05A8(Node *);
extern void func_002A0F48(Node *);
extern Node *g_visible_moby_list_head __attribute__((sda));

/* Builds the visible object list (its head kept in small data), then for each
   live object: advances its animation unless flag 0x40 is set, calls its update
   hook (call_hook, as RAC1's update_visible_resident_objects does) and refreshes
   its bounds unless flag 4 is set. */
/* Updates every visible object once per frame. */
void moby_update_visible_objects(void)
{
    Node *node;

    g_visible_moby_list_head = func_002A08A0();
    node = g_visible_moby_list_head;
    for (; node != 0; node = node->next) {
        if (node->flag20 >= 0) {
            if ((node->flags & 0x40) == 0)
                func_002A05A8(node);
            call_hook(node->vfunc, node);
            if ((node->flags & 4) == 0)
                func_002A0F48(node);
        }
    }
}
