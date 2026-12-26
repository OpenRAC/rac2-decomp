#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void func_PAL_002A0F68(char *);
extern void set_moby_color(char *, int, int, int);
extern int moby_spawn_linked(char *, int, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern void moby_set_state(void *, int, int);

/* Sets up an enemy when it appears: clears its lock, picks its look (active or resting) and starts
   its animation (PAL: 50 Hz speed limits). */
void enemy_init_state_pal(Moby *object, int mode, int active) {
    char *state = object->pvars;
    unsigned short flags;
    char *definition;
    int cache;

    *(short *)(state + 0x282) = 0;
    *(short *)(state + 0x88) = 0;
    *(float *)(state + 0x20) = *(short *)(state + 0x24);
    *(short *)(state + 0x286) = active;
    moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f,
                  0.010053098f, 0.25132746f);
    flags = object->flags;
    definition = object->pclass;
    cache = *(int *)(definition + 0x10);
    object->flags = (flags | 0x1000) & 0xFFB9;
    object->collision = cache;
    object->unk_7F = 0;
    if (*(short *)(state + 0x286) != 0) {
        moby_set_state(object, 7, 3);
        object->flags |= 0x100;
        anim_start_blended_pal(object, 1, 0, 0);
        func_PAL_002A0F68(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(object, 3, 0);
        object->in_view = 1;
        object->flags &= 0xFEFE;
    }
    *(unsigned char *)(state + 0x2E) = 1;
    *(short *)(state + 0x284) = mode;
    *(unsigned char *)(state + 0x6A) = 0;
    if (*(short *)(state + 0x50) != 0) {
        *(short *)(state + 0x50) = 0;
        set_moby_color(object, *(unsigned char *)(state + 0x54),
                      *(unsigned char *)(state + 0x55), *(unsigned char *)(state + 0x56));
        *(short *)(state + 0x52) = 1;
    }
}
