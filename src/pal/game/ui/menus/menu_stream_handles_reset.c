#include "common.h"
#include "game/audio.h"
#include "game/gameplay.h"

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


/* controls_help_pictures_update_pal, the PAL copy of controls_help_pictures_update: the same C, where the g_language % 5 index
   becomes g_menu_selection_input_state, the value PAL's controls_help_page_update_pal stores through the table g_ui_value_table.
   The stream block g_copy_setup_data seen as its two tables of five {start, length} reads. */
typedef struct { int start, length; } StreamRead;
typedef struct {
    char pad0[0x36C];
    int offset;
    char pad370[0xDD0 - 0x370];
    StreamRead first[5];
    StreamRead second[5];
} StreamReads;
extern short g_sequence_active_flag;
extern int g_menu_selection_input_state;
extern StreamReads g_copy_setup_data;

int controls_help_pictures_update_pal(Handles *object)
{
    switch (object->state) {
    case 0:
        if (object->first != 0) {
            if (g_sequence_active_flag != 0)
                break;
            {
                StreamReads *reads = &g_copy_setup_data;
                int offset = reads->offset;

                if (load_start_disc_read(object->first,
                                  reads->first[g_menu_selection_input_state].start + offset,
                                  reads->first[g_menu_selection_input_state].length) != 0)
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
                StreamReads *reads = &g_copy_setup_data;
                int offset = reads->offset;

                if (load_start_disc_read(object->second,
                                  reads->second[g_menu_selection_input_state].start + offset,
                                  reads->second[g_menu_selection_input_state].length) != 0)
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
