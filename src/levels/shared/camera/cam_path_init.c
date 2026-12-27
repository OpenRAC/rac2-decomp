#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

typedef struct { char pad[0x10]; float rate, limit; int active; short state; short pad1e; float epsilon; int flags; char pad28[8]; } PathSpring;
typedef struct { char pad[0x40]; int flags; int pad44; float angle; float scale; } PathMotion;
typedef struct { float a, b; char pad[8]; float c; } PathLimits;
typedef struct { int a, b, c, d, enabled; } PathFlags;
/* A fixed sixteen-byte header followed by a variable number of vector records. */
typedef struct { int count; int reserved[3]; float point[0][4]; } CameraPath;
extern char *g_camera_defs_l13;
extern char *g_rails_l13;
extern LevelPath *g_paths_l13[];

/* Sets up the path camera: spring and speed settings, and for the two-route mode, works out where each marker sits along its route. */
void cam_path_init(Camera *camera) {
    float projected[4];
    int segment;
    float fraction;
    char *status;
    char *settings = *(char **)(g_camera_defs_l13 + camera->def_index * 32 + 0x1C);
    LevelPath *first;
    LevelPath *route;
    LevelPath *other;
    CameraPath *other_route;
    int i;
    int j;
    int previous;
    int previous_index;
    int current;
    int steps;
    {
        char *private = camera->state_buf;
        PathMotion *motion = (PathMotion *)(private + 0x80);
        motion->scale = 1.5f;
        motion->flags = 0;
        if (*(int *)(settings + 0x30) == 3) motion->scale = 0.5f;
        motion->angle = DEG(12);
    }
    status = &camera->activation;
    {
        char *private = camera->state_buf;
        PathLimits *limits = (PathLimits *)(private + 0xE0);
        limits->a = 6.0f;
        limits->b = 0.5f;
        limits->c = 2.0f;
    }
    {
        char *private = camera->state_buf;
        PathSpring *spring = (PathSpring *)private;
        spring->limit = 0.175f;
        spring->epsilon = 0.0005f;
        spring->rate = 0.01f;
        spring->active = 0;
        spring->state = 0;
        spring->flags = 0;
        vec_clear_128((VecQuad *)spring);
    }
    {
        char *private = camera->state_buf;
        PathSpring *spring = (PathSpring *)(private + 0x30);
        *(float *)((char *)spring + 0x24) = 0.3f;
        spring->epsilon = 0.01f;
        *(float *)((char *)spring + 0x28) = 0.2f;
        *(short *)((char *)spring + 0x2C) = 0;
        vec_clear_128((VecQuad *)spring);
    }
    {
        char *private = camera->state_buf;
        PathSpring *spring = (PathSpring *)(private + 0x100);
        vec_clear_128((VecQuad *)spring);
        vec_clear_128((VecQuad *)(private + 0x120));
        *(float *)((char *)spring + 0x40) = 3.0f;
        *(float *)((char *)spring + 0x30) = 0.003f;
        *(float *)((char *)spring + 0x34) = 0.1f;
        *(float *)((char *)spring + 0x38) = 0.2f;
        *(int *)((char *)spring + 0x3C) = 0;
    }
    {
        PathFlags *flags = (PathFlags *)((camera->state_buf) + 0x150);
        flags->a = 0;
        flags->b = 0;
        flags->c = 0;
        flags->d = 0;
        flags->enabled = 1;
    }
    if (*(int *)(settings + 0x30) == 2 && *(short *)(settings + 0x34) == 0) {
        route = (CameraPath *)g_paths_l13[*(int *)(settings + 0x20)];
        other_route = *(CameraPath **)(g_rails_l13 + *(int *)(settings + 0x24) * 32 + 0x10);
        first = (CameraPath *)g_paths_l13[*(int *)(settings + 0x28)];
        other = (CameraPath *)g_paths_l13[*(int *)(settings + 0x2C)];
        *(short *)(settings + 0x34) = 1;
        for (i = 0; i < first->count; i++) {
            find_nearest_path_point((CameraPath *)route, &first->points[i], projected, &segment, &fraction, 0, 20.0f, 5.0f, 0.0f);
            first->points[i].x = first->points[(i)].w;
            first->points[(i)].w = (float)segment;
        }
        previous_index = first->count - 1;
        for (i = 0; i < first->count; i++) {
            previous = FloatToInt(first->points[(previous_index)].w);
            current = FloatToInt(first->points[(i)].w);
            steps = current - previous;
            if (steps < 0) steps += route->count;
            fraction = 0.0f;
            for (j = 0; j < steps; j++)
                /* BUG: i where j was meant, so it adds the length of one piece again and again. */
                fraction += route->points[((previous + i) % route->count)].w;
            first->points[(i)].y = fraction;
            previous_index = i;
        }
        for (i = 0; i < other->count; i++) {
            find_nearest_path_point(other_route, &other->points[i], projected, &segment, &fraction, 0, 20.0f, 5.0f, 0.0f);
            other->points[i].x = other->points[(i)].w;
            other->points[(i)].w = (float)segment;
        }
        previous_index = other->count - 1;
        for (i = 0; i < other->count; i++) {
            previous = FloatToInt(other->points[(previous_index)].w);
            current = FloatToInt(other->points[(i)].w);
            steps = current - previous;
            if (steps < 0) steps += other_route->count;
            fraction = 0.0f;
            for (j = 0; j < steps; j++)
                /* BUG: as above. */
                fraction += *(float *)((char *)other_route + (((previous + i) % other_route->count) << 4) + 28);
            other->points[(i)].y = fraction;
            previous_index = i;
        }
    }
    *(short *)(status + 0xA) = 0;
}
