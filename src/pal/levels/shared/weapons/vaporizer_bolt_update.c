#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"
#include "pvars/vaporizer_bolt.h"
typedef int MovingEffectWord128 __attribute__((mode(TI)));
typedef union { MovingEffectWord128 word; float values[4]; } MovingEffectVector;
extern int save_is_record_value(int, int);
extern void DeleteMoby(void *);
extern void vec_transform_or_copy(void *, void *);
extern void vaporizer_update_passes(char *);
extern void FastVecAdd(void *, void *, void *);
extern float IntToFloat(int);
extern void lerp_vector(void *, void *, void *, float);
extern void vaporizer_add_chain_joint_pal(char *, void *);
extern void vaporizer_bolt_spawn_spark_pal(char *, void *);
extern int vaporizer_bolt_test_hit_pal(char *, void *);
extern int fast_dec_word_timer(void *);

/* Updates a Vaporizer bolt moby. It moves each frame, leaves a trail and sparks behind it, and ends when it hits something, leaves the map, or runs out of time. */
void vaporizer_bolt_update_pal(Moby *object) {
    VaporizerBoltVars *state = object->pvars;
    MovingEffectVector previous, point;
    int i;
    float *position;
    if (!save_is_record_value(0xC04, state->unk_1A)) {
        DeleteMoby(object);
        return;
    }
    switch ((unsigned char)object->state) {
    case 2:
        vec_transform_or_copy(object->position, object->position);
        vaporizer_update_passes(object);
        break;
    default:
    if (state->unk_28 == 1)
        qcopy(&previous,state->unk_40);
    else
        qcopy(&previous,object->position);
    position = object->position;
    FastVecAdd(position, position, state);
    if (state->unk_28 == 1)
        FastVecAdd(state->unk_40, state->unk_40, state->unk_30);
    if ((unsigned char)object->state == 0)
        object->state = 1;
    for (i = 0; i < 4; i++) {
        lerp_vector(&point, &previous, position, IntToFloat(i) * 0.25f);
        vaporizer_add_chain_joint_pal(object, &point);
    }
    vaporizer_bolt_spawn_spark_pal(object, position);
    lerp_vector(&point, &previous, position, 0.5f);
    vaporizer_bolt_spawn_spark_pal(object, &point);
    if (object->position[0] < 2.0f || object->position[0] > 1021.0f ||
        object->position[1] < 2.0f || object->position[1] > 1021.0f ||
        object->position[2] < 2.0f || object->position[2] > 1021.0f) {
        if (object->position[0] < 5.0f) object->position[0] = 5.0f;
        if (object->position[1] < 5.0f) object->position[1] = 5.0f;
        if (object->position[2] < 5.0f) object->position[2] = 5.0f;
        {
            float hi = 1016.0f;
            if (object->position[0] > hi) object->position[0] = hi;
            if (object->position[1] > hi) object->position[1] = hi;
            if (object->position[2] > hi) object->position[2] = hi;
        }
        object->state = 2;
    } else if (vaporizer_bolt_test_hit_pal(object, &previous) || fast_dec_word_timer((char *)state + 0x10)) {
        object->state = 2;
    } else {
        vaporizer_update_passes(object);
    }
    break;
    }
}

