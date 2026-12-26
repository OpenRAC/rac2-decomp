#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern float g_falling_breakable_rate __attribute__((sda));
extern int g_aim_hit_result NOT_SDA;
extern unsigned char g_breakable_model_index[];
extern char *g_breakable_model_table[];
extern float coll_probe_ground_height_below(void *, int, float);
extern void anim_start_immediate(void *, int, int);
extern int fast_dec_word_timer(void *);
extern void DeleteMoby(void *);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
typedef unsigned int StateQuad __attribute__((mode(TI)));

/* Falling breakable (PAL): drops to the ground while idle, and after it is hit it swaps to its broken model, plays the break animation, and removes itself when the timer runs out. */
void falling_breakable_update_pal(Moby *self) {
    union { StateQuad q; float f[4]; } oldpos, delta;
    char *data = self->pvars;
    float ground;
    unsigned char index;
    oldpos.q = *(StateQuad *)self->position;
    switch (self->state) {
    case 0:
        if (*(int *)(data + 0x90) != -1) {
            ground = coll_probe_ground_height_below(self->position, 0, 0.5f);
            *(int *)(data + 0x9C) = g_aim_hit_result;
            if (ground < self->position[2]) {
                *(float *)(data + 0x98) += g_falling_breakable_rate * 0.00040000002f;
                self->position[2] -= *(float *)(data + 0x98);
            } else {
                *(int *)(data + 0x98) = 0;
                self->position[2] = ground;
            }
        }
        break;
    case 1:
        if (self->seq == 1 && (self->anim_flags & 2)) {
            self->oclass = 0x921;
            index = g_breakable_model_index[0];
            self->class_slot = index;
            self->pclass = g_breakable_model_table[self->class_slot];
            self->collision = *(int *)(self->pclass + 0x10);
            anim_start_immediate(self, 0, 0);
            self->state = 2;
            if (*(int *)(data + 0x90) != -1) *(int *)(data + 0x94) = 500;
        }
        break;
    case 2:
        if (*(int *)(data + 0x90) != -1 && fast_dec_word_timer(data + 0x94)) {
            DeleteMoby(self);
            return;
        }
        break;
    }
    FastVecSub(&delta, self->position, &oldpos);
    mat_combine_and_store(data + 0x50, &delta, self->rot, self->rot);
}
