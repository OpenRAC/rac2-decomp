/* tutorial_scene_objects_update_pal, the PAL copy of tutorial_scene_objects_update: the same C, where the angle becomes
   0.07330384f (6/5 of USA's) and the 4000 moby is skipped when g_current_map_index[0] is 0x33. */
#include "common.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/render.h"
#include "game/particles.h"

typedef struct {
    char pad0[0x30]; int state, timer; char pad38[12]; short count; char pad46[10]; char *out; char pad54[0x138]; struct StateObject { char pad[0x95]; unsigned char alpha; } *objects[1];
} TutorialSceneObjectsContext;

extern int g_current_map_index[] __attribute__((sda));
extern float g_engine_flame_velocity_l00[4] __attribute__((sda));
extern TutorialSceneObjectsContext g_scene_playback_state_l00;
extern void update_equipment_pieces_pal(void *);
extern void gfx_draw_object_multi_pass(void *);

/* Sets up the scene objects each frame and draws the highlighted screen object for the current step (PAL angle, map 0x33 skips the TV screens). */
void tutorial_scene_objects_update_pal(void) {
    int i;
    anim_start_startup_animations();
    for(i=0;i<g_scene_playback_state_l00.count;i++) {
            char *context_base=(char *)&g_scene_playback_state_l00;
            Moby *obj=*(char **)(context_base+0x18C+i*4);
            if (obj && obj->oclass==0xE29) obj->flags|=0x800;
            if (obj->oclass==0xD54) update_equipment_pieces_pal(obj);
            if (obj && obj->oclass== MOBY_CLASS_TV_SCREENS && g_current_map_index[0]!=0x33 && obj->pvars) {
                math_store_angle_update_result(obj,obj->pvars+12,0x80AAAAD2,0x80396464,0.07330384f);
            }
    }
    if(g_current_map_index[0]==LEVEL_ARANOS_TUTORIAL) {
        if(g_scene_playback_state_l00.state==0) {
            if(g_scene_playback_state_l00.timer<2) part_init_effect_table(*(char **)((char *)&g_scene_playback_state_l00+0x70)+0x24000);
            vec_clear_128(g_engine_flame_velocity_l00);
            g_engine_flame_velocity_l00[0]=-3.0f;
            { struct StateObject *object=g_scene_playback_state_l00.objects[2];
              object->alpha=255;
              gfx_add_draw_callback_first(gfx_draw_object_multi_pass,object); }
        } else if(g_scene_playback_state_l00.state==2) {
            if(g_scene_playback_state_l00.timer<2) part_init_effect_table(*(char **)((char *)&g_scene_playback_state_l00+0x70)+0x24000);
            vec_clear_128(g_engine_flame_velocity_l00);
            { struct StateObject *object=g_scene_playback_state_l00.objects[1];
              object->alpha=255;
              gfx_add_draw_callback_first(gfx_draw_object_multi_pass,object); }
        }
    }
}
