#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct {
    float dir[4];                  
    float f10;                     
    int f14;                       
    int owner;                     
    short h1C, h1E;                
    float f20;                     
    int f24, f28;                  
} Bolt;
typedef struct {
    char pad0[0x10];
    float pos[4];                  
    char pad20[0x23 - 0x20];
    u8 b23;                        
    char pad24[0x2C - 0x24];
    float scale;                   
    u8 b30, b31;                   
    short h32;                     
    u16 h34;                       
    char pad36[0x68 - 0x36];
    Bolt *state;      
    char pad6C[0xF0 - 0x6C];
    int fF0;                       
    float fF4, fF8;                
} MobyView;
extern void *SpawnJointFollowParticle(void *, float, int, int, int);
extern void refresh_moby_spatial_bounds(void *);
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern void refresh_moby_spatial_bounds();

/* Spawns a bolt effect moby at a position flying in a direction for a number of frames, with two glowing particles following it. */
MobyView *SpawnDirectedEffectObject_pal(int owner, float *pos, float *dir, int lifetime)
{
    float pos_copy[4] __attribute__((aligned(16)));
    float dir_copy[4] __attribute__((aligned(16)));
    Moby *moby;
    Bolt *state;
    int trail_lifetime;
    float *pos_ptr = pos_copy;
    float *dir_ptr = dir_copy;

    vec_copy(pos_copy, pos);
    vec_copy(dir_copy, dir);
    moby = CreateMoby(MOBY_CLASS_TURRET_SHOT);
    if (moby) {
        state = moby->pvars;
        state->owner = owner;
        *(int *)moby->rot = 0;
        moby->scale *= 4.0f;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->rot[1] = -fast_arc_tan(vec_length_xy(dir_ptr), dir_ptr[2]);
        moby->rot[2] = fast_arc_tan(dir_copy[0], dir_ptr[1]);
        qcopy(moby->position, pos_ptr);
        qcopy(state->dir, dir_ptr);
        state->f10 = math_random_float_range(-PAL_SPEED(PER_SEC(DEG(90))), PAL_SPEED(PER_SEC(DEG(90))));
        state->f14 = 0;
        state->h1C = lifetime;
        state->h1E = lifetime;
        state->f20 = fast_vec_dist(moby->position, g_hero.motion.pos);
        state->f24 = 0;
        state->f28 = 0;
        trail_lifetime = lifetime * 5 / 4;
        moby->flags |= 0x200;
        moby->alpha = 0x40;
        SpawnJointFollowParticle(moby, 400000.0f, 0x2F7F4F4F, trail_lifetime, -1);
        SpawnJointFollowParticle(moby, 160000.0f, 0x4F7F7F7F, trail_lifetime, -1);
        refresh_moby_spatial_bounds(moby);
    }
    return (MobyView *)moby;
}
