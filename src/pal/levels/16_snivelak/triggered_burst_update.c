#include "common.h"
#include "structs/moby.h"

extern void moby_set_state(char *, s32, s32);
extern void *moby_get_hit(char *, u32, s32);
extern char g_particle_template[] __attribute__((sda));
extern void part_spawn_masked_debris_pal(f32, f32, f32, f32, char *, s32, char *, s32);
extern int PlayMobySound(s32, s32, char *);
extern void part_spawn_scaled_bolts_pal(char *, s32, f32);
extern void vec_local_offset_to_world(char *, char *, f32, f32, f32);
extern void matrix_mul_vec3(char *, char *, char *);
extern void part_l01_spawn_spark_burst_pal(f32, f32, f32, char *, char *, s32, u32, s32);
extern void DeleteMoby(char *);
typedef int effect_quad __attribute__((mode(TI)));

/* Waits for activation, emits a burst and removes the spent object. */
void triggered_l16_burst_update_pal(Moby *self) {
    char direction[16];
    char position[16];
    switch (self->state) {
    case 0:
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (moby_get_hit(self, 0x04010000, 0))
            moby_set_state(self, 2, -1);
        self->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_spawn_masked_debris_pal(1.0f, 3.0f, 3.0f, 7.0f, self, 0x5F, g_particle_template, 255);
        PlayMobySound(0, 0, self);
        part_spawn_scaled_bolts_pal(self, 1, 0.0f);
        *(effect_quad *)direction = 0;
        *(f32 *)(direction + 8) = 0.060000002f;
        vec_local_offset_to_world(self, position, 0.0f, 0.0f, self->scale * 20.0f);
        matrix_mul_vec3(direction, direction, self->rot_rows);
        part_l01_spawn_spark_burst_pal(0.008f, 1.0f, 1.03f, position, direction, 10, 0x3F7FFF3F, 0);
        DeleteMoby(self);
        break;
    }
}
