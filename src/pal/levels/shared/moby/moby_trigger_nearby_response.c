#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern u8 *build_resident_visibility_list(void);
extern u8 *g_moby_l00_list_head __attribute__((sda));
extern u8 g_level_update_enable_flags[] __attribute__((sda));
extern unsigned char g_hero_override_flag __attribute__((sda));
typedef struct Kind {
    unsigned char pad00[0x46];
    short type;
} Kind;
typedef struct Node {
    unsigned char pad00[0x20];
    unsigned char mode;
    unsigned char pad21[3];
    Kind *kind;
    struct Node *next;
} Node;
extern int moby_is_ammo(char *object);
extern int pickup_check_stock_increase(char *value);

/* Walk the level's node list from g_moby_l00_list_head: each node's own measure is
 * compared with the limit (2.7, or 10.0 when g_hero_override_flag is set); a node of kind
 * 0x13 is then handed to pickup_start_fly_to_target, any other node to its own handler. A mode
 * of 0xFE or 0xFD, or a null next pointer, ends the walk. */
void moby_trigger_nearby_response_pal(char *object)
{
    Node *node;
    float limit;
    float step;
    float value;
    int mode;
    int result;
    Kind *kind;

    limit = 2.7f;
    if (g_hero_override_flag != 0)
        limit = 10.0f;
    node = (Node *)g_moby_l00_list_head;
    if (node == 0)
        return;
    step = DEG(1);
    while (1) {
        mode = node->mode;
        if (mode == 0xFE)
            return;
        if (mode == 0xFD)
            return;
        if (node != 0 && (kind = node->kind) != 0 && kind->type == 0x13) {
            value = fast_vec_dist((char *)node + 0x10, object + 0x10);
            if (value < limit) {
                value = math_random_float_range(-30.0f, 30.0f);
                result = pickup_start_fly_to_target((char *)node, (int)g_hero.moby, value * step, 0.0f);
            } else {
                node = node->next;
                goto next;
            }
        } else {
            if (moby_is_ammo((char *)node) == 0) {
                node = node->next;
                goto next;
            }
            value = fast_vec_dist((char *)node + 0x10, object + 0x10);
            if (value < limit) {
                result = pickup_check_stock_increase((char *)node);
            } else {
                node = node->next;
                goto next;
            }
        }
        if (result != 0)
            return;
        node = node->next;
next:
        /* The walk's end test: the goto above reaches it with the next pointer
         * already loaded, which is the shape retail's code has. */
        if (node == 0)
            return;
    }
}
