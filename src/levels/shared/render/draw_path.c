#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "vector_math.h"


extern void STUB_printf(const char *, ...);
extern const char g_str_l06_debug_message[];
extern LevelPath *g_paths_l06[];
extern CameraSystem g_camera_l06;
extern unsigned char *effect_create_timed(void *, void *, int, int, float, unsigned char, short, unsigned char);

/* Walks along a stored path and puts a marker at each point, or the point number as digits. */
void DrawPath(void *data, int path, int owner, int flags, int stride, float scale)
{
    float previous[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float advance[4] __attribute__((aligned(16)));
    LevelPath *polygon;
    int timer;
    int index;
    int one;

    if (path == -1) {
        STUB_printf(g_str_l06_debug_message);
        return;
    }
    polygon = g_paths_l06[path];
    timer = (flags & 0x40) ? -1 : 2;
    qcopy(previous, polygon->points);
    index = 0;
    if (index < polygon->count) {
        /* The dead null test (polygon was already read above) keeps the outer
         * loop unrotated at jump1; delete_null_pointer_checks removes it before
         * loop.c, which then hoists only timer << 16, as retail's loop shows.
         * Allowed by owner ruling (2026-11-09). */
        while (index < (polygon ? polygon->count : 0)) {
            /* cse reuses this 1 for the case-1 compare, kept in $s1 across the call. */
            one = 1;
            vec_scale_to_length(advance, g_camera_l06.matrix[2], scale * 1.2f);
            qcopy(point, &polygon->points[index]);
            switch (flags & 7) {
            case 1:
                effect_create_timed(point, data, 0, owner, scale, 0x7F, timer, 0xFF);
                break;
            case 2:
                effect_create_timed(point, data, one, owner, scale, 0x7F, timer, 0xFF);
                break;
            case 4:
                point[2] += scale * 0.5f;
                {
                    int n = index;
                    do {
                        effect_create_timed(point, data, n % 10 + 2, owner, scale, 0x7F, timer, 0xFF);
                        FastVecAdd(point, point, advance);
                        n /= 10;
                    } while (n != 0);
                }
                break;
            }
            qcopy(previous, &polygon->points[index]);
            index += stride;
        }
    }
}
