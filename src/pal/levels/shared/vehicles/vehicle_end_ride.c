#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VehicleEndVars {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ u32 unk_74;
    /* 0x78 */ u8 pad_78[0x10];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 unk_8A;
    /* 0x8B */ u8 pad_8B[0x10D];
    /* 0x198 */ void *request_key;
    /* 0x19C */ u8 pad_19C[0x4];
    /* 0x1A0 */ void *request;
} VehicleEndVars;

typedef int TI128 __attribute__((mode(TI)));
typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef union L08Scratch {
    TI128 ti;
    struct {
        u8 pad[8];
        f32 scale;
        u8 pad2[4];
    } s;
} L08Scratch;
extern float g_hero_l08_matrix[];
extern Vec g_collision_l08_hit_point;
extern void script_queue_keyed_request(void *, void *);
extern int level_set_game_state_pair_pal(int, int, unsigned int);
extern void ref_L08_0041EA88_00(void *, int);
extern void DeleteMoby(void *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern int CollLine(void *, void *, int, void *, int);
extern int coll_test_point(void *, int, void *, float);

/* Ends the hero's ride on a vehicle: frees the vehicle's effects, resets the hero's state and places the hero on the ground in front of the vehicle. */
void vehicle_end_ride_pal(Moby *vehicle)
{
    VehicleEndVars *vars;
    Hero *hero;
    L08Scratch spot;

    vars = vehicle->pvars;
    script_queue_keyed_request(vars->request_key, vars->request);
    level_set_game_state_pair_pal(0, 0, 1);
    hero = &g_hero;
    hero->hide_hero = 0;
    ref_L08_0041EA88_00(0, 1);
    hero->motion.platform_delta[2] = 0.20000002f;
    hero->ship_class = -1;
    *(s32 *)&hero->ship_moby = 0;
    if (vars->unk_74 != 0)
        DeleteMoby((void *)vars->unk_74);
    vars->unk_74 = 0;
    vars->unk_88 = 0;
    vars->unk_8A = 0;
    qcopy(&spot, g_hero_l08_matrix);
    spot.s.scale = 0.0f;
    vec_scale_to_length((char *)&spot, (char *)&spot, 2.5f);
    spot.s.scale = 0.7f;
    FastVecAdd((char *)&spot, (char *)vehicle->position, (char *)&spot);
    vehicle->collision = 0;
    if (CollLine(hero->motion.pos, (char *)&spot, 2, (void *)(u32)hero->moby, 0) != 0) {
        qcopy(&spot, &g_collision_l08_hit_point);
        if (coll_test_point((char *)&spot, 2, (void *)(u32)hero->moby, 0.4f) != 0) {
            qcopy(&spot, &g_collision_l08_hit_point);
        }
    }
    qcopy(g_hero.motion.pos, &spot);
    vehicle->collision = vehicle->pclass->collision;
    g_hero.moby->ray_collision = 0;
}

