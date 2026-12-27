#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern void compute_moby_joint_matrices(void *, int, int);
extern void sceVu0ScaleVector(void *, void *, float);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 unk_0C;
} CollScatterPointsInShapesShape;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 unk_08;
} CollScatterPointsInShapesData;

/* Choose collision shapes by volume and scatter points inside them.
 * Source structure follows RAC1's func_L00_0025BCF8_r in
 * overlays/shared/moby_ground_collision.c (GPL-3.0).
 * The float argument precedes the integer arguments in source, as in RAC1;
 * each register bank retains its own argument order in the EE ABI.
 */
int coll_scatter_points_in_shapes(float density, Moby *object, int limit, Vec4f *output, int mask)
{
    float volumes[20];
    char *shapes[20];
    Vec4f center, random, delta, point, jitter;
    char *shape;
    float total;
    int count, index, last, n, i, kind;
    float value;
    {
        char *shape = (char *)object->pclass->collision;
        if (shape == 0) return 0;
        if (((CollScatterPointsInShapesShape *)shape)->unk_02)
            compute_moby_joint_matrices(object, ((CollScatterPointsInShapesShape *)shape)->unk_02, 0);
        if (((CollScatterPointsInShapesShape *)shape)->unk_04 <= 0) return 0;
        shape += 16;
        total = 0.0f;
        count = 0;
        index = 0;
        {
            char *data = shape + 4;
            do {
                int kind;
                unsigned flags = *(unsigned *)(data - 4);
                unsigned active;
                last = flags >> 31;
                kind = flags & 255;
                active = flags & 0x20000;
                if (!(((mask >> index) ^ 1) & 1) && active) {
                    shapes[count] = shape;
                    switch (kind) {
                    case 0: case 1: case 2: {
                        float radius;
                        if (kind < 2) {
                            qcopy_nc(&center, shape + 16);
                            scale_vector(&center, &center, object->scale * (1.0f / 1024.0f));
                            radius = center.w;
                        } else {
                            qcopy_nc(&center, (void *)(0x70000000 + (*(int *)data << 4)));
                            qcopy_nc(&random, shape + 16);
                            FastVecAdd(&center, &center, &random);
                            FastVecScale(&center, &center, object->scale * (1.0f / 1024.0f));
                            radius = object->scale;
                            radius = ((CollScatterPointsInShapesData *)data)->unk_08 * radius * (1.0f / 1024.0f);
                        }
                        volumes[count] = radius * (radius * 4.1887903f) * radius;
                        break;
                    }
                    case 3: {
                        float radius, height, scaled_height;
                        qcopy_nc(&center, shape + 16);
                        FastVecScale(&center, &center, object->scale);
                        radius = center.w * object->scale;
                        radius *= 1.0f / 1024.0f;
                        height = *(float *)data;
                        scaled_height = height * (1.0f / 1024.0f);
                        height = scaled_height * object->scale;
                        volumes[count] = radius * (radius * 4.187743f) * radius + radius * (radius * (PI / 2)) * height;
                        break;
                    }
                    case 4: {
                        float radius, height;
                        sceVu0ScaleVector(&center, (void *)(0x70000000 + (*(short *)data << 4)), object->scale * (1.0f / 1024.0f));
                        sceVu0ScaleVector(&random, (void *)(0x70000000 + (((CollScatterPointsInShapesData *)data)->unk_02 << 4)), object->scale * (1.0f / 1024.0f));
                        FastVecSub(&delta, &center, &random);
                        radius = FastVecLength(&delta);
                        height = ((CollScatterPointsInShapesData *)data)->unk_08 * object->scale * (1.0f / 1024.0f);
                        volumes[count] = height * (height * (PI / 2)) * radius;
                        break;
                    }
                    }
                    total += volumes[count++];
                }
                index++;
                shape += 32;
                data += 32;
            } while (!last);
        }
    }
    n = (int)(density * total + 0.5f);
    if (limit < n) n = limit;
    for (i = 0; i < n; i++) {
        value = math_random_float_range(0.0f, total);
        {
            int selected;
            for (selected = 0; selected < count; selected++) {
                if (value < volumes[selected]) break;
                value -= volumes[selected];
            }
            shape = shapes[selected];
        }
        kind = (unsigned char)*shape;
        switch (kind) {
        case 0: case 1: case 2: {
            float radius, negative;
            if (kind < 2) {
                qcopy_nc(&center, shape + 16);
                FastVecScale(&center, &center, object->scale);
                radius = center.w * object->scale;
            } else {
                qcopy_nc(&center, (void *)(0x70000000 + (((CollScatterPointsInShapesShape *)shape)->unk_04 << 4)));
                qcopy_nc(&random, shape + 16);
                FastVecAdd(&center, &center, &random);
                FastVecScale(&center, &center, object->scale);
                radius = ((CollScatterPointsInShapesShape *)shape)->unk_0C * object->scale;
            }
            radius = radius * (1.0f / 1024.0f);
            divide_vector_xyz(&center, &center, 1024.0f);
            negative = -radius;
            for (;;) {
                random.x = math_random_float_range(negative, radius);
                random.y = math_random_float_range(negative, radius);
                random.z = math_random_float_range(negative, radius);
                if (FastVecLength(&random) <= radius) {
                    FastVecAdd(&random, &random, &center);
                    matrix_mul_vec3(&random, &random, object->rot_rows);
                    FastVecAdd(&output[i], &random, object->position);
                    break;
                }
            }
            break;
        }
        case 3: {
            float radius, height, a, b, angle;
            qcopy_nc(&center, shape + 16);
            FastVecScale(&center, &center, object->scale);
            radius = center.w * object->scale;
            height = *(float *)(shape + 4) * object->scale;
            divide_vector_xyz(&center, &center, 1024.0f);
            radius *= 1.0f / 1024.0f;
            height *= 1.0f / 1024.0f;
            a = square_root(math_random_float_range(0.0f, radius * radius));
            b = math_random_float_range(0.0f, height);
            angle = math_random_angle();
            random.x = FastCos(angle) * a;
            random.y = FastSin(angle) * a;
            random.z = b;
            FastVecAdd(&random, &random, object->position);
            FastVecAdd(&output[i], &center, &random);
            break;
        }
        case 4: {
            float radius, negative;
            char *data = shape + 4;
            sceVu0ScaleVector(&center, (void *)(0x70000000 + (*(short *)data << 4)), object->scale);
            sceVu0ScaleVector(&random, (void *)(0x70000000 + (((CollScatterPointsInShapesData *)data)->unk_02 << 4)), object->scale);
            FastVecSub(&delta, &random, &center);
            value = math_random_float_range(0.0f, 1.0f);
            FastVecScale(&delta, &delta, value);
            FastVecAdd(&point, &delta, &center);
            divide_vector_xyz(&point, &point, 1024.0f);
            radius = ((CollScatterPointsInShapesShape *)shape)->unk_0C * object->scale;
            radius *= 1.0f / 1024.0f;
            negative = -radius;
            do {
                jitter.x = math_random_float_range(negative, radius);
                jitter.y = math_random_float_range(negative, radius);
                jitter.z = math_random_float_range(negative, radius);
            } while (!(FastVecLength(&jitter) <= radius));
            FastVecAdd(&jitter, &jitter, &point);
            matrix_mul_vec3(&jitter, &jitter, object->rot_rows);
            FastVecAdd(&output[i], &jitter, object->position);
            break;
        }
        }
    }
    return n;
}
