#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/ref_l000032e4f000.h"

/* The threshold lives in small data, so this file is built with -G8. It differs
   from program to program, so it carries no level. */
extern float g_distortion_ring_draw_limit __attribute__((sda));
extern void gfx_draw_distortion_ring(char *);

/* Runs the shared update, then advances the object's sub-record while its
   stored float is still below the small-data threshold. */
void ring_update_if_below_threshold(Moby *a0)
{
    float value;

    gfx_append_vu1_preset_c();
    value = *(float *)(a0->pvars + 0x24);
    if (value < g_distortion_ring_draw_limit)
        gfx_draw_distortion_ring(a0);
}

extern int g_game_time;
extern char *g_moby_list_head;
extern float g_pickup_notify_radius __attribute__((sda));
extern int pickup_start_fly_if_idle(void *, void *);

extern RefL000032e4f000 ref_L00_0032E4F0_00;
extern float g_cam_zoom_scale __attribute__((sda));
extern int g_cam_zoom_effect_source __attribute__((sda));
extern int g_cam_zoom_effect_target __attribute__((sda));
extern float g_cam_zoom_effect_distance;

/* Scales the resident zoom value by the argument's size, keeps it in the
   camera block and hands the block to the shared update. */
void cam_set_zoom_effect(float size)
{
    RefL000032e4f000 *block = &ref_L00_0032E4F0_00;
    float zoom = size * (g_cam_zoom_scale * 1024.0f);

    g_cam_zoom_effect_target = g_cam_zoom_effect_source;
    block->unk_228 = 255.0f;
    block->field_22_c = 100.0f;
    block->field_21_c = zoom;
    g_cam_zoom_effect_distance = size;
    block->unk_218 = 0;
    block->unk_230 = 0xFF;
    block->unk_234 = 0xFF;
    block->unk_238 = 0xFF;
    UpdateViewContext();
}

/* Looks through the live objects and reacts to each one of a certain kind that is close to this object. */
void moby_notify_nearby_of_kind(Moby *object)
{
    Moby *cursor;
    if (g_game_time & 1) {
        cursor = g_moby_list_head;
        while (cursor) {
            int kind = cursor->state;
            if (kind == 0xfe) return;
            if (kind == 0xfd) return;
            if (cursor && cursor->pclass &&
                *(short *)(*(char **)((char *)cursor + 0x24) + 0x46) == 0x13) {
                if (fast_vec_dist(cursor->position, object->position) < g_pickup_notify_radius)
                    pickup_start_fly_if_idle(cursor, object);
            }
            cursor = cursor->next;
        }
    }
}
