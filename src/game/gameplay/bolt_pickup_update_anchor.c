#include "common.h"
#include "structs/moby.h"

/* -frac2-qcopy -frac2-qcopy-barrier: the grouped lq/sq copies with their barrier.
   `slot` holds the parent link address, then the final add's origin. */

typedef int ParticleWord __attribute__((mode(TI)));
typedef union { ParticleWord word; float f[4]; } ParticleVector;
extern void FastVecAdd(void *, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern int coll_apply_push_to_object(void *, void *, void *, void *, void *, void *);
extern char *moby_get_private_value_2(u8 *);
extern void vec_clear_128(ParticleWord *);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void FastVecScale(void *, void *, float);

/* Update the pickup's anchor, turn it, and compose the visible orientation. */
/* Keeps a bolt pickup attached to what it sits on, spins it and works out its drawn position and angle. */
void bolt_pickup_update_anchor(Moby *object, void *outPosition, void *outAngles)
{
    char *state=object->pvars;
    ParticleVector spinMatrix[3], anchorMatrix[3];
    ParticleVector rotation, offset, position, angles;
    char *parent;
    float step, tilt, radius, lift;
    int detach;
    u8 *origin; char *slot;
    if (*(char **)(state+0x5c)) {
        coll_apply_push_to_object(object,*(char **)(state+0x5c),state,state+0x10,&position,&angles);
    } else {
        qcopy(&position, state);
        qcopy(&angles, state+0x10);
    }
    origin = object->position;
    do {
    if (object->state==3 && *(char **)(state+0x5c)) {
        parent=*(char **)(state+0x5c);
        detach=0;
        if (*(u8 *)(parent+0x20)==254) detach=1;
        else if (*(u8 *)(parent+0x20)==253) detach=1;
        else if (!coll_test_point(object->position,0x22,object,0.25f)) detach=1;
        if (detach) {
            object->state=1;
            vec_clear_128((ParticleWord *)(state+0x30));
            *(float *)(state+0x3c)=1.0f;
            parent=(char *)moby_get_private_value_2((u8 *)*(char **)(state+0x5c));
            slot = state+0x5c;
            if (parent) {
                qcopy(state+0x20, parent+0x10);
                *(char **)slot=0;
            } else {
                vec_clear_128((ParticleWord *)(state+0x20));
                *(char **)slot=0;
            }
        }
    }
    switch (object->oclass) {
    case 13: step=0.04f; tilt=-0.25f; radius=0.04875f; lift=0.325f; break;
    case 14: step=0.03f; tilt=-0.5f; radius=0.0245f; lift=0.35f; break;
    case 15: step=0.025f; tilt=-0.4f; radius=0.05625f; lift=0.375f; break;
    default: step=0.0175f; tilt=-0.35f; radius=0.135f; lift=0.3f; break;
    }
    if (*(u8 *)(state+0x55)&1) {
        *(float *)(state+0x50)=FastAddRotations(*(float *)(state+0x50),step);
        *(float *)(state+0x58)=FastAddRotations(*(float *)(state+0x58),-0.0125f);
    } else {
        *(float *)(state+0x50)=fast_subtract_rotations(*(float *)(state+0x50),step);
        *(float *)(state+0x58)=fast_subtract_rotations(*(float *)(state+0x58),-0.0125f);
    }
    qcopy(&rotation, state+0x50);
    rotation.f[1]=tilt;
    euler_rotation_basis(spinMatrix,&rotation);
    euler_rotation_basis(anchorMatrix,&angles);
    multiply_matrix3x3(object->rot_rows,anchorMatrix,spinMatrix);
    FastVecScale(origin,&anchorMatrix[2],radius);
    FastVecScale(&offset,object->rot_rows,lift);
    FastVecAdd(origin,origin,&offset);
    } while (0);
    slot = (char *)origin; FastVecAdd(slot,slot,&position);
    if (outPosition) qcopy(outPosition, &position);
    if (outAngles) qcopy(outAngles, &angles);
}
