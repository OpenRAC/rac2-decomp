#include "structs/moby.h"
#include "vector_math.h"

#define PART_COUNT 15

typedef struct {
    u8 thresholds[16]; /* a part breaks off below this health, 255 is full; 0: never */
    f32 previous_health;
} DamageThresholds;

typedef struct {
    f32 current;
    s16 maximum;
} DamageHealth;

extern void moby_get_anim_entry_count(Moby *moby, int *part_flags, int *other_flags);
extern Moby *cam_moby_create(Moby *moby, int, int oclass, int part, void *position, void *rotation, void *velocity,
                             int, float, float);
extern int snd_play_from_global_bank(int sound, int, int);
extern struct {
    char pad[0x158];
    float angle;
} g_active_camera __attribute__((nosda));
extern float g_debris_param __attribute__((sda));
extern void moby_fade_out_update(Moby *moby);

/* Breaks parts off a moby when its health falls below their thresholds. They fly off to the side of the view. Returns 1
   if any came off. */
int part_spawn_damage_debris(Moby *moby, DamageThresholds *damage, DamageHealth *health)
{
    float velocity[4];
    int part_flags, unused_flags;
    int any_broke = 0;
    float health_left, throw_angle, throw_speed;
    Moby *debris;

    /* The first time, or after it was dead: put the parts on that have not broken off yet. */
    if ((damage->previous_health == 0.0f) && (health->current != 0.0f)) {
        int i;
        u8 health_fraction;

        moby_get_anim_entry_count(moby, &part_flags, &unused_flags);
        health_left = health->current;
        if (health_left < 0.0f) {
            health_left = 0.0f;
        }
        health_fraction = FloatToInt(health_left / health->maximum * 255.0f);
        for (i = 0; i < PART_COUNT; i++) {
            int part_bit = 1 << i;

            if ((part_bit & part_flags) && damage->thresholds[i] && (damage->thresholds[i] < health_fraction)) {
                moby->parts_left |= part_bit;
            }
        }
    }
    if (health->current < damage->previous_health) {
        int part_bit, i;
        u8 health_fraction;

        health_left = health->current;
        if (health_left < 0.0f) {
            health_left = 0.0f;
        }
        part_bit = 1;
        /* KEPT: on two lines, for the line label that -g puts between them. */
        health_fraction = FloatToInt(
            health_left / health->maximum * 255.0f);
        for (i = 0; i < PART_COUNT; i++, part_bit <<= 1) {
            if ((moby->parts_left & part_bit) && (health_fraction < damage->thresholds[i])) {
                throw_angle = FastAddRotations(math_random_signed_float_range(90.0f, 120.0f)
                                               * 0.017453294f /* to radians */,
                                               g_active_camera.angle);
                throw_speed = math_random_float_range(2.0f, 4.0f) * 0.016666668f /* 1 / 60 */;
                velocity[0] = math_fast_sin_or_cos_a(throw_angle) * throw_speed;
                velocity[1] = math_fast_sin_or_cos_b(throw_angle) * throw_speed;
                velocity[2] = 0;
                velocity[2] = math_random_float_range(5.0f, 8.0f) * 0.016666668f;
                debris = cam_moby_create(moby, 1, moby->oclass, i, moby->position, moby->rot, velocity, 255,
                                         g_debris_param, 15.0f);
                if (debris) {
                    debris->update = moby_fade_out_update;
                }
                moby->parts_left &= ~part_bit;
                if (!any_broke) {
                    snd_play_from_global_bank(7, 0, 0);
                }
                any_broke = 1;
            }
        }
    }
    damage->previous_health = health->current;
    return any_broke;
}
