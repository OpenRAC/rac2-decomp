#include "structs/moby.h"
#include "vector_math.h"

/* The part of the player's numbers that this file reads. */
typedef struct {
    u8 unk_00[0x0A];
    /* 0x0A */ u8 has_double_bolts; /* (assumed) */
    /* 0x0B */ u8 has_double_bolts_2; /* the same, and it also doubles the cap on the scaled amount (assumed) */
    u8 unk_0C[0x08];
    /* 0x14 */ s32 bolts;
    u8 unk_18[0x1A];
    /* 0x32 */ u8 bolt_multiplier; /* 0: none (assumed) */
} PlayerStats;

/* The flags of part_spawn_bolt_pickups. */
#define BOLTS_LIMIT_COUNT 8 /* at most max_count pickups; the player gets the rest at once */
#define BOLTS_KEEP_AMOUNT 32 /* do not scale the amount by how fast the player earns */

#define NO_DROP_INDEX 255
#define PER_FRAME 0.01666666753590107f /* 1 / 60: the speeds are in units a second */
#define GRAVITY (-0.001500000013038516f)

extern int g_current_map_index __attribute__((sda));
/* KEPT: the sections decide how retail reaches these. */
extern u8 g_overlay_bolt_limit_flags[] __attribute__((section(".sdata"))); /* the top bit: scale the amount */
extern char g_overlay_bolt_target_rate[]; /* its address is the bolts a minute that the player should earn */
extern int g_overlay_bolt_limit_enabled;
extern PlayerStats g_player_stats __attribute__((section(".sdata")));
extern int g_level_idle_frame_counts[]; /* the frames spent in each level (assumed) */
extern int g_level_bolt_scores[]; /* the bolts earned in each level */
extern char *g_overlay_path_table[];
extern char g_overlay_str_bolt_rate_very_low[];
extern char g_overlay_str_bolt_rate_low[];
extern char g_overlay_str_bolt_rate_high[];
extern char g_overlay_str_bolt_count_negative[];
extern void STUB_printf(char *format, ...);
extern double __extendsfdf2(float value);
extern int math_solve_quadratic(float *near_root, float *far_root, float a, float b, float c);
extern int SegmentCrossPolyline(int path, void *from, void *to, void *hit);
extern void *moby_spawn_bolt_pickup(void *moby, void *position, void *velocity, int flags, int amount,
                                    int is_scaled);

/* Throws bolts worth a random amount from low to high out of a moby, in as few pickups as possible. The amount grows
   when the player has earned too few bolts a minute in this level, and shrinks when it was too many. With a path (not
   negative), the pickups stay on this side of it. */
