#include "names.h"
#include "moby_classes.h"
#include "structs/moby.h"
/* moby_spawn_bolt_pickup_pal, the PAL copy of moby_spawn_bolt_pickup: the same C, where rename pickup_start_fly_to_target becomes pickup_start_fly_to_target_pal. */
#include "common.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"

extern float g_bolt_pickup_scale_1 SDATA(ref_00302470_03);
extern float g_bolt_pickup_scale_5 SDATA(ref_00302470_04);
extern float g_bolt_pickup_scale_20 SDATA(ref_00302470_05);
extern float g_bolt_pickup_scale_50 SDATA(ref_00302470_06);
extern float g_bolt_pickup_scale_100 SDATA(ref_00302470_07);
extern float g_bolt_pickup_scale_500 SDATA(ref_00302470_08);
extern float g_bolt_pickup_scale_1000 SDATA(ref_00302470_09);
extern int g_bolt_pickup_light_color SDATA(ref_00302470_01);
extern Vec4 g_bolt_spawn_cull_origin __attribute__((nosda));
extern int g_player_state_shorts[] MACRO_ADDR;
extern int pickup_start_fly_to_target_pal(char *, char *, float, float);

typedef struct BoltVars {
    u8 pad00[0x20];
    Vec4 velocity, spin;
    u8 kind;
    u8 pad41[0xF];
    float angle;
    u8 pad54;
    u8 flags;
    u8 pad56[2];
    float phase;
    u8 pad5c[0xC];
    float startZ;
} BoltVars;
typedef struct BoltSpawnObject {
    u8 pad00[0x10];
    Vec4 position;
    u8 state, pad21[3];
    MobyClass *objectClass;
    u8 pad28[4];
    float scale;
    u8 updateDistance, visible;
    short drawDistance;
    unsigned short flags;
    u8 pad36[0x2d];
    u8 life;
    u8 pad64[4];
    BoltVars *vars;
    u8 pad6c[0x4c];
    struct BoltSpawnObject *parent;
    u8 padbc[4];
    Vec4 orientation[3];
    Vec4 rotation;
} BoltSpawnObject;
/* Allocate the denomination near the camera and initialize its pickup motion. */
BoltSpawnObject *moby_spawn_bolt_pickup_pal(BoltSpawnObject *source, void *position, void *velocity, u32 flags, int value, int kind)
{
    Moby *object;
    BoltSpawnObject *parent;
    BoltVars *state;
    Vec4 *orientation;
    Vec4 crossed, difference;
    u32 red, green, blue;
    float scale, spin, angle;
    if (fast_vec_dist(position,&g_bolt_spawn_cull_origin)>=64.0f) {
        g_player_state_shorts[1]+=value;
        return 0;
    }
    switch (value) {
    default:
    case 1: object=(BoltSpawnObject *)CreateMoby(MOBY_CLASS_BOLT); scale=g_bolt_pickup_scale_1; break;
    case 5: object=(BoltSpawnObject *)CreateMoby(MOBY_CLASS_BOLT_2); scale=g_bolt_pickup_scale_5; break;
    case 20: object=(BoltSpawnObject *)CreateMoby(MOBY_CLASS_BOLT_3); scale=g_bolt_pickup_scale_20; break;
    case 50: object=(BoltSpawnObject *)CreateMoby(MOBY_CLASS_BOLT_4); scale=g_bolt_pickup_scale_50; break;
    case 100: object=(BoltSpawnObject *)CreateMoby(MOBY_CLASS_BOLT_5); scale=g_bolt_pickup_scale_100; break;
    case 500: object=(BoltSpawnObject *)CreateMoby(MOBY_CLASS_BOLT_6); scale=g_bolt_pickup_scale_500; break;
    case 1000: object=(BoltSpawnObject *)CreateMoby(MOBY_CLASS_BOLT_7); scale=g_bolt_pickup_scale_1000; break;
    }
    if (object) {
    state=(BoltVars *)object->pvars;
    state->kind=(u8)kind;
    orientation=(Vec4 *)object->rot_rows[0];
    parent=source;
    if (parent) while (parent->parent) parent=parent->parent;
    object->parent=parent;
    object->metal_dist=0x14;
    object->flags|=0x100;
    object->update_dist=0x40;
    object->draw_dist=0x40;
    object->in_view=1;
    object->state=1;
    object->scale=object->pclass->scale*scale;
    euler_rotation_basis(orientation,object->rot);
    moby_set_light_color(object,g_bolt_pickup_light_color);
    get_moby_color(object,&red,&green,&blue);
    gfx_pack_render_command_fields((unsigned long long *)object,0,13,0,0);
    set_moby_color(object,red,green,blue);
    qcopy(object->position,position);
    qcopy(&state->velocity,velocity);
    if (math_random_int_below(2)) state->flags|=1;
    state->angle=math_random_angle();
    state->phase=math_random_angle();
    state->startZ=object->position[2];
    spin=math_random_float_range(0.0f,720.0f)*PAL_SPEED(DEG_PER_SEC(1));
    FastVecSub(&difference,&source->position,object->position);
    FastVecCross(&crossed,&state->velocity,&difference);
    vec_scale_to_length(&state->spin,&crossed,1.0f);
    math_build_axis_angle_quat(&state->spin,(int)(&state->spin),spin);
    if (flags&2) {
        angle=0.0f;
        if (flags&0x10) angle=math_random_float_range(-30.0f,30.0f)*DEG(1);
        pickup_start_fly_to_target_pal(object,g_hero.moby,angle,0.0f);
    }
    refresh_moby_spatial_bounds(object);
    }
    return (BoltSpawnObject *)object;
}
