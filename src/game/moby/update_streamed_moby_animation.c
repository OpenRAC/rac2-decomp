#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"

typedef struct {
    u8 pad0[0x34];
    int state, reserved;
    u8 *buffer;
    int offset;
    Moby *moby;
} AnimationStream;
typedef struct { u8 pad[0x48]; u8 *tables[4]; } AnimationClass;
extern short g_sequence_active_flag;
extern u8 g_map_selection_flag;
extern u8 g_streamed_anim_slot;
extern AnimationClass *g_class_cache_objects[];
extern u8 g_extras_unlocked_flag[] __attribute__((sda));
extern MusicStreamState g_music_state;
extern int fast_decompress(void *, void *);
extern void relocate_asset_entry_pointers(AnimationClass *, int);
extern int snd_resume_music_stream(void);
extern void anim_start_blended(Moby *, int, int, int);

/* Corresponds to RAC1 update_streamed_moby_animation. */
/* Updates the streamed animation of a talking character: waits for the animation data to load, then plays idle and talking animations in turn. */
int update_streamed_moby_animation(AnimationStream *stream)
{
    Moby *moby;
    u8 *header;
    AnimationClass **resource;
    int i, animation;
    u8 *table;
    MusicStreamState *dialogue;
    switch (stream->state) {
    case 0:
        if (g_sequence_active_flag != 0) break;
        stream->state = 3;
        break;
    case 1:
        if (g_sequence_active_flag != 0) break;
        g_map_selection_flag = 0;
        fast_decompress(stream->buffer + stream->offset, stream->buffer);
        resource = &g_class_cache_objects[g_streamed_anim_slot];
        header = stream->buffer;
        for (i = 0; i < 3; i++) {
            table = stream->buffer + *(int *)(header + (i << 3));
            (*resource)->tables[i + 1] = table;
            relocate_asset_entry_pointers(*resource, i + 1);
        }
        stream->state = 2;
        if (g_extras_unlocked_flag[0] == 0) stream->moby->state = 0;
        else stream->moby->state = 4;
        stream->moby->command = 0;
        break;
    case 2:
        moby = stream->moby;
        switch (moby->state) {
        case 0: case 2: case 4:
            animation = moby->state >> 1;
            moby->command++;
            if (moby->command > 120) moby->command = 120;
            if (moby->command < 120) return 0;
            dialogue = &g_music_state;
            if (dialogue->secondary.state != STREAM_READY) return 0;
            if (dialogue->secondary.track >= 6000) return 0;
            moby->command = 0;
            moby->state++;
            anim_start_blended(moby, animation + 1, 0, 24);
            break;
        case 1: case 3: case 5:
            if (moby->command == 0 && moby->seq == moby->next_seq) {
                snd_resume_music_stream();
                moby->command = 1;
            }
            if (moby->anim_flags & 2) {
                if (moby->state == 1) moby->state = moby->state + 1;
                else moby->state = 6;
                moby->command = 0;
                anim_start_blended(moby, 0, 0, 24);
            }
            break;
        case 6:
            moby->command++;
            if (moby->command > 240) moby->command = 240;
            if (moby->command < 240) return 0;
            if (g_extras_unlocked_flag[0] == 0) moby->state = 0;
            else moby->state = 4;
            moby->command = 0;
            break;
        }
        break;
    }
    return 0;
}
