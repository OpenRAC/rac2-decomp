#include "names.h"
/* Carried from rac1-decomp (src/overlays/shared/hero_mapped_animations.c,
   sync_hero_mapped_moby_animation_frames, func_L00_00232B78): the same instructions with
   rac2's offsets. Syncs the hero's second animation (+0x2494) to its main one (+0x2290):
   takes the float at +0xC24, copies the main animation's time and sequence into both
   sequence slots, then looks each slot's id up in its bank of the model. */

#include "common.h"

typedef struct {
    char pad0[0x1C];
    int ids[1];
} AnimBank;

typedef struct {
    char pad0[0x48];
    AnimBank *banks[1];
} AnimModel;

typedef struct {
    char pad0[0x24];
    AnimModel *model;
    char pad28[0x18];
    unsigned char seq[2];
    unsigned char bank[2];
    float anim_time;
    float f48;
    float f4C;
    char pad50[8];
    int id[2];
} AnimState;

extern char g_hero_state[];

/* Keeps the hero's second animating object in step with the main one: copies the float at
   hero+0xC24, the animation time and the sequence, then looks up the id of each of the two
   sequence slots. Does nothing without a second object. */
void anim_sync_second_to_main(void) {
    char *hero = g_hero_state;
    AnimState *second_moby = *(AnimState **)(hero + 0x2494);

    if (second_moby == 0) {
        return;
    }
    second_moby->f4C = *(float *)(hero + 0xC24);
    second_moby->anim_time = *(float *)(*(char **)(hero + 0x2290) + 0x44);
    second_moby->seq[0] = *(unsigned char *)(*(char **)(hero + 0x2290) + 0x41);
    second_moby->seq[1] = *(unsigned char *)(*(char **)(hero + 0x2290) + 0x41);
    second_moby->id[0] = second_moby->model->banks[second_moby->bank[0]]->ids[second_moby->seq[0]];
    second_moby->id[1] = second_moby->model->banks[second_moby->bank[1]]->ids[second_moby->seq[1]];
}
