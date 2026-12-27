#include "common.h"
#include "units.h"
#include "moby_classes.h"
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

/* tutorial_scene_objects_update_us2, the USA v2.00 copy of tutorial_scene_objects_update: the same C, where the 4000 objects' call also tests g_current_map_index[0] != 0x33. */
extern int g_current_map_index[] __attribute__((sda));
extern float g_engine_flame_velocity_l00[4] __attribute__((sda));
extern TutorialSceneObjectsContext g_scene_playback_state_l00;
extern void UpdateEquipmentPieces_us2(void *);
extern void gfx_draw_object_multi_pass(void *);

/* Sets up the tutorial scene objects each frame: flags a few object classes, turns the class 4000 objects, and draws the scene objects on map 0. */
void tutorial_scene_objects_update_us2(void) {
    int i;
    anim_start_startup_animations();
    for(i=0;i<g_scene_playback_state_l00.count;i++) {
            int offset=i*4+0x18C;
            Moby *obj=*(char **)((char *)&g_scene_playback_state_l00+offset);
            if (obj && obj->oclass==0xE29) obj->flags|=0x800;
            if (obj->oclass==0xD54) UpdateEquipmentPieces_us2(obj);
            if (obj && obj->oclass==MOBY_CLASS_TV_SCREENS && g_current_map_index[0]!=0x33 && obj->pvars) {
                math_store_angle_update_result(obj,obj->pvars+12,0x80AAAAD2,0x80396464,PER_SEC(DEG(210)));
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
