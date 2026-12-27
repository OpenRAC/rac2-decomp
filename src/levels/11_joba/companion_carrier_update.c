#include "common.h"
#include "globals/race_challenge_entry.h"
#include "structs/cuboid.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/particles.h"
#include "moby_classes.h"
#include "globals/carrier_entry_entry.h"
/* companion_carrier_update: a Joba moby's state machine with a companion moby (class 0xCF6).
   State 0 spawns the companion; 1 sets or clears flag bits 0x41 on both from a level flag
   and waits on its linked moby's state and IsPointInCuboid; 2 makes three
   hoverbike_bomb_spawn calls with randomised directions; 3 waits for IsPointInCuboid to clear.
   In states 1-3 it oscillates its height, places the companion at its offset and emits
   three particles.
   Built -O2 -G0 in its own unit. The random bounds are a two-float block: the lower is
   read through $gp, the upper as the block's second word, a two-instruction absolute
   load that stays out of the call's delay slot as in retail.
*/
#include "pvars/companion_carrier.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern u8 *hoverbike_bomb_spawn(u8 *, u8 *, u8 *, float);
extern int g_current_race_index_l11[] NOT_SDA __attribute__((sda));
extern RaceChallengeEntry g_race_challenge_table_l11[];
extern Moby *g_moby_pool_start_l11[] NOT_SDA __attribute__((sda));
extern Cuboid *g_cuboids_l11[] NOT_SDA __attribute__((sda));
/* The random bounds at 001B2388: lower, upper. Retail reads the lower through $gp and the
   upper as the block's second word, absolutely. */
extern float g_carrier_float_params SDATA(D_L11_001B2388);
extern float D_L11_001B2388_block[] __asm__("D_L11_001B2388") __attribute__((sda));
extern char g_carrier_particle_c[] NOT_SDA __attribute__((sda));
extern char g_carrier_particle_b[] NOT_SDA __attribute__((sda));
extern char g_carrier_particle_a[] SDATA(D_L11_001B2358);
/* Updates a floating enemy (moby class 3718) that carries a companion moby: it spawns the companion, bobs up and down, fires three shots at a time, and drops sparks. */
void companion_carrier_update(Moby *moby)
{
    float vec[4], pos[4], dir[4], tmp[4];
    CompanionCarrierVars *vars = moby->pvars;
    int active=0, i, ready;
    float spread, sine, cosine;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        vars->child=CreateMoby(MOBY_CLASS_TRIBE_FIGHTER);
        vars->bob_phase=0; vars->bob_offset=0;
        if(vars->child) {
            moby_init_child_from_parent(vars->child,0);
            vars->child->flags|=6;
            anim_start_blended(vars->child,0x10,0,0);
        }
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if ((g_race_challenge_table_l11[g_current_race_index_l11[0]].flags&RACE_ONE_TURRET) && !vars->is_free) {
            moby->flags|=0x41;
            vars->child->flags|=0x41;
            moby->collision=0;
            return;
        }
        active=1;
        moby->flags&=0xFFBE;
        vars->child->flags&=0xFFBE;
        moby->collision=moby->pclass->collision;
        ready=1;
        if(vars->linked_moby!=-1) { Moby *linked=&g_moby_pool_start_l11[0][vars->linked_moby]; ready=0; if((unsigned char)(char)linked->state!=3) ready=active; }
        if (ready && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index))
            moby_set_state(moby,2,-1);
        break;
    case 2:
        active=1;
        spread=math_random_float_range(0.0f,0.333f);
        for(i=0;i<3;i++) {
            moby_transform_joint_to_world(moby,i==0?3:i==1?2:4,vec);
            *(VecQuad *)tmp = 0;
            tmp[0]=math_random_float_range(-1.0f,1.0f);
            tmp[3]=1.0f;
            tmp[1]=spread+spread-1.0f;
            spread+=0.333f;
            vec_copy(dir, tmp);
            transform_vector(dir,dir,&g_cuboids_l11[0][vars->cuboid]);
            {
                float high = D_L11_001B2388_block[1];
                float low = g_carrier_float_params;
                hoverbike_bomb_spawn(moby,vec,dir,math_random_float_range(low,high)*PER_SEC_SQ(1));
            }
        }
        moby_set_state(moby,3,-1);
        break;
    case 3:
        active=1;
        if(!IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index)) moby_set_state(moby,1,-1);
        break;
    }
    if(active) {
        vars->bob_phase=FastAddRotations(vars->bob_phase,PER_SEC(DEG(120)));
        sine=FastCos(vars->bob_phase);
        cosine=FastSin(vars->bob_phase);
        moby->position[2]-=vars->bob_offset;
        vars->bob_offset=cosine*0.1f;
        moby->position[2]+=vars->bob_offset;
        moby->rot[1]+=cosine*0.0015f;
        moby->rot[0]+=sine*0.0015f;
        vec_copy(vars->child->rot, moby->rot);
        FastVecScale(vec,moby->rot_rows[2],1.46f);
        FastVecAdd(vars->child->position,moby->position,vec);
        MobyAnimAdvance(vars->child);
        refresh_moby_spatial_bounds(vars->child);
        FastVecScale(vec,moby->rot_rows[2],0.59f);
        FastVecAdd(pos,moby->position,vec);
        vec[0]=vec[1]=0.0f;
        vec[2]=-(math_random_float_range(2.25f,3.5f)*(1.0f/60.0f));
        part_spawn_object_relative_particle(moby,pos,vec,g_carrier_particle_c,1);
        vec[2]=-(math_random_float_range(3.0f,5.0f)*(1.0f/60.0f));
        part_spawn_object_relative_particle(moby,pos,vec,g_carrier_particle_b,1);
        vec[2]=-(math_random_float_range(4.0f,8.0f)*(1.0f/60.0f));
        part_spawn_object_relative_particle(moby,pos,vec,g_carrier_particle_a,1);
    }
}
