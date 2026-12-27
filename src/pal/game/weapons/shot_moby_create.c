#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "pvars/target_seeking_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

extern int g_shot_moby_count __attribute__((sda));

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
    object = CreateMoby(MOBY_CLASS_TARGET_SEEKING_PROJECTILE);
    if (object != 0) {
        data = object->pvars;
        vec_copy(object->position, position);
        vec_scale_to_length(data, direction, speed * PAL_SPEED(PER_SEC(1)));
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
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
