#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AdvanceAlongPathVars {
    /* 0x00 */ u8 pad_00[0x158];
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ u8 pad_15C[0xC];
    /* 0x168 */ s32 point_index;
} AdvanceAlongPathVars;

typedef int qword __attribute__((mode(TI)));
extern float g_enemy_path_speed __attribute__((sda));
extern u8 g_path_zone_table[];
extern void FastVecSub(float *, const float *, const float *);
extern float FastVecLength(float *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float fast_vec_dist(void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);

/* Moves the enemy along a path toward the next point and says when it has reached the end (PAL: 50 Hz step). */
int AdvanceAlongPath_pal(Moby *moby, u8 *path) {
    AdvanceAlongPathVars *vars = moby->pvars;
    u8 *zone = *(u8 **)(g_path_zone_table + (vars->unk_158 << 2));
    float entry[4];
    float dir[4];
    float rot[4];
    float len;
    u8 *src;

    if (vars->point_index > 0) {
        src = (u8 *)(vars->point_index << 4);
        src += (s32)path;
        src += 0x10;
    }
    else
        src = zone + 0x10;
    qcopy(entry, src);
    if (vars->point_index > 0) {
        FastVecSub(rot, path + ((vars->point_index << 4) + 0x10),
                      path + (vars->point_index << 4));
        *(qword *)dir = *(qword *)rot;
        len = FastVecLength(dir);
        if (g_enemy_path_speed * 0.020000001f < len)
            vec_scale_to_length(dir, dir, g_enemy_path_speed * 0.020000001f);
        FastVecAdd(moby->position, moby->position, dir);
    } else {
        FastVecSub(rot, zone + 0x10, path + (*(s32 *)path << 4));
        *(qword *)dir = *(qword *)rot;
        len = FastVecLength(dir);
        if (g_enemy_path_speed * 0.020000001f < len)
            vec_scale_to_length(dir, dir, g_enemy_path_speed * 0.020000001f);
        FastVecAdd(moby->position, moby->position, dir);
    }
    if (fast_vec_dist(moby->position, entry) <= 0.5f) {
        s32 index = vars->point_index;

        if (index == -1)
            return 1;
        if (*(s32 *)path - 1 == index) {
            float ground;

            vars->point_index = -1;
            ground = coll_probe_ground_height_below(zone + 0x10, 0, 0.5f);
            if (*(float *)(zone + 0x18) - ground < 10.0f)
                *(float *)(zone + 0x18) = ground + 0.5f;
        } else {
            vars->point_index = index + 1;
        }
    }
    return 0;
}
