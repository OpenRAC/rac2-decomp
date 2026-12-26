#include "common.h"
#include "units.h"
#include "pvars/lamp.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
extern unsigned char g_camera_target_view[];
extern char *part_spawn_object_following_effect(void *, void *, unsigned int, float, int, int, float, int, int, int);
extern void part_l00_spawn_spark_burst(void *, void *, float, void *, float, int, int, float, float, float);
/* Two complete vectors supply the lower and upper component ranges. */
extern Vec4 g_lamp_piece_vectors[2] __attribute__((sda));
extern float g_lamp_piece_params_b[2] __attribute__((sda));
extern float g_lamp_piece_params_c[2] __attribute__((sda));
extern int g_lamp_piece_color __attribute__((sda));
/* Updates a Lamp: when it breaks it throws out a burst of sparks and then removes itself. */
void lamp_update(Moby *object)
{
    Vec4 velocity,zero,acceleration;
    LampVars *work=object->pvars;
    velocity.q=0; velocity.f[2]=-23;
    switch(object->state) {
    case 0:
        FastVecScale(&velocity,&velocity,object->scale);
        part_spawn_object_following_effect(&velocity, object, 0x32608080, object->scale*5250000, -1, 1, object->scale*15, -1, 0, 96);
        moby_set_state(object,1,-1); break;
    case 1:
        if(moby_get_hit(object,0x4010000,0) && !work->unbreakable)moby_set_state(object,2,-1);
        object->hit_slot=MOBY_NO_HIT; break;
    case 2:
        part_explode_object_into_pieces(object,g_lamp_piece_vectors,g_lamp_piece_params_b,g_lamp_piece_params_c,65535,0,g_lamp_piece_color,0,65535,255,0);
        zero.q=0; vec_local_offset_to_world((char *)object,(char *)&zero,velocity.f[0],velocity.f[1],velocity.f[2]);
        acceleration.q=0; acceleration.f[2]=-PER_SEC(5);
        part_l00_spawn_spark_burst(object, &velocity, object->scale+object->scale, &acceleration, PER_SEC(12), 40, 0, 1, 5, 1);
        DeleteMoby(object); break;
    }
}
