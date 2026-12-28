#include "common.h"
#include "structs/music.h"
#include "game/gameplay.h"
#include "structs/disc_table.h"

typedef struct {
    char reserved[0x44];
    int state;
    unsigned int first, second;
    int index, pending;
} Handles;
extern int g_menu_selection_input_state;
extern DiscTable g_disc_table;

/* Starts the read of the first, then the second stream once the loader is idle: states 0 to 4, or -1 when a read is refused. */
int controls_help_pictures_update_kr(Handles *object)
{
    switch (object->state) {
    case 0:
        if (object->first != 0) {
            if (g_music_state.read_state != 0)
                break;
            {
                int offset = g_disc_table.menu_base;

                if (load_start_disc_read(object->first,
                                  g_disc_table.menu_pictures_1[g_menu_selection_input_state].sector + offset,
                                  g_disc_table.menu_pictures_1[g_menu_selection_input_state].size) != 0)
                    object->state++;
                else
                    object->state = -1;
            }
        }
        break;
    case 1:
        if (g_music_state.read_state != 0)
            break;
        object->state = 2;
        break;
    case 2:
        if (object->second != 0) {
            if (g_music_state.read_state != 0)
                break;
            {
                int offset = g_disc_table.menu_base;

                if (load_start_disc_read(object->second,
                                  g_disc_table.menu_pictures_2[g_menu_selection_input_state].sector + offset,
                                  g_disc_table.menu_pictures_2[g_menu_selection_input_state].size) != 0)
                    object->state++;
                else
                    object->state = -1;
            }
        }
        break;
    case 3:
        if (g_music_state.read_state != 0)
            break;
        object->state = 4;
        break;
    }
    return 0;
}
