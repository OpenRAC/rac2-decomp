#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/cuboid.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/particles.h"

extern void DeleteMoby(void *object);
extern TargetInfo *moby_get_target_info(struct Moby *moby);
/* yeedil_boss_explode_death_pal, the PAL copy of yeedil_boss_explode_death: the same C, where the acceleration factor
 * 1/60 becomes 0.02, the two lifetimes c and d are scaled to 50 Hz and 60 becomes 50.
 * Built with -frac2-sticky-volatile-refs: qzero_nc's volatile asm keeps the delay-slot search of
 * the math_random_float_range call in the i loop from taking the loop increment.
 * moby_queue_hit is declared with the definition's own types (src/game/particles/moby_queue_hit.c) and its
 * float argument fourth: the bank-preserving typed interleaving AGENTS.md permits (integer bank
 * a0-t0 and $f12 unchanged). With the float last both calls schedule the $f12 move into the jal slot;
 * computing the arguments into locals first changes nothing (v3767). */
#include "structs/hero.h"
#include "pvars/yeedil_boss.h"

extern unsigned short **g_instance_groups_l20 __attribute__((section(".sdata")));
extern unsigned short *g_moby_group_lists_l20[] __attribute__((nosda));
extern char *g_tie_table_l20 __attribute__((section(".sdata")));
extern Moby *g_moby_pool_start_l20 __attribute__((section(".sdata")));
extern Cuboid *g_cuboids_l20 __attribute__((section(".sdata")));
extern char *g_moby_pool_end_l20 __attribute__((section(".sdata")));
extern Vec4 g_zero_vector_l20 __attribute__((section(".sdata")));
extern int g_moby_group_count_l20 __attribute__((sda));
extern int g_yeedil_death_blast_count __attribute__((sda));
extern int g_yeedil_death_color_table[] MACRO_ADDR;
extern int g_yeedil_death_color_table_gp SDATA(D_L20_001B2210);
extern float g_yeedil_death_scales[2] __attribute__((sda));
extern int g_yeedil_death_trail_param __attribute__((sda));
extern int g_yeedil_death_range_table[] MACRO_ADDR;
extern int g_yeedil_death_range_table_gp SDATA(D_L20_001B2230);
extern float g_yeedil_death_accel_range[] MACRO_ADDR;
extern float g_yeedil_death_accel_range_gp[] SDATA(D_L20_001B2240);
extern int g_yeedil_death_trail_count __attribute__((sda));
extern float g_yeedil_death_accel_range_b[] MACRO_ADDR;
extern float g_death_height_l20 __attribute__((sda));

extern void moby_queue_hit(char *object, int kind, int bits, float strength, void *position, void *vector);
extern char *debris_spawn_piece_l20_pal(char *, char *, char *, char *);

