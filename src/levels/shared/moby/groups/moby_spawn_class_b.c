/* Spawn setup; the cached class-0xFBF moby is accessed through $gp. */
#include "common.h"

/* The parts of a moby this unit touches. */
typedef struct MobyView {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ float position[4];
    /* 0x20 */ char pad20[4];
    /* 0x24 */ char *pClass;
    /* 0x28 */ struct MobyView *pChain;
    /* 0x2C */ float scale;
    /* 0x30 */ unsigned char updateDist;
    /* 0x31 */ unsigned char drawn;
    /* 0x32 */ short drawDist;
    /* 0x34 */ char pad34[0xAA - 0x34];
    /* 0xAA */ short oClass;
    /* 0xAC */ char padAC[0xF0 - 0xAC];
    /* 0xF0 */ float rot[4];
} MobyView;

/* The moby of class 0xFBF, found once (D_L05_001B1500 in the USA release; PAL places it elsewhere). */
extern MobyView *g_feltzin_pickup_target_moby __attribute__((sda));
/* The head of the moby list. */
extern MobyView *g_moby_l05_list_head;

extern MobyView *CreateMoby(int);
extern void vec_clear_128(float *);
extern float math_random_angle(void);
extern void glow_l05_ring_init(MobyView *);

/* Spawns a moby of class 0x117D at the caller's position with a random turn, and sets up its state. */
MobyView *moby_spawn_class_b(MobyView *object)
{
    MobyView *moby;
    MobyView *m;

    moby = CreateMoby(0x117D);
    if (moby != 0) {
        moby->updateDist = 0xFF;
        moby->drawDist = 0xFF;
        moby->drawn = 1;
        qcopy(moby->position, object->position);
        vec_clear_128(moby->rot);
        moby->rot[2] = math_random_angle();
        moby->scale = moby->scale * 0.5f;
        if (g_feltzin_pickup_target_moby == 0) {
            for (m = g_moby_l05_list_head; m != 0; m = m->pChain) {
                if (m->oClass == 0xFBF)
                    g_feltzin_pickup_target_moby = m;
            }
        }
        glow_l05_ring_init(moby);
        moby->scale = *(float *)(moby->pClass + 0x24);
        return moby;
    }
    return 0;
}
