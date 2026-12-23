#include "include_asm.h"
#include "names.h"

extern int g_oozla_intro_stage __attribute__((sda));

extern int g_oozla_intro_timer __attribute__((sda));

extern unsigned char g_level_l01_byte_flag;

extern int g_flying_path_mode;

extern void func_3558E0(int, int, int);

extern void func_31BEC0(int, int);

/* Fires the Oozla intro once the level's mode and counter allow it. */

extern int g_level_group_index;

extern void *tv_screen_find_nearest(float, float, float);

extern void matrix_mul_vec3(void *, void *, void *);

extern void FastVecScale(void *, void *, float);

extern void FastVecAdd(void *, void *, void *);

extern char g_ship_trail_mesh[];

extern int g_ship_trail_constants __attribute__((sda));

typedef struct {
    char pad0[0x30];
    int mode;
    int count;
    char pad1[0x18];
    int mesh;
    char pad2[0x138];
    int *entries[4];
} State;

extern State g_ship_trail_state;

/* Builds the ship's four trail slices for the level's current colour. */
void ship_build_trail_slices(void)
{
    int entry_index;
    void *moby;
    float scale;
    char *point;
    char *local_point;
    int i;

    if (g_level_group_index != 1)
        return;

    entry_index = -1;
    moby = tv_screen_find_nearest(0.0f, 0.0f, 0.0f);
    if (g_ship_trail_state.mode == 3)
        entry_index = 1;
    if (entry_index != -1 && moby != 0) {
        if (g_ship_trail_state.entries[entry_index] != 0) {
            char *position = moby + 0x10;
            char *matrix = moby + 0xC0;
            g_ship_trail_state.mesh = (int)g_ship_trail_mesh;
            point = (char *)g_ship_trail_mesh + 0x20;
            local_point = (char *)&g_ship_trail_constants;
            i = 3;
            scale = *(float *)(moby + 0x2C) / *(float *)(*(int *)(moby + 0x24) + 0x24);
            for (; i >= 0; i--) {
                matrix_mul_vec3(point, local_point, matrix);
                FastVecScale(point, point, scale);
                FastVecAdd(point, point, position);
                point += 0x10;
                local_point += 0x10;
            }
            *(int *)(g_ship_trail_state.mesh + 0x68) = g_ship_trail_state.entries[entry_index];
        }
    }
    if (g_ship_trail_state.count >= 0x5D7)
        g_ship_trail_state.mesh = 0;
}