/* Runs the big enemy death. It stops its sounds, removes nearby leftovers, damages everything in its two groups and bursts out sparks and debris. (PAL: 50 Hz timings) */
void yeedil_boss_explode_death_pal(Moby *self) {
    YeedilBossVars *s = self->pvars;
    char *self_position;
    char *other;
    float height;
    float scale;
    Vec4 pos;
    Vec4 velocity;
    Vec4 accel;
    int color_a;
    int color_b;
    int c;
    int d;
    float sample;

    PlayMobySound(17, 0, self);
    {
        unsigned short *list = g_instance_groups_l20[s->groups[s->group_index_1858]];

        if (list != 0) {
            do {
                char *info = g_tie_table_l20 + ((*list & 0x7FFF) << 5);

                if (info == 0) {
                    break;
                }
                info[0x1E] |= 4;
                list++;
                if (list == 0) {
                    break;
                }
            } while (*(short *)(list - 1) >= 0 || list == g_instance_groups_l20[s->groups[s->group_index_1858]]);
        }
    }
    s->group_index_1858++;
    self_position = self->position;
    other = g_moby_pool_start_l20;
    if (other <= g_moby_pool_end_l20 && (unsigned char)other[0x20] != 255) {
        char *bound;

        for (;;) {
            unsigned short type = *(unsigned short *)(other + 0xAA);

            if ((unsigned short)(type - 0x1233) >= 2 && (short)type != 0x1231) {
                if ((short)type != 0x1232) {
                    if ((short)type != 0x1357) {
                        bound = g_moby_pool_end_l20;
                        goto next_object;
                    }
                }
            }
            if (!(math_fabs(self->position[2] - *(float *)((u8 *)other + 0x18)) < 10.0f)) {
                bound = g_moby_pool_end_l20;
            } else {
                DeleteMoby(other);
                bound = g_moby_pool_end_l20;
            }
        next_object:
            other += 256;
            if (bound < other) {
                goto objects_done;
            }
            if ((unsigned char)other[0x20] != 255) {
                continue;
            }
            break;
        }
    }
objects_done:
    {
        unsigned short *list;
        float damage = 0.0f;

        for (list = g_moby_group_lists_l20[s->group_21C];
             (s->group_21C & 0xFF) != 0xFF && s->group_21C <= g_moby_group_count_l20 && list != 0 &&
             ((list != 0 && (short)list[-1] >= 0) || list == g_moby_group_lists_l20[s->group_21C]);
             list++) {
            Moby *member = &g_moby_pool_start_l20[*list & 0x7FFF];

            if (member == 0) {
                break;
            }
            if ((member->flags ^ 1) & 1) {
                if (damage == 0.0f) {
                    TargetInfo *info = moby_get_target_info(member);

                    if (info == 0) {
                        continue;
                    }
                    damage = (float)info->max_health * 0.25f;
                }
                moby_queue_hit(member, (int)g_hero.moby, 0x10000, damage, member->position, &g_zero_vector_l20);
            }
        }
    }
    {
        unsigned short *list;
        float damage = 0.0f;

        for (list = g_moby_group_lists_l20[s->group_23C];
             (s->group_23C & 0xFF) != 0xFF && s->group_23C <= g_moby_group_count_l20 && list != 0 &&
             ((list != 0 && (short)list[-1] >= 0) || list == g_moby_group_lists_l20[s->group_23C]);
             list++) {
            Moby *member = &g_moby_pool_start_l20[*list & 0x7FFF];

            if (member == 0) {
                break;
            }
            if ((member->flags ^ 1) & 1) {
                if (damage == 0.0f) {
                    TargetInfo *info = moby_get_target_info(member);

                    if (info == 0) {
                        continue;
                    }
                    damage = (float)info->max_health * 0.25f;
                }
                moby_queue_hit(member, (int)g_hero.moby, 0x10000, damage, member->position, &g_zero_vector_l20);
            }
        }
    }
    sample = coll_probe_ground_height_below(self_position, 0, 0.5f) - 2.0f;
    height = self->position[2] - 0.5f;
    g_death_height_l20 = sample;
    {
        int i;

        for (i = 0; i < g_yeedil_death_blast_count; i++) {
            vec_store_helper(&pos);
            pos.f[0] = math_random_float_range(-1.0f, 1.0f);
            pos.f[1] = math_random_float_range(-1.0f, 1.0f);
            transform_vector(&pos, &pos, &g_cuboids_l20[s->path_index]);
            pos.f[2] = height + math_random_float_range(-0.5f, 0.5f);
            sample = math_random_float_range(0.0f, 1.0f);
            color_a = FastTweenColor(g_yeedil_death_color_table_gp, g_yeedil_death_color_table[1], sample);
            sample = math_random_float_range(0.0f, 1.0f);
            color_b = FastTweenColor(g_yeedil_death_color_table[2], g_yeedil_death_color_table[3], sample);
            scale = g_yeedil_death_scales[math_random_int_below(2)];
            vec_clear_128(&velocity);
            velocity.f[3] = scale;
            vec_clear_128(&accel);
            accel.f[3] = scale;
            accel.f[2] = math_random_float_range(g_yeedil_death_accel_range_gp[0], g_yeedil_death_accel_range[1]) * PAL_SPEED(PER_SEC(1));
            c = PAL_FRAMES(math_random_int_range(1, g_yeedil_death_range_table_gp));
            d = PAL_FRAMES(math_random_int_range(g_yeedil_death_range_table[1], g_yeedil_death_range_table[2]));
            part_spawn_trail(&pos, &velocity, &accel, color_a, color_b, c, d, 50, g_yeedil_death_trail_param);
        }
    }
    {
        int i;

        for (i = 0; i < g_yeedil_death_trail_count; i++) {
            vec_store_helper(&pos);
            pos.f[0] = math_random_float_range(-1.0f, 1.0f);
            pos.f[1] = math_random_float_range(-1.0f, 1.0f);
            transform_vector(&pos, &pos, &g_cuboids_l20[s->path_index]);
            pos.f[2] = height + math_random_float_range(-0.5f, 0.5f);
            qzero_nc(&velocity);
            velocity.f[2] = math_random_angle();
            qzero_nc(&accel);
            accel.f[2] = math_random_float_range(g_yeedil_death_accel_range_gp[4], g_yeedil_death_accel_range_b[1]) * PAL_SPEED(PER_SEC(1));
            debris_spawn_piece_l20_pal(self, (char *)&pos, (char *)&velocity, (char *)&accel);
        }
    }
}
