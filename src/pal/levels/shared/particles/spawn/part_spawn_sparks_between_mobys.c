#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
/* part_spawn_sparks_between_mobys_pal, the PAL copy of part_spawn_sparks_between_mobys: the same C, where expr 0.16666667f becomes 0.20000002f; wrap math_random_float_range(g_moby_link_spark_max_life*0.5f,ref_L00_003ADCD8_; rename func_1163B0 becomes rand. */
/* part_spawn_sparks_between_mobys_pal (456 bytes): own unit, -O2 -G8 -ffunction-sections (from the -g8 name). */
#include "structs/vector.h"
extern int g_moby_link_spark_count __attribute__((sda));
extern float g_moby_link_spark_max_life __attribute__((sda));
extern float g_moby_link_spark_scale __attribute__((sda));
extern void *part_spawn_hero_relative(void *,void *,int,int,int,int,float);
/* swap16 is private to this unit: retail swaps the two 16-byte values with lq/lq/sq/sq through the parameters' stack homes, which plain C does not emit. Allowed by owner ruling (2026-11-09). */
static __inline__ void swap16(void *x, void *y) {
    __asm__ __volatile__("lq $2,0x0(%0)\n\tlq $3,0x0(%1)\n\tsq $2,0x0(%1)\n\tsq $3,0x0(%0)"
                         : : "r"(x), "r"(y) : "$2", "$3", "memory");
}
/* Spawns sparks that travel from one moby toward another, from a random end (PAL: counts at 50 Hz). */
void part_spawn_sparks_between_mobys_pal(char *from, char *to)
{
 float along[4], position[4], to_other[4];
 int i, life;
 unsigned char color;
 float distance;
 if(!to || ((Moby *)to)->oclass!=((Moby *)from)->oclass) return;
 if((unsigned char)to[0x20]!=MOBY_FREE) { if((unsigned char)to[0x20]!=MOBY_DELETED) {
 for(i=0;i<g_moby_link_spark_count;) {
   if(rand()&1)
     swap16(&from, &to);
   i++;
   vec_copy(position, from+0x10);
   life=FloatToInt(((math_random_float_range(g_moby_link_spark_max_life*0.5f,g_moby_link_spark_max_life)) * 5.0f + 2.0f) * 0.16666667f);
   color=life;
   FastVecSub(to_other,to+0x10,position);
   vec_copy(along, to_other);
   distance=FastVecLength(along);
   FastVecScale(along,along,math_random_float_range(0,0.9f));
   add_vectors(to_other,position,along);
   vec_scale_to_length(along,along,math_random_float_range(0.20000002f,distance/IntToFloat(life*4)));
   { int c=math_random_int_below(255);
   part_spawn_hero_relative(position,along,0x604040FF,color,(unsigned char)c,0,g_moby_link_spark_scale); }
 }
}
}
}
