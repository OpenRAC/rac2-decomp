#include "common.h"
#include "structs/hero.h"
#include "game/ui.h"
#include "game/animation.h"
typedef struct { u8 pad[0x10]; u8 count; } AnimObjectAtPart;
typedef struct { u8 pad[0x48]; AnimObjectAtPart *items[1]; } Tab;
typedef struct {
    u8 pad0[0x24];
    Tab *tab;
    u8 pad1[0x40 - 0x28];
    u8 b40, b41, b42, b43;
    int w44;
    u8 pad2[0x58 - 0x48];
    int w58;
    int w5C;
} ObjectView;
extern char g_hero_current_anim_buffer[];

/* Starts the object's animation at the given sequence and frame, ending one frame later or at the last frame. */
void anim_start_object_at_frame(int seq, int frame)
{
    ObjectView *obj = g_hero.moby;
    int lastFrame;
    obj->b41 = frame + 1;
    obj->b40 = frame;
    lastFrame = obj->tab->items[seq]->count - 1;
    if (lastFrame < obj->b41)
        obj->b41 = lastFrame;
    obj->w44 = 0;
    obj->b42 = seq;
    obj->b43 = seq;
    update_moby_animation_state(obj);
    obj->w58 = anim_copy_entry_data(obj, obj->b42, obj->b40, g_hero_current_anim_buffer);
    obj->w5C = anim_copy_entry_data(obj, obj->b43, obj->b41, g_hero_current_anim_buffer + 0x600);
}
