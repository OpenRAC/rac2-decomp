#include "common.h"
#include "pvars/target_seeking_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"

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
    TargetSeekingProjectileVars *data;
    unsigned int alpha;

    if (g_shot_moby_count < 17)
        return 0;
    object = CreateMoby(0xA82);
    if (object != 0) {
        data = object->pvars;
        *(VecQuad *)object->position = *(VecQuad *)position;
        vec_scale_to_length(data, direction, speed * 0.020000001f);
        alpha = 255;
        object->state = 0;
        object->draw_dist = alpha;
        object->update_dist = alpha;
        data->owner = owner;
        data->unk_54 = 0;
        object->scale = 0.015f;
        object->flags |= MOBY_OWN_MATRIX;
        data->speed = speed;
        data->unk_68 = param_68;
        data->unk_70 = param_70;
        data->color_78 = color0;
        data->color_79 = color1;
        data->color_7A = color2;
        data->color_7B = color3;
        data->unk_74 = param_74;
        data->unk_5C = 0;
        data->unk_7E = flags;
        data->unk_58 = 0;
        if (owner == 0)
            data->unk_7C = 1;
        else
            data->unk_7C = 0;
        data->effect_slot = part_alloc_effect_slot(object, 0, 1.0f, 1.0f, 1.0f);
        func_002A0F48(object);
    }
    return object;
}
