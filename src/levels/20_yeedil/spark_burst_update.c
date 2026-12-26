#include "common.h"
#include "pvars/yeedil_particle_emitter.h"
#include "structs/moby.h"

typedef struct YeedilEffectState {
    char pad00[0x30];
    int mode;
    int frame;
    char pad38[0x154];
    char *first;
    int unused190;
    char *second;
} YeedilEffectState;
extern YeedilEffectState g_yeedil_state_prefix;
extern int g_hero_vehicle_mode[] __attribute__((sda));
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int,
                         int, int, int, int, float, float);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(void *, float, float, float);
extern int math_random_int_below(int);
extern void part_spawn_white_flash(void *, void *, int, float);


extern float coll_probe_ground_height_below(void *, int, float);

extern void euler_rotation_basis(void *, void *);

/* Updates a spark-spraying effect (moby class 3882) during a Yeedil scene. At a set moment it fires a burst, then it keeps
 * shooting sparks from a scene object while the scene runs. */
void spark_l20_burst_update(Moby *object)
{
    float position[4], velocity[4];
    float speed, heading, tilt;
    YeedilEffectState *state;

    switch (object->state) {
    case 0:
        object->update_dist = 0xFF;
        object->state = 1;
        break;
    case 1:
        if (g_hero_vehicle_mode[0] != 2)
            break;
        state = &g_yeedil_state_prefix;
        if (state->mode != 7)
            break;
        if (state->frame == 157)
            SpawnExplosion(state->second + 0x10, 1, 40, 20, 30, 40, 50, 1,
                          1, 1, 0, 0, 1.5f, 20.0f);
        if ((unsigned int)(state->frame - 171) < 149) {
            moby_transform_joint_to_world(state->first, 0, position);
            position[2] += 0.03f;
            speed = math_random_float_range(0.028333336114883423f, 0.05000000447034836f);
            heading = math_random_angle();
            tilt = math_random_float_range(0.523598849773407f, 2.6179940700531006f);
            vec_build_spherical_offset(velocity, speed, heading, tilt);
            if (math_random_int_below(2))
                part_spawn_white_flash(position, velocity, 0, math_random_float_range(1470.0f, 7350.0f));
        }
        break;
    }
}

/* func_L20_002DEBE0 is defined in L20_002DEBE0-g8.c (it reaches data through $gp). */

/* func_L20_00310E38 is defined in L20_002DEBE0-g8.c (it reaches data through $gp). */

extern unsigned char g_class_index_table[];

extern void *g_class_info_table[];

extern void update_moby_animation_state(void *);

extern void func_002A0F48(void *);

/* Turns a moby into another class: copies the new class settings (animation, size, collision) from the class tables. */
void moby_change_class_from_tables(Moby *moby, int class_id)
{
    unsigned char *type_data;
    unsigned char *type_data2;
    unsigned char *type_data3;
    int extra_value;

    moby->oclass = (short)class_id;
    moby->class_slot = g_class_index_table[(short)class_id];
    moby->pclass = g_class_info_table[moby->class_slot];
    update_moby_animation_state(moby);
    type_data = (unsigned char *)moby->pclass;
    moby->lod_dist = type_data[0xE];
    moby->scale = *(float *)(type_data + 0x24);
    moby->collision = *(int *)(type_data + 0x10);
    moby->bounds_frame = 0xFF;
    if (type_data) {
        extra_value = *(int *)(type_data + 0x40);
        if (extra_value) {
            moby->flags |= 0x10;
            moby->glow_color = *(int *)(type_data + 0x40);
        }
        type_data2 = (unsigned char *)moby->pclass;
        if (type_data2[0xF]) {
            moby->shadow_range = 0x18;
            moby->flags |= 0x400;
            *(int *)&moby->height_min = 0;
            *(int *)&moby->height_max = 0;
            moby->shadow_light = 0;
        }
        type_data3 = (unsigned char *volatile)moby->pclass;
        if (type_data3[6]) {
            moby->metal_dist = 0x18;
        }
    }
    func_002A0F48(moby);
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
/* func_L20_0036AE68 is defined in L20_0036AE68-g8.c (it reads its list through $gp). */

extern void level_clear_first_table_entry(void);

extern int request_begin_slot(int a, int b, int c, int d, int e);

extern int g_cutscene_table[];

extern int g_cutscene_l20_started_flag __attribute__((sda));

extern int g_cutscene_scene_word;

/* Sets up a Yeedil scene: runs the common setup, stores a scene table and starts the scene. */
void cutscene_start_scene(void)
{
    int *base;
    int *other;

    level_clear_first_table_entry();
    base = g_cutscene_table;
    other = &g_cutscene_scene_word;
    *(int *)(base + 0x40) = (int)other;
    *(int *)(base + 0x41) = 0xB;
    g_cutscene_l20_started_flag = 1;
    request_begin_slot(3, 1, 0xB, 0, 0);
}

/* Creates the glowing effect object (moby class 4802) on an owner at a given spot and hands back the new object. */
char *glow_effect_create(void *owner, void *position, int param1, int param2)
{
    Moby *effect;
    int pos_addr;
    int zero_addr;
    Moby *owner_ref;

    effect = (char *)CreateMoby(0x12C2 /* moby class 4802 */);
    if (effect) {
        *(int *)&effect->parent = (int)owner;
        effect->update_dist = 0xFF;
        pos_addr = (int)(char *)effect + 0x10;
        qcopy((void *)pos_addr, position);
        *(int *)(owner + 0x98) = 0;
        effect->position[2] = effect->position[2] + 2.0f;
        effect->position[2] = coll_probe_ground_height_below((void *)pos_addr, 0, 0.5f);
        owner_ref = effect->parent;
        owner_ref->collision = *(int *)((int)owner_ref->pclass + 0x10);
        zero_addr = (int)(char *)effect + 0xF0;
        qzero_nc((void *)zero_addr);
        euler_rotation_basis((void *)((int)(char *)effect + 0xC0), (void *)((int)(char *)effect + 0xF0));
        {
            YeedilParticleEmitterVars *vars = effect->pvars;
            vars->unk_04 = param1;
            vars->unk_08 = param2;
        }
    }
    return effect;
}


/* func_L20_0039BB18 is defined in L20_002DEBE0-g8.c (it reaches data through $gp). */

/* func_L20_0039BEC8 is defined in L20_002DEBE0-g8.c (it reaches data through $gp). */
