#include "common.h"
#include "structs/moby.h"

typedef int Quadword __attribute__((mode(TI)));
extern int g_shot_moby_count __attribute__((sda));
extern void vec_scale_to_length(void *dst, void *src, float scale);
extern int part_alloc_effect_slot(void *object, void *position, float x, float y, float z);
extern void func_002A0F48(void *object);

/* Initialize a kind-0xA82 object and its private record. */
char *shot_moby_create_pal(void *position, void *direction,
                  float speed, float param_68, float param_70, float param_74,
                  unsigned char color0, unsigned char color1,
                  unsigned char color2, unsigned char color3,
                  unsigned short flags, void *owner)
{
    Moby *object;
    char *data;
    unsigned int alpha;

    if (g_shot_moby_count < 17)
        return 0;
    object = CreateMoby(0xA82);
    if (object != 0) {
        data = object->pvars;
        *(Quadword *)object->position = *(Quadword *)position;
        vec_scale_to_length(data, direction, speed * 0.020000001f);
        alpha = 255;
        object->state = 0;
        object->draw_dist = alpha;
        object->update_dist = alpha;
        *(void **)(data + 0x50) = owner;
        *(int *)(data + 0x54) = 0;
        object->scale = 0.015f;
        object->flags |= MOBY_OWN_MATRIX;
        *(float *)(data + 0x60) = speed;
        *(float *)(data + 0x68) = param_68;
        *(float *)(data + 0x70) = param_70;
        data[0x78] = color0;
        data[0x79] = color1;
        data[0x7A] = color2;
        data[0x7B] = color3;
        *(float *)(data + 0x74) = param_74;
        *(int *)(data + 0x5C) = 0;
        *(unsigned short *)(data + 0x7E) = flags;
        *(int *)(data + 0x58) = 0;
        if (owner == 0)
            data[0x7C] = 1;
        else
            data[0x7C] = 0;
        *(short *)(data + 0x6E) = part_alloc_effect_slot(object, 0, 1.0f, 1.0f, 1.0f);
        func_002A0F48(object);
    }
    return object;
}
