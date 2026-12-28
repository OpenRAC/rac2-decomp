#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/cuboid.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/hoverbike_racer.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/vehicles.h"

extern void level_store_value_pair_kr(int, void *);
/* Only the first pointer slot at each absolute symbol is described here. */
extern char *g_cuboids_l04[] __attribute__((sda)) NOT_SDA, *g_moby_list_head_l04[] __attribute__((sda)) NOT_SDA, *g_moby_pool_start_l04[] __attribute__((sda)) NOT_SDA;
extern CameraSystem g_camera_l04 NOT_SDA;
extern int g_current_lap, g_race_time_ticks;
extern int g_race_progress_counter __attribute__((sda));
extern Moby *g_race_bike_child_moby __attribute__((sda));
extern void part_refresh_active_records(char *),racer_activate_linked(char *);
/* Puts the race back at the start: moves the controller to its start spot, clears the race counters and hides or shows the racers. */
void race_reset_controller_kr(Moby *controller,int hidden)
{
    float point[4] __attribute__((aligned(16))), rotation[4] __attribute__((aligned(16)));
    HoverbikeRacerVars *vars = controller->pvars;
    Moby *obj;
    *(VecQuad *)point=*(VecQuad *)((Cuboid *)((vars->start_area<<7)+(unsigned int)g_cuboids_l04[0]))->position;
    *(VecQuad *)rotation=*(VecQuad *)((Cuboid *)((vars->start_area<<7)+(unsigned int)g_cuboids_l04[0]))->rotation;
    g_camera_l04.shake[0].frames_max=g_camera_l04.shake[2].frames=*(int *)&g_camera_l04.shake[2].amplitude=g_camera_l04.shake[0].frames=*(int *)&g_camera_l04.shake[0].amplitude=0;
    racer_release_sound_handles(controller,vars);
    racer_reset_state(controller,0);
    hoverbike_init_race_course(controller);
    hero_reset_position_and_direction(point,rotation,0x31,1);
    controller->state=2;
    vec_copy(controller->position, point);vec_copy(controller->rot, rotation);
    controller->flags=(controller->flags&0xffbe)|0x400;
    vars->race_frames=150;
    controller->update_dist=255;
    vars->respawn_area=0;
    g_current_lap=0;g_race_time_ticks=0;g_race_progress_counter=0;
    obj=g_moby_list_head_l04[0];
    vars->passed_checkpoint=0;
    for(;obj;obj=obj->next) {
        unsigned short type=(unsigned short)obj->oclass;
        if ((unsigned int)(type-MOBY_CLASS_HOMING_ROCKET)<2 || (short)type==MOBY_CLASS_DEBRIS_PIECE_3 || (short)type==MOBY_CLASS_DEBRIS_PIECE_4 || (short)type==MOBY_CLASS_DEBRIS_PIECE_5 || (short)type==MOBY_CLASS_DEBRIS_PIECE_6 || (short)type==MOBY_CLASS_FLASH_LIGHT || (short)type==MOBY_CLASS_GLOW_PARTICLE || (short)type==MOBY_CLASS_FALLING_SPARK) DeleteMoby(obj);
    }
    part_refresh_active_records(controller);racer_activate_linked(controller);
    g_hero.camera_id=26;
    g_camera_l04.in_water=0;
    g_hero.item_select_blocked=1;
    g_hero.hide_hero=1;
    g_hero.moby->collision=0;
    g_hero.quick_drops=1;
    if (hidden) {
        Moby *hiddenObj;
        controller->command=0;
        controller->flags|=0x41;
        level_store_value_pair_kr(0,0);
        if (vars->rider!=-1) {
            Moby *child;
            hiddenObj=(Moby *)(g_moby_pool_start_l04[0]+(vars->rider<<8));
            child=g_race_bike_child_moby;
            hiddenObj->flags|=MOBY_HIDDEN | MOBY_NO_ANIM;
            if(child) child->flags|=MOBY_HIDDEN | MOBY_NO_ANIM;
        }
        { char *base=g_moby_pool_start_l04[0];
        int noChild=-1;
        int i, *slot;
        for(slot=(int *)vars->racers,i=20;i>=0;i--,slot++) {
            if(*slot!=noChild) {
                Moby *child;
                hiddenObj=(Moby *)(base+(*slot<<8));
                hiddenObj->flags|=MOBY_HIDDEN | MOBY_NO_ANIM;
                child=((EnemyHoverbikeVars *)hiddenObj->pvars)->rider;
                if(child) child->flags|=MOBY_HIDDEN | MOBY_NO_ANIM;
            }
        }
        }
    } else controller->command=2;
}