void part_spawn_bolt_pickups(Moby *moby, int low, int high, int flags, int path, int max_count, float height)
{
    float offset[4], position[4], velocity[4], half[4], end[4], hit[4], correction[4];
    float near_time, far_time;
    int ones, fives, twenties, fifties, hundreds, fivehundreds, thousands;
    int value, remaining, is_scaled, quotient;
    float angle, x, y, duration;

    vec_clear_128(offset);
    ones = 0;
    fives = 0;
    twenties = 0;
    fifties = 0;
    hundreds = 0;
    fivehundreds = 0;
    thousands = 0;
    if (!(flags & BOLTS_KEEP_AMOUNT) && (moby->unk_B0[0] != NO_DROP_INDEX)
        && ((unsigned int)((u16)moby->oclass - 500) >= 41) /* not moby classes 500 to 540 */) {
        unsigned int index = moby->unk_B0[0];
        u8 *table = g_overlay_bolt_limit_flags;

        g_overlay_bolt_limit_enabled = table[index] >> 7;
    }
    {
        int allowed = ((flags >> 5) ^ 1) & 1; /* not BOLTS_KEEP_AMOUNT */

        is_scaled = 0;
        if (g_overlay_bolt_limit_enabled) {
            is_scaled = allowed;
        }
    }
    if (!flags || (!low && !high)) {
        return;
    }
    if (low <= 0) {
        low = 1;
    }
    value = math_random_int_below(high - low + 1) + low;
    if (g_player_stats.has_double_bolts || g_player_stats.has_double_bolts_2) {
        value *= 2;
    }
    if ((value < 500) && is_scaled && g_level_idle_frame_counts[g_current_map_index]) {
        /* Bolts a minute: 3600 frames. */
        int rate = g_level_bolt_scores[g_current_map_index] * 3600 / g_level_idle_frame_counts[g_current_map_index];

        if (g_player_stats.has_double_bolts || g_player_stats.has_double_bolts_2) {
            rate /= 2;
        }
#define TARGET ((int)g_overlay_bolt_target_rate)
        if (rate < TARGET / 2) {
            if (rate <= TARGET * 3 / 10) {
                STUB_printf(g_overlay_str_bolt_rate_very_low);
                value *= 5;
            } else {
                STUB_printf(g_overlay_str_bolt_rate_low, (TARGET * 19 / 30 - rate) / (TARGET / 15));
                value = value * (TARGET * 19 / 30 - rate) / (TARGET / 15);
            }
            if (g_player_stats.has_double_bolts_2) {
                if (value > TARGET * 10 / 3) {
                    value = TARGET * 10 / 3;
                }
            } else if (value > TARGET * 5 / 3) {
                value = TARGET * 5 / 3;
            }
        } else if (TARGET < rate) {
            if (TARGET * 7 / 6 < rate) {
                STUB_printf(g_overlay_str_bolt_rate_high, 0x3FB99999A0000000L /* the double 0.1 */);
                value /= 10;
            } else {
                STUB_printf(g_overlay_str_bolt_rate_high,
                            __extendsfdf2(IntToFloat((TARGET * 6 / 5 - rate) / (TARGET * 4 / 15))));
                value = value * (TARGET * 6 / 5 - rate) / (TARGET * 4 / 15);
            }
            if (value <= 0) {
                value = 1;
            }
        }
#undef TARGET
    }
    remaining = value;
    if (flags & BOLTS_LIMIT_COUNT) {
        int count = max_count;

        /* KEPT: the two forms do the same, but retail compiles them differently. */
#define TAKE(n, worth)            \
    quotient = remaining / worth; \
    n = quotient;                 \
    if (n > count) {              \
        n = count;                \
    }                             \
    count -= n;                   \
    remaining -= n * worth
#define TAKE_MIN(n, worth)            \
    {                                 \
        int taken = count;            \
        quotient = remaining / worth; \
        if (quotient <= count) {      \
            taken = quotient;         \
        }                             \
        n = taken;                    \
    }                                 \
    count -= n;                       \
    remaining -= n * worth
        TAKE(thousands, 1000);
        if (count > 0) {
            TAKE_MIN(fivehundreds, 500);
            if (count > 0) {
                TAKE_MIN(hundreds, 100);
                if (count > 0) {
                    TAKE_MIN(fifties, 50);
                    if (count > 0) {
                        TAKE_MIN(twenties, 20);
                        if (count > 0) {
                            TAKE(fives, 5);
                            if (count > 0) {
                                /* BUG: these are not taken off what remains, so the player also gets them at once. */
                                ones = remaining;
                                if (ones > count) {
                                    ones = count;
                                }
                            }
                        }
                    }
                }
            }
        }
#undef TAKE
#undef TAKE_MIN
        if (g_player_stats.bolt_multiplier) {
            remaining /= g_player_stats.bolt_multiplier;
        }
        g_player_stats.bolts += remaining;
    } else {
#define SPLIT(n, worth)               \
    if (remaining >= worth) {         \
        quotient = remaining / worth; \
        n = quotient;                 \
        remaining -= n * worth;       \
    }
        SPLIT(thousands, 1000);
        SPLIT(fivehundreds, 500);
        SPLIT(hundreds, 100);
        SPLIT(fifties, 50);
        SPLIT(twenties, 20);
        SPLIT(fives, 5);
#undef SPLIT
        ones = remaining;
        if ((thousands < 0) || (fivehundreds < 0) || (hundreds < 0) || (fifties < 0) || (twenties < 0) || (fives < 0)
            || (ones < 0)) {
            STUB_printf(g_overlay_str_bolt_count_negative);
            thousands = thousands < 0 ? 0 : thousands;
            fivehundreds = fivehundreds < 0 ? 0 : fivehundreds;
            hundreds = hundreds < 0 ? 0 : hundreds;
            fifties = fifties < 0 ? 0 : fifties;
            twenties = twenties < 0 ? 0 : twenties;
            fives = fives < 0 ? 0 : fives;
            ones = ones < 0 ? 0 : ones;
        }
    }
    while (ones || fives || twenties || fifties || hundreds || fivehundreds || thousands) {
        /* The middle of the bounding sphere, which is in units of 1 / 1024. */
        FastVecScale(position, moby->bsphere, 0.0009765625f);
        angle = math_random_angle();
        x = math_fast_sin_or_cos_a(angle) * PER_FRAME * math_random_float_range(0, 3);
        velocity[0] = x;
        y = math_fast_sin_or_cos_b(angle) * PER_FRAME * math_random_float_range(0, 3);
        velocity[1] = y;
        velocity[2] = 0;
        velocity[2] = math_random_float_range(3.7f, 6) * PER_FRAME;
        half[0] = velocity[0];
        half[1] = velocity[1];
        half[2] = 0;
        vec_scale_to_length(half, half, 0.5f);
        FastVecAdd(position, position, half);
        position[2] += height;
        if (path >= 0) {
            /* How long it flies, at most 120 frames, until it is as low as the path. */
            duration = 120;
            if (((float)math_solve_quadratic(&near_time, &far_time, GRAVITY, velocity[2] - GRAVITY,
                                             position[2] - *(float *)(g_overlay_path_table[path] + 0x18)) >= 1)
                && (near_time > 0) && (near_time < duration)) {
                duration = near_time;
            }
            FastVecScale(end, velocity, duration);
            FastVecAdd(end, end, moby->position);
            /* Where it would cross the path; it lands 0.25 before that. */
            SegmentCrossPolyline(path, moby->position, end, hit);
            FastVecSub(end, hit, position);
            end[2] = 0;
            vec_scale_to_length(correction, end, 0.25f);
            FastVecSub(end, end, correction);
            FastVecScale(end, end, 1 / duration);
            velocity[0] = end[0];
            velocity[1] = end[1];
        }
        FastVecAdd(velocity, velocity, offset);
        if (thousands) {
            moby_spawn_bolt_pickup(moby, position, velocity, flags, 1000, is_scaled);
            thousands--;
        } else if (fivehundreds) {
            moby_spawn_bolt_pickup(moby, position, velocity, flags, 500, is_scaled);
            fivehundreds--;
        } else if (hundreds) {
            moby_spawn_bolt_pickup(moby, position, velocity, flags, 100, is_scaled);
            hundreds--;
        } else if (fifties) {
            moby_spawn_bolt_pickup(moby, position, velocity, flags, 50, is_scaled);
            fifties--;
        } else if (twenties) {
            moby_spawn_bolt_pickup(moby, position, velocity, flags, 20, is_scaled);
            twenties--;
        } else if (fives) {
            moby_spawn_bolt_pickup(moby, position, velocity, flags, 5, is_scaled);
            fives--;
        } else {
            moby_spawn_bolt_pickup(moby, position, velocity, flags, 1, is_scaled);
            ones--;
        }
    }
}
