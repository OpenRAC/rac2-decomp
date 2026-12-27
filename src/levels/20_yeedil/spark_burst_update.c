#include "common.h"
#include "structs/menu.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "pvars/yeedil_particle_emitter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/save.h"
#include "globals/yeedil_state_prefix.h"

extern ScenePlaybackState g_scene_playback_state_l20;
extern int g_current_game_mode_l20[] __attribute__((sda));
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);

/* Updates a spark-spraying effect (moby class 3882) during a Yeedil scene. At a set moment it fires a burst, then it keeps
 * shooting sparks from a scene object while the scene runs. */
void spark_l20_burst_update(Moby *object)
{
    float position[4], velocity[4];
    float speed, heading, tilt;

    switch (object->state) {
    case 0:
        object->update_dist = 0xFF;
        object->state = 1;
        break;
    case 1:
        if (g_current_game_mode_l20[0] != 2)
            break;
        if (g_scene_playback_state_l20.selected != 7)
            break;
        if (g_scene_playback_state_l20.frame == 157)
            SpawnExplosion(g_scene_playback_state_l20.objects[2] + 0x10, 1.5f, 1, 40, 20, 30, 40, 50, 1, 1, 1, 0, 0, 20.0f);
        if ((unsigned int)(g_scene_playback_state_l20.frame - 171) < 149) {
            moby_transform_joint_to_world(g_scene_playback_state_l20.objects[0], 0, position);
            position[2] += 0.03f;
            speed = math_random_float_range(0.028333336f, PER_SEC(3));
            heading = math_random_angle();
            tilt = math_random_float_range(DEG(30), DEG(150));
            vec_build_spherical_offset(velocity, speed, heading, tilt);
            if (math_random_int_below(2))
                part_spawn_white_flash(position, velocity, 0, math_random_float_range(1470.0f, 7350.0f));
        }
        break;
    }
}

extern unsigned char g_moby_class_slots_l20[];

extern void *g_moby_classes_l20[];

/* Turns a moby into another class: copies the new class settings (animation, size, collision) from the class tables. */
void moby_change_class_from_tables(Moby *moby, int class_id)
{
    MobyClass *type_data;
    MobyClass *type_data2;
    MobyClass *type_data3;
    int extra_value;

    moby->oclass = (short)class_id;
    moby->class_slot = g_moby_class_slots_l20[(short)class_id];
    moby->pclass = g_moby_classes_l20[moby->class_slot];
    update_moby_animation_state(moby);
    type_data = moby->pclass;
    moby->lod_dist = type_data->lod_dist;
    moby->scale = type_data->scale;
    moby->collision = type_data->collision;
    moby->bounds_frame = 0xFF;
    if (type_data) {
        extra_value = type_data->glow_color;
        if (extra_value) {
            moby->flags |= 0x10;
            moby->glow_color = type_data->glow_color;
        }
        type_data2 = moby->pclass;
        if (type_data2->has_shadow) {
            moby->shadow_range = 0x18;
            moby->flags |= 0x400;
            moby->height_min = 0;
            moby->height_max = 0;
            moby->shadow_light = 0;
        }
        type_data3 = (unsigned char *volatile)moby->pclass;
        if (type_data3->metal_part_count) {
            moby->metal_dist = 0x18;
        }
    }
    refresh_moby_spatial_bounds(moby);
}

/* Catalogue defect: the row's first two words (0x0036AE68 `sw $t3,0x40($v1)` /
   `nop`) sit after the previous function's `jr $ra` (0x0036AE5C) and are
   unreachable; the eight bytes at 0x0036AE70 (`addiu $sp,$sp,0x20` / `nop`)
   are the stub row this level's splitter cuts out of a function (74 of them
   in level 20, e.g. at 0x00308688), so the real body starts at 0x0036AE78
   and is 272 bytes: a leaf function with no frame, no saved register and
   `jr $ra` at 0x0036AF80.  It reaches data through $gp twice (0x0036AF0C
   and 0x0036AF58, both `lw $a0,-0x4800($gp)` -> 0x001AA7F0), so it belongs
   in the -G8 unit once the row is split. */

extern MenuSystem g_menu_system_l20;

extern int g_menu_panel_flag_l20 __attribute__((sda));

extern int g_page_save_at_end_l20;

/* Sets up a Yeedil scene: runs the common setup, stores a scene table and starts the scene. */
void cutscene_start_scene(void)
{
    MenuSystem *base;

    level_clear_first_table_entry();
    base = &g_menu_system_l20;
    *(int *)&base->return_page = &g_page_save_at_end_l20;
    base->return_kind = 0xB;
    g_menu_panel_flag_l20 = 1;
    game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 0xB, 0, 0);
}

/* Creates the glowing effect object (moby class 4802) on an owner at a given spot and hands back the new object. */
char *glow_effect_create(Moby *owner, void *position, int param1, int param2)
{
    Moby *effect;
    int pos_addr;
    int zero_addr;
    Moby *owner_ref;

    effect = CreateMoby(MOBY_CLASS_YEEDIL_PARTICLE_EMITTER);
    if (effect) {
        effect->parent = owner;
        effect->update_dist = 0xFF;
        pos_addr = (int)(char *)effect + 0x10;
        qcopy((void *)pos_addr, position);
        owner->collision = 0;
        effect->position[2] = effect->position[2] + 2.0f;
        effect->position[2] = coll_probe_ground_height_below((void *)pos_addr, 0, 0.5f);
        owner_ref = effect->parent;
        owner_ref->collision = owner_ref->pclass->collision;
        zero_addr = (int)(char *)effect + 0xF0;
        qzero_nc((void *)zero_addr);
        euler_rotation_basis((void *)((int)(char *)effect + 0xC0), (void *)((int)(char *)effect + 0xF0));
        {
            YeedilParticleEmitterVars *vars = effect->pvars;
            vars->burst_delay = param1;
            vars->unk_08 = param2;
        }
    }
    return effect;
}
