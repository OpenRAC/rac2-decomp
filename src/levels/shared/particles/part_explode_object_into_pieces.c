#include "structs/moby.h"
#include "vector_math.h"

/* What moves with the pieces. */
#define EXPLODE_NO_BOLTS 1
#define EXPLODE_X_BOTH_WAYS 2 /* the speed is also made negative, at random */
#define EXPLODE_Y_BOTH_WAYS 4
#define EXPLODE_WORLD_SPEED 8 /* the speed is not turned with the moby */
#define EXPLODE_9_BOLTS 16
#define EXPLODE_2_BOLTS 32

#define PER_SECOND 0.016666668f /* 1 / 60 */

/* The speed of the pieces, in units per second. */
typedef struct {
    f32 low[4];
    f32 high[4];
} SpeedRange;

extern int g_last_explode_frame __attribute__((sda));
extern int g_frame_l00_counter;
extern int g_explode_piece_counter;
/* g_explode_piece_counter. KEPT: retail writes it through $gp but reads it by its full address. */
extern int ref_L00_0032A258_00 __attribute__((sda));
extern char g_str_explode_debug[];
extern void part_spawn_scaled_bolts(Moby *moby, int count, float);
extern void moby_get_anim_entry_count(Moby *moby, int *part_flags, int *part_count);
extern int PlayMobySound(int sound, int, Moby *moby);
/* A moby that flies and fades out; spin is in degrees per second, what life counts in is not known. */
extern Moby *cam_moby_create(Moby *moby, int kind, int oclass, int part, void *position, void *rotation, void *velocity,
                             int alpha, float spin, float life);
extern void STUB_printf(void *format);

/* Breaks a moby into its parts, which fly off with a random speed, and drops bolts. Each part in kind_mask is made as
   the second kind, parts not in part_mask and skip_part are left out, and update (may be 0) runs the pieces. */
void part_explode_object_into_pieces(Moby *moby, SpeedRange *speed, float *spin_range, float *life_range, int kind_mask,
                                     int sound, int skip_part, int flags, int part_mask, u8 alpha,
                                     void (*update)(Moby *moby))
{
    float velocity[4], life, spin;
    int part_flags, part_count, i;
    Moby *piece;

    if (g_last_explode_frame != g_frame_l00_counter) {
        g_last_explode_frame = g_frame_l00_counter;
        g_explode_piece_counter = 0;
    }
    ref_L00_0032A258_00 = g_explode_piece_counter + 1;
    if (!moby) {
        return;
    }
    *(s16 *)&moby->parts_left = 0;
    moby->collision = 0;
    /* KEPT: `!(flags & EXPLODE_NO_BOLTS)` compiles to another branch. */
    if ((flags ^ EXPLODE_NO_BOLTS) & EXPLODE_NO_BOLTS) {
        part_spawn_scaled_bolts(moby, 1, 0.0f);
    }
    if (flags & EXPLODE_9_BOLTS) {
        part_spawn_scaled_bolts(moby, 9, 0.0f);
    } else if (flags & EXPLODE_2_BOLTS) {
        part_spawn_scaled_bolts(moby, 2, 0.0f);
    }
    moby_get_anim_entry_count(moby, &part_flags, &part_count);
    if (sound != -1) {
        PlayMobySound(sound, 0, moby);
    }
    for (i = 0; i < part_count; ++i) {
        if ((skip_part == i) || (((part_mask >> i) ^ 1) & 1)) {
            continue;
        }
        life = math_random_float_range(life_range[0], life_range[1]);
        spin = math_random_float_range(spin_range[0], spin_range[1]);
        if (flags & EXPLODE_X_BOTH_WAYS) {
            velocity[0] = math_random_signed_float_range(speed->low[0], speed->high[0]) * PER_SECOND;
        } else {
            velocity[0] = math_random_float_range(speed->low[0], speed->high[0]) * PER_SECOND;
        }
        if (flags & EXPLODE_Y_BOTH_WAYS) {
            velocity[1] = math_random_signed_float_range(speed->low[1], speed->high[1]) * PER_SECOND;
        } else {
            velocity[1] = math_random_float_range(speed->low[1], speed->high[1]) * PER_SECOND;
        }
        velocity[2] = math_random_float_range(speed->low[2], speed->high[2]) * PER_SECOND;
        if (!(flags & EXPLODE_WORLD_SPEED)) {
            matrix_mul_vec3(velocity, velocity, moby->rot_rows);
        }
        if ((kind_mask >> i) & 1) {
            piece = cam_moby_create(moby, 2, moby->oclass, i, moby->position, moby->rot, velocity, alpha, spin,
                                    life);
        } else {
            piece = cam_moby_create(moby, 1, moby->oclass, i, moby->position, moby->rot, velocity, alpha, spin,
                                    life);
        }
        if (piece) {
            if (update) {
                piece->update = update;
            }
        } else {
            STUB_printf(g_str_explode_debug);
        }
    }
}
