#include "names.h"
/* func_PAL_L11_003E0D58, the PAL copy of func_L11_003DCEB0: the same C, where 0x79 becomes 0x65;
   func_002ABBB8 becomes func_PAL_002AC718. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HoverbikeBombVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} HoverbikeBombVars;

extern f32 g_bomb_fall_rate __attribute__((sda));
extern f32 g_bomb_velocity_scale __attribute__((sda));
extern f32 g_bomb_explosion_size __attribute__((sda));
extern u8 g_aim_position[];
extern u8 g_identity_l11_matrix[] __attribute__((sda));
extern s32 CollLine(void *, void *, s32, void *, s32);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern int PlayMobySound(s32, s32, u8 *);
extern void DeleteMoby(u8 *);
extern void *moby_get_hit(void *, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void moby_set_state(void *, int, int);

/* Update of a hoverbike bomb: it falls until it hits the ground, waits, and explodes on a hit or
   after 0x65 frames. */
void hoverbike_bomb_update_pal(Moby *moby) {
    u8 vec[16] __attribute__((aligned(16)));
    HoverbikeBombVars *vars = moby->pvars;
    s32 flag = 0;
    u8 state = moby->state;

    switch (state) {
    case 0:
        FastVecAdd(vec, moby->position, vars);
        vars->unk_08 = vars->unk_08 - vars->unk_0C;
        if (CollLine(moby->position, vec, 2, 0, 0) != 0) {
            qcopy(moby->position, g_aim_position);
            moby->position[2] = moby->position[2] + g_bomb_fall_rate * g_bomb_velocity_scale;
            moby_set_state(moby, 1, -1);
        } else {
            qcopy(moby->position, vec);
        }
        break;
    case 1:
        moby->state_time += 1;
        if (moby->state_time >= 0x65) flag = state;
        break;
    }
    if (moby_get_hit(moby, -1, 0) != 0 || flag != 0) {
        SpawnExplosionEffects_pal(moby, g_identity_l11_matrix, moby->position, g_bomb_explosion_size, 1.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x810001);
        PlayMobySound(0, 0, moby);
        DeleteMoby(moby);
    }
}
