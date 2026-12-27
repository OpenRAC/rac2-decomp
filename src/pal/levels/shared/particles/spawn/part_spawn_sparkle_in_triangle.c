#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "globals/sparkle_triangle.h"
/* part_spawn_sparkle_in_triangle_pal, the PAL copy of part_spawn_sparkle_in_triangle: the same C, where rename part_spawn_trail_2 becomes part_spawn_trail_2_pal; wrap math_random_int_range(g_sparkle_lifetime_min,g_sparkle_lifetime_max[0]) (((int). */
#include "structs/vector.h"
extern char *part_spawn_trail_2_pal(void *,void *,int,float);
extern float g_sparkle_speed_min_l16 __attribute__((sda));
extern float g_sparkle_speed_max_l16[] __attribute__((sda));
extern int g_sparkle_lifetime_min __attribute__((sda));
extern int g_sparkle_lifetime_max[] __attribute__((sda));
extern int g_sparkle_color_l16 __attribute__((sda));
extern int g_sparkle_field_b[] __attribute__((sda));
extern SparkleTriangle g_sparkle_triangle;
extern Vec4 g_zero_vector_l16 __attribute__((sda));
/* Spawns one sparkle at a random point inside a triangle around the object (PAL: 50 Hz lifetime). */
void part_spawn_sparkle_in_triangle_pal(char *object)
{
    float weights[4];
    VecQuad position[1],part[1];
    SparkleTriangle triangle;
    int life;
    float gravity,inverse_sum;
    Particle *particle;
    char *translation, *matrix;
    gravity=-(math_random_float_range(g_sparkle_speed_min_l16,g_sparkle_speed_max_l16[0])*PAL_ACCEL(0.00027777778f));
    life=PAL_FRAMES(math_random_int_range(g_sparkle_lifetime_min,g_sparkle_lifetime_max[0]));
    {
        float *weight=weights;
        int i;
        for(i=2;i>=0;i--) *weight++=math_random_float_range(0.0f,1.0f);
    }
    matrix=object+0xc0;
    translation=object+0x10;
    inverse_sum=1.0f/(weights[0]+weights[1]+weights[2]);
    {
        float *weight=weights;
        int i;
        for(i=2;i>=0;i--,weight++) *weight *= inverse_sum;
    }
    triangle.corners[0]=g_sparkle_triangle.corners[0];
    triangle.corners[1]=g_sparkle_triangle.corners[1];
    triangle.corners[2]=g_sparkle_triangle.corners[2];
    FastVecScale(position,triangle.corners,weights[0]);
    FastVecScale(part,&triangle.corners[1],weights[1]);
    FastVecAdd(position,position,part);
    FastVecScale(part,&triangle.corners[2],weights[2]);
    FastVecAdd(position,position,part);
    matrix_mul_vec3(position,position,matrix);
    FastVecAdd(position,position,translation);
    particle=part_spawn_trail_2_pal(position,&g_zero_vector_l16,life,gravity);
    if((char *)particle!=0) {
        particle->color=g_sparkle_color_l16;
        *(int *)&particle->size=g_sparkle_field_b[0];
    }
}
