#include "common.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "structs/disc_table.h"

typedef unsigned int undefined4;
extern undefined4 release_menu_stream_buffer(undefined4);
typedef struct {
    char reserved[0x44];
    int state;
    unsigned int first, second;
    int index, pending;
} Handles;

/* Resets the object stream handles and selection to -1 and starts a stream step. */
int menu_picture_leave_pal(Handles *object) {
    object->first = release_menu_stream_buffer(object->first);
    object->second = release_menu_stream_buffer(object->second);
    object->index = -1;
    object->pending = -1;
    object->state = -1;
    snd_pump_music_and_disc_read(1);
    return 0;
}

extern short g_sequence_active_flag;
extern int g_menu_selection_input_state;
extern DiscTable g_disc_table;

int controls_help_pictures_update_pal(Handles *object)
{
    switch (object->state) {
    case 0:
        if (object->first != 0) {
            if (g_sequence_active_flag != 0)
                break;
            {
                DiscTable *reads = &g_disc_table;
                int offset = reads->menu_base;

                if (load_start_disc_read(object->first,
                                  reads->menu_pictures_1[g_menu_selection_input_state].sector + offset,
                                  reads->menu_pictures_1[g_menu_selection_input_state].size) != 0)
                    object->state++;
                else
                    object->state = -1;
            }
        }
        break;
    case 1:
        if (g_sequence_active_flag != 0)
            break;
        object->state = 2;
        break;
    case 2:
        if (object->second != 0) {
            if (g_sequence_active_flag != 0)
                break;
            {
                DiscTable *reads = &g_disc_table;
                int offset = reads->menu_base;

                if (load_start_disc_read(object->second,
                                  reads->menu_pictures_2[g_menu_selection_input_state].sector + offset,
                                  reads->menu_pictures_2[g_menu_selection_input_state].size) != 0)
                    object->state++;
                else
                    object->state = -1;
            }
        }
        break;
    case 3:
        if (g_sequence_active_flag != 0)
            break;
        object->state = 4;
        break;
    }
    return 0;
}
