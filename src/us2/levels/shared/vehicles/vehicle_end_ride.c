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
extern int level_set_game_state_pair_us2(int, int, unsigned int);
extern s32 ref_US2_L08_00420068_00(s32, s32);
extern void pad_clear_port_state(void);
extern void DeleteMoby(void *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern int CollLine(void *, void *, int, void *, int);
extern int coll_test_point(void *, int, void *, float);

/* func_US2_L08_00420068, the USA v2.00 copy of func_L08_0041EA88: the same C, plus the store of 10
   at 0x1E0, and the store at 0x1830 moved up with it ahead of a new call to func_002B8518.
   The ref is the player's change-action function, which returns s32 in both levels (L08 at
   func_US2_L08_002D31F8, L19 at func_US2_L19_002C4708). */
/* Ends a vehicle ride: resets the hero state and puts the hero back at a safe spot beside the vehicle (v2.00 copy). */
void vehicle_end_ride_us2(Moby *moby)
{
    VehicleEndVars *vars;
    Hero *hero;
    L08Scratch scratch;

    vars = moby->pvars;
    script_queue_keyed_request(vars->request_key, vars->request);
    level_set_game_state_pair_us2(0, 0, 1);
    hero = &g_hero;
    hero->hide_hero = 0;
    ref_US2_L08_00420068_00(0, 1);
    hero->move_lock_timer = 10;
    *(s32 *)&hero->ship_moby = 0;
    pad_clear_port_state();
    hero->motion.platform_delta[2] = 0.16666667f;
    hero->ship_class = -1;
    if (vars->unk_74 != 0)
        DeleteMoby((void *)vars->unk_74);
    vars->unk_74 = 0;
    vars->unk_88 = 0;
    vars->unk_8A = 0;
    qcopy(&scratch, g_hero_l08_matrix);
    scratch.s.scale = 0.0f;
    vec_scale_to_length((char *)&scratch, (char *)&scratch, 2.5f);
    scratch.s.scale = 0.7f;
    FastVecAdd((char *)&scratch, (char *)moby->position, (char *)&scratch);
    moby->collision = 0;
    if (CollLine(hero->motion.pos, (char *)&scratch, 2, (void *)(u32)hero->moby, 0) != 0) {
        qcopy(&scratch, &g_collision_l08_hit_point);
        if (coll_test_point((char *)&scratch, 2, (void *)(u32)hero->moby, 0.4f) != 0) {
            qcopy(&scratch, &g_collision_l08_hit_point);
        }
    }
    qcopy(g_hero.motion.pos, &scratch);
    moby->collision = moby->pclass->collision;
    g_hero.moby->ray_collision = 0;
}
