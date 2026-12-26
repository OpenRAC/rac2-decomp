#include "common.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "globals/bolt_collection_checkpoint.h"
#include "structs/music.h"

/* Only the fields copied into the saved state are described here. */
typedef struct {
    char pad[0x38];
    int a, b;
} ObjectDF3F8;
extern unsigned char g_checkpoint_state_buffer_a[], g_checkpoint_state_buffer_b[];
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_moby_group_flags[], g_moby_nibble_table[];
extern BoltCollectionCheckpoint g_bolt_collection_checkpoint;
extern struct { char pad[0x64]; int word; unsigned char bytes[3]; } g_sound_state;
extern MusicStreamState g_music_state;
extern int g_map_mode;
extern unsigned char g_fog_color MACRO_ADDR, g_fog_color_green MACRO_ADDR, g_fog_color_blue MACRO_ADDR;
extern float g_checkpoint_float_a MACRO_ADDR, g_checkpoint_float_b MACRO_ADDR, g_checkpoint_float_c MACRO_ADDR, g_checkpoint_float_d MACRO_ADDR;

/* Takes a snapshot of the map progress, two positions and several game values so they can be restored later. */
void level_capture_checkpoint_state(void *vec_a, void *vec_b) {
    unsigned char *dst;
    unsigned char *src;
    int i;
    int level;
    int offset;
    if (g_hero.vehicle_mode == 4)
        return;
    mem_copy_aligned(g_checkpoint_state_buffer_a, g_checkpoint_state_buffer_b, 0x404);
    level = g_current_map_index;
    offset = level * 16 - 2;
    dst = g_checkpoint_state_buffer_a + 0x404;
    src = g_checkpoint_state_buffer_b + 0x404;
    for (i = 0; i < 0x7FF; i++, src++) {
        unsigned int value = *src;
        if ((unsigned char)value &&
            ((unsigned char)value == 1 ||
             (g_moby_group_flags[(unsigned char)value + offset] & 0x80))) {
            unsigned char *p;
            *(unsigned char *)(i + (unsigned int)dst) = value;

            if (i & 1) {
                p = g_moby_nibble_table + ((i >> 1) + level * 1024);
                if (((*p >> 4) & 7) != 7)
                    *p += 16;
            } else {
                p = g_moby_nibble_table + ((i >> 1) + level * 1024);
                if ((*p & 7) != 7)
                    *p += 1;
            }
        }
    }
    g_bolt_collection_checkpoint.active = 1;
    qcopy_nc(g_bolt_collection_checkpoint.unk_010, vec_a);
    qcopy_nc(g_bolt_collection_checkpoint.unk_020, vec_b);
    {
        ObjectDF3F8 *obj = g_hero.moby;
        g_bolt_collection_checkpoint.obj_a = obj->a;
        g_bolt_collection_checkpoint.obj_b = obj->b;
        g_bolt_collection_checkpoint.mode = g_hero.vehicle_mode;
        g_bolt_collection_checkpoint.object = obj;
        g_bolt_collection_checkpoint.count = g_hero.condition_anim;
        g_bolt_collection_checkpoint.unk_038 = g_sound_state.word;
        g_bolt_collection_checkpoint.unk_03C[0] = g_sound_state.bytes[0];
        g_bolt_collection_checkpoint.unk_03C[1] = g_sound_state.bytes[1];
        g_bolt_collection_checkpoint.unk_03C[2] = g_sound_state.bytes[2];
        g_bolt_collection_checkpoint.other_count = g_music_state.primary.track;
        g_bolt_collection_checkpoint.other_word = g_map_mode;
        g_bolt_collection_checkpoint.unk_03C[3] = g_fog_color;
        g_bolt_collection_checkpoint.unk_03C[4] = g_fog_color_green;
        g_bolt_collection_checkpoint.unk_03C[5] = g_fog_color_blue;
        g_bolt_collection_checkpoint.values[0] = g_checkpoint_float_a;
        g_bolt_collection_checkpoint.values[1] = g_checkpoint_float_b;
        g_bolt_collection_checkpoint.values[2] = g_checkpoint_float_c;
        g_bolt_collection_checkpoint.values[3] = g_checkpoint_float_d;
    }
}
