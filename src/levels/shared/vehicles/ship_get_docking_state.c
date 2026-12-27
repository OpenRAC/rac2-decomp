#include "common.h"
#include "vector_math.h"

extern char *g_docking_ship_moby[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *motion;
    /* 0x74 */ u8 pad_74[0x14];
    /* 0x88 */ u8 state;
    /* 0x89 */ u8 unk_89;
} ShipGetDockingStateShip;

/* The ship's docking state: 1 when it has come to rest on the pad, 4 when it is
   still too far out, plus 2 while the pad's beacon is lit and the ship can see it. */
int ship_get_docking_state(void)
{
    ShipGetDockingStateShip *ship = g_docking_ship_moby[0];
    char *motion = ship->motion;
    u8 state = ship->state;
    int result = 0;
    char *pad = motion + 0xE0;
    float *spin = (float *)(motion + 0x30);
    float *vel = (float *)motion;
    char *dock = motion + 0x80;
    float d;

    if (state == 2 || state == 3) {
        result = *(int *)(motion + 0xE0) == 0;
    } else if (state != 1 && vel[0] < 0.001f && vel[1] < 0.001f && vel[2] < 0.001f
               && spin[0] < 0.0001f && spin[1] < 0.0001f && spin[2] < 0.0001f) {
        d = fast_vec_dist((u8 *)ship + 0x30, dock);
        if (d < 0.01f)
            result = 1;
        else if (*(int *)(pad + 0x40) != 0 && 0.1f < d)
            result = 4;
    }
    if (*(int *)(pad + 0x40) != 0 && ship->unk_89 != 0)
        result |= 2;
    return result;
}
