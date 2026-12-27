#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"

extern void EmitExplosionParticles_pal(char *, void *, void *, float);
extern CameraSystem g_camera;
typedef struct {
    short time, duration, visible, pad6;
    float inner, outer, fade, size;
    int orient, extra;
    int values[5];
    int mode, flags;
    char *owner;
} EffectState;

/* Spawns an explosion object (CreateMoby) and starts its effect (EmitExplosionParticles). */
char *SpawnExplosion_pal(Vec4A *position, int shake_camera, int puff_count, int puff_count_2,
                  int puff_count_3, int spark_count, int trail_count, int orient, float size, float distance,
                  int mode, int extra, int flags, char *owner)
{
    Vec4A delta, radial, attachment, sphere, direction;
    Moby *moby;
    EffectState *state;
    float angle;
    moby=CreateMoby(MOBY_CLASS_FOLLOW_TARGET);
    if (moby) {
        moby->update_dist=255;
        moby->state=0;
        moby->draw_dist=255;
        state=moby->pvars;
        qcopy(moby->position,position);
        moby->position[3]=1.0f;
        FastVecSub(&delta,(Vec4A *)g_camera.pos,moby->position);
        vec_scale_to_length(&delta,&delta,1.0f);
        gravity_get_up_direction(moby->position,(char *)&radial,1);
        qcopy(moby->rot_rows,&delta);
        FastVecCross(moby->rot_rows[1],moby->rot_rows,&radial);
        vec_scale_to_length(moby->rot_rows[1],moby->rot_rows[1],1.0f);
        FastVecCross(moby->rot_rows[2],moby->rot_rows[1],moby->rot_rows);
        moby->rot_rows[0][3]=moby->rot_rows[1][3]=moby->rot_rows[2][3]=0.0f;
        state->values[0]=puff_count;
        state->values[1]=puff_count_2;
        state->values[2]=puff_count_3;
        state->values[3]=spark_count;
        state->values[4]=trail_count;
        state->mode=mode;
        state->size=size;
        state->duration=state->time=50;
        state->inner=size+size;
        state->outer=size*4.0f;
        state->extra=extra;
        state->flags=flags;
        state->orient=orient;
        state->owner=owner;
        qzero_nc(&attachment);
        if (owner) moby_transform_point_by_attachment(moby,owner,moby->position,(char *)&attachment);
        qcopy(&sphere,moby->position);
        sphere.w=size*3.0f;
        if (fast_bsphere_check(&sphere,128.0f)==1) {
            state->visible=8;
            state->fade=0.125f;
            if (fast_vec_dist(position,(Vec4A *)g_camera.pos)<48.0f && shake_camera) {
                g_camera.shake[0].frames_max=0;
                g_camera.shake[0].frames=33;
                g_camera.shake[0].amplitude=0.075f;
            }
            if (state->orient) {
                FastVecSub(&direction,moby->position,(Vec4A *)g_camera.pos);
                vec_scale_to_length(&direction,&direction,1.0f);
                angle=(PI / 2)-FastArcSin(FastVecDot(&direction,(Vec4A *)g_camera.matrix[0]));
                if (angle<DEG(26)) state->orient=1;
                else state->orient=0;
            }
        } else {
            state->visible=0;
            state->orient=0;
        }
        EmitExplosionParticles_pal(moby,&radial,&attachment,distance);
    }
    return moby;
}
