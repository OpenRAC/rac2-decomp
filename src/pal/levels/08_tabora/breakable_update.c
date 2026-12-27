#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"

#include "pvars/breakable.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float moby_update_aim_target_strength_pal(void *,void *);
extern void gfx_start_color_fade_pal(void *,void *);
extern void gfx_update_color_fade_pal(void *,void *);
extern void part_spawn_bolt_pickups_pal(void *,int,int,int,int,int,float);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,int);
extern int g_active_emitter_count __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_breakable_effect_ids[];

/* A breakable object with a few hit points: flashes when hit, and when destroyed it bursts into effects (PAL version). */
/* A breakable object with a few hit points: flashes when hit, and when destroyed it bursts into effects (PAL version). */
void breakable_update_l08_pal(Moby *moby) {
    BreakableVars *vars=moby->pvars;
    float hit;
    float offset[4] __attribute__((aligned(16)));
    int effect_id;
    switch(moby->state) {
    case 0:
        vars->info.max_health=5;
        vars->info.health=5.0f;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        moby->rot[2]=FastAddRotations(moby->rot[2],vars->turn_speed*PAL_SPEED(DEG_PER_SEC(1)));
        hit=moby_update_aim_target_strength_pal(moby,moby_get_hit(moby,0x230000,0));
        if(hit>0.0f) {
            vars->fade.color[0]=255;
            vars->fade.color[1]=128;
            vars->fade.color[2]=128;
            gfx_start_color_fade_pal(moby,&vars->fade);
            if(g_active_emitter_count<4) vars->info.health-=hit;
        }
        if(vars->info.health<0.0f) {
            PlayMobySound(0,0,moby);
            moby_set_state(moby,2,-1);
        }
        gfx_update_color_fade_pal(moby,&vars->fade);
        moby->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        set_moby_color(moby,vars->fade.normal[0],vars->fade.normal[1],vars->fade.normal[2]);
        if(moby_count_group_not_in_state(moby->group,-1)==1) {
            effect_id=*(int *)((g_current_map_index << 2)+(char *)g_breakable_effect_ids)*35-1;
            part_spawn_bolt_pickups_pal(moby,effect_id,effect_id,3,-1,math_random_int_range(1,3),0.0f);
        }
        *(VecQuad *)offset=0;
        offset[0]=PAL_SPEED(PER_SEC(7)); offset[1]=PAL_SPEED(PER_SEC(4));
        matrix_mul_vec3(offset,offset,moby->rot_rows);
        if(moby->in_view) part_spawn_masked_debris_pal(moby,255,offset,3.0f,6.0f,3.0f,6.0f,255);
        else part_spawn_masked_debris_pal(moby,170,offset,3.0f,6.0f,3.0f,6.0f,255);
        DeleteMoby(moby);
        break;
    }
}
