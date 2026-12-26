#include "include_asm.h"

#include "common.h"
#include "pvars/falling_breakable.h"
#include "structs/moby.h"
#include "structs/vector.h"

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

/* Falling breakable (PAL): drops to the ground while idle, and after it is hit it swaps to its broken model, plays the break animation, and removes itself when the timer runs out. */
void falling_breakable_update_pal(Moby *self) {
    union { VecQuad q; float f[4]; } oldpos, delta;
    FallingBreakableVars *data = self->pvars;
    float ground;
    unsigned char index;
    oldpos.q = *(VecQuad *)self->position;
    switch (self->state) {
    case 0:
        if (data->respawn_group != -1) {
            ground = coll_probe_ground_height_below(self->position, 0, 0.5f);
            data->hit_moby = g_aim_hit_result;
            if (ground < self->position[2]) {
                data->fall_speed += g_falling_breakable_rate * 0.00040000002f;
                self->position[2] -= data->fall_speed;
            } else {
                data->fall_speed = 0;
                self->position[2] = ground;
            }
        }
        break;
    case 1:
        if (self->seq == 1 && (self->anim_flags & MOBY_ANIM_ENDED)) {
            self->oclass = 0x921;
            index = g_breakable_model_index[0];
            self->class_slot = index;
            self->pclass = g_breakable_model_table[self->class_slot];
            self->collision = self->pclass->collision;
            anim_start_immediate(self, 0, 0);
            self->state = 2;
            if (data->respawn_group != -1) data->respawn_delay = 500;
        }
        break;
    case 2:
        if (data->respawn_group != -1 && fast_dec_word_timer(&data->respawn_delay)) {
            DeleteMoby(self);
            return;
        }
        break;
    }
    FastVecSub(&delta, self->position, &oldpos);
    mat_combine_and_store(&data->ride, &delta, self->rot, self->rot);
}
