#include "include_asm.h"
#include "common.h"

typedef int TI16 __attribute__((mode(TI)));

extern int func_419CA0(int);

extern char g_hero_position[];

extern const int g_moby_idle_link_count __attribute__((sda));

extern int *g_path_piece_table __attribute__((sda));

extern int *g_path_lists[];

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(void *, void *, float);

extern float fast_vec_dist(void *, void *);

extern void path_push_piece_history(char *arg0, int arg1);

extern void func_3242D0(int, int, int);

extern void moby_stop_effects(char *arg0);

extern int g_selected_moby __attribute__((sda));


/* func_L23_00394218 is defined in L23_00394218.c. */

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
typedef struct { char pad[0x70]; float material; char tail[0x6C]; } Material;

extern unsigned char g_bouncing_weapon_index;

extern char *g_hero_moby;

extern int g_shell_model_pointer __attribute__((sda));

extern Collision g_last_ray_hit;

extern Material g_item_l23_material_table[];

extern int CollLine(void *, void *, int, void *, void *);

extern int math_fast_float_d(char *);

extern void FastVecAdd(char *, char *, char *);

extern void FastVecScale(void *, void *, float);

extern void vec_scale_to_length(void *, void *, float);

extern void vec_fast_normalize_helper(void *, void *, float);

extern void vec_fast_normalize(void *, void *, void *);

extern void cam_compute_view_direction(void *, void *, int);

extern void table_clear_entry_flag(int);

extern void part_spawn_big_explosion(void *, void *, void *);

extern void part_l00_spawn_impact_burst(void *, void *, void *);

extern void part_spawn_spark_puff(void *);


/* Moves a thrown shell one step, checks what it hits, and on impact makes it bounce or burst. */
void shell_update_thrown(char *shell) {
    struct {
        Vec velocity, normal, old, surface;
        struct {
            Vec vector;
            char *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
    } frame;
    char *pvars = *(char **)(shell + 0x68);
    char *position = shell + 0x10;
    char *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, pvars);
    cam_compute_view_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_spark_puff(shell);
    frame.packet.moby = shell;
    frame.packet.flags = 0x830000;
    /* +0x18 is probably a lifetime countdown: below 290 the shot can also strike the hero and
       the Bomb Glove. */
    if (*(int *)(pvars + 0x18) < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material = (g_bouncing_weapon_index + g_item_l23_material_table)->material;
    qcopy(&frame.packet.vector, pvars);
    vec_fast_normalize_helper(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.kind = 2;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.class_id = *(unsigned short *)(shell + 0xAA);
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.active = 1;
    (*(int *)(pvars + 0x14))++;
    if (CollLine(&frame.old, position, 0x10, shell, &frame.packet)) {
        collision = &g_last_ray_hit;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit == g_hero_moby || *(short *)(hit + 0xAA) == MOBY_CLASS_BOMB_GLOVE) && *(int *)(pvars + 0x18) >= 0x122)
                goto finish;
            reread = &g_last_ray_hit;
            model = reread->hit;
            if (*(int *)(model + 0x64) == g_shell_model_pointer && *(short *)(model + 0xAA) != 0x336 /* moby class 822 */)
                goto finish;
            shell[0xBC] = 1;
            {
                void *source = &reread->point;
                void *dest = shell + 0x10;
                qcopy(dest, source);
            }
            vec_fast_normalize(&frame.velocity, pvars, &reread->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
        } else {
            collision = &g_last_ray_hit;
            if (collision->count <= 0)
                goto finish;
            shell[0xBC] = 1;
            qcopy(position, &collision->point);
            vec_fast_normalize(&frame.velocity, pvars, &collision->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
        }
    } else if (math_fast_float_d(pvars + 0x18)) {
        shell[0xBC] = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, pvars);
    }
finish:
    if (*(unsigned char *)(shell + 0xBC)) {
        table_clear_entry_flag(*(int *)(pvars + 0x1C));
        if (*(int *)(pvars + 0x14) < 20)
            part_spawn_big_explosion(shell, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(shell, &frame.velocity, &frame.normal);
    }
}




/* func_L23_003BDA20 is defined in L23_003BDA20-g8.c ($gp, -ffast-math). */

/* func_L23_003BEA00 is defined in L23_003BEA00-g8.c ($gp). */

/* func_L23_003BF9B0 is defined in L23_003BF9B0-g8.c ($gp, and -g for its division padding). */

extern void func_2F7DD0(char *);

extern void func_2F7E00(char *);

/* Updates two timers of an object and counts its frame age up (stopping at the limit). */
void moby_tick_timers(char *moby) {
    char *pvars = *(char **)(moby + 0x68);

    func_2F7DD0(pvars + 0x250);
    func_2F7E00(pvars + 0x254);
    if (*(unsigned short *)(moby + 0x96) <= 0xFFFE)
        *(unsigned short *)(moby + 0x96) += 1;
}

/* func_L23_003BFE90 is matched in L23_003BFE90.c (built with -frac2-zero-ti-barrier). */

extern void func_323FF0(char *, int, int, int);

/* Plays animation anim_id on the moby (bit 0 of target_bits) and/or on the linked moby held at
   pvars+0x2A0 (bit 1). arg2, arg3 and arg5 are ignored. */
void moby_play_anim_and_link(char *moby, int anim_id, int arg2, int arg3, int target_bits, float arg5) {
    char *pvars = *(char **)(moby + 0x68);

    if (target_bits & 1)
        func_323FF0(moby, anim_id, 0, 4);
    if (target_bits & 2)
        func_323FF0(*(char **)(pvars + 0x2A0), anim_id, 0, 4);
}

extern void func_367150(int);

/* Puts an object back to its idle look: clears its links and effects and starts the idle animation. */
void moby_reset_idle_clear_links(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    int none = -1;

    moby_stop_effects(moby);
    *(short *)(pvars + 0x178) = 0;
    *(unsigned short *)(*(char **)(pvars + 0x2A0) + 0x34) |= 0x41;
    *(unsigned short *)(*(char **)(pvars + 0x2A0) + 0x34) &= 0xEFFF;
    *(int *)(*(char **)(pvars + 0x2A0) + 0x98) = 0;
    *(int *)(moby + 0x98) = 0;
    *(unsigned short *)(moby + 0x34) = (*(unsigned short *)(moby + 0x34) | 0x41) & 0xEFFF;
    func_3242D0(moby, 0xD, 4);
    *(int *)(pvars + 0x25C) = 0;
    if (*(int *)(pvars + 0x3B4) != none) {
        func_367150(*(int *)(pvars + 0x3B4));
        *(int *)(pvars + 0x3B4) = none;
    }
}

/* func_L23_003C00D0 is matched in L23_003C00D0.c (built with -g). */

/* func_L23_003C01F8 is matched in L23_003C01F8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_003C02C8 is defined in L23_003C02C8-g8.c ($gp). */

/* func_L23_003C0A60 is defined in L23_003C0A60-g8.c ($gp). */

/* Finds the path point nearest to a probe point 4 units from the moby on its far side from the
   hero. Each closer point found pushes its piece into the moby's history and stores the point
   number at pvars+0x2B6; only_allowed skips pieces that func_419CA0 rejects. */
void SelectNearestPathNode(char *moby, int only_allowed) {
    struct {
        TI16 a;
        float b[4];
    } probe;
    char *position = moby + 0x10;
    char *pvars;
    float best_distance;
    int i;

    pvars = *(char **)(moby + 0x68);
    qcopy(&probe.a, position);
    FastVecSub(probe.b, position, g_hero_position);
    best_distance = 30000.0f;
    vec_scale_to_length(probe.b, probe.b, 4.0f);
    FastVecAdd((char *)&probe.a, (char *)&probe.a, (char *)probe.b);
    for (i = 0; i < g_moby_idle_link_count; i++) {
        int *path;
        int k;

        if (only_allowed != 0 && func_419CA0(i) == 0)
            continue;
        path = g_path_lists[g_path_piece_table[i]];
        for (k = 0; k < *path; k++) {
            float distance = fast_vec_dist((char *)path + 0x10 + k * 0x10, &probe.a);

            if (distance < best_distance) {
                best_distance = distance;
                path_push_piece_history(moby, i);
                *(short *)(pvars + 0x2B6) = k;
            }
        }
    }
}

extern int func_419CA0(int);

/* Lists the numbers of all bits that are set in a 64-bit mask, optionally skipping the ones that are not allowed. Returns how many were found. */
int math_list_set_bit_indices(int moby, unsigned long long mask, int *out_ids, int only_allowed) {
    int *next_id = out_ids;
    int i = 0;
    int count = 0;

    while (i < 0x40) {
        if (mask & 1) {
            if (only_allowed == 0 || func_419CA0(i) != 0) {
                *next_id = i;
                count++;
                next_id++;
            }
        }
        i++;
        mask >>= 1;
    }
    return count;
}

extern int *g_path_piece_table __attribute__((sda));

extern int *g_path_lists[];

extern char g_path_end_masks[];

extern int func_419070(long long v, char *arg);

/* Picks the end at which to enter a path piece coming from current_piece. Returns 0 (the first
   point) if current_piece is in the connection mask of the first end, otherwise the number of
   the last point. */
int path_get_piece_end(int moby, int piece_index, char *current_piece) {
    int piece_a;
    int piece_b;
    int last_point;

    piece_a = g_path_piece_table[piece_index];
    if (func_419070(*(long long *)(g_path_end_masks + (piece_a << 4)), current_piece) != 0)
        return 0;
    piece_b = g_path_piece_table[piece_index];
    last_point = *g_path_lists[piece_b] - 1;
    func_419070(*(long long *)(g_path_end_masks + (piece_b << 4) + 8), current_piece);
    return last_point;
}

/* Remembers a new path piece as the current one and pushes the three earlier ones down a short history list. */
void path_push_piece_history(char *moby, int new_piece) {
    char *pvars = *(char **)(moby + 0x68);
    short slot = *(short *)(pvars + 0x2BE);
    unsigned short old_piece = *(unsigned short *)(pvars + 0x2B4);
    int offset;
    int next_slot;

    next_slot = (slot + 1) % 3;
    offset = next_slot * 2;
    *(short *)(pvars + 0x2BE) = next_slot;
    *(short *)(pvars + offset + 0x2B8) = old_piece;
    *(short *)(pvars + 0x2B4) = new_piece;
}

extern const int g_path_piece_count __attribute__((sda));

extern int *g_path_piece_table __attribute__((sda));

extern int *g_path_lists[];

extern char g_path_end_masks[];

extern char g_hero_position[];

extern int math_list_set_bit_indices(int arg0, unsigned long long v, int *arg2, int arg3);

extern int path_get_piece_end(int arg0, int index, char *arg);

extern void path_push_piece_history(char *arg0, int arg1);

extern int math_random_int_below(int);

extern int mothership_is_single_rejected_bit(long long);

extern float fast_vec_dist(void *, void *);

extern void FastVecSub(void *, void *, void *);

extern float FastVecDot(void *, void *);

/* Chooses the next path piece among the set bits of mask: at random (mode 0), with its exit
   nearest the point at pvars+0x320 (mode 1), with its exit most toward the hero (mode 3) or most
   away from the hero (mode 2 and others). Stores the travel direction and entry point; with no
   candidate it reverses the direction. */
void path_choose_next_piece(char *moby, unsigned long long mask, int mode, int only_allowed)
{
    char *pvars = *(char **)(moby + 0x68);
    int count = g_path_piece_count;
    int candidates[count];
    int candidate_count;
    int piece;
    float to_hero[4];
    float to_exit[4];

    candidate_count = math_list_set_bit_indices((int)moby, mask, candidates, only_allowed);
    if (candidate_count == 0) {
        int d = *(short *)(pvars + 0x2B2);

        *(short *)(pvars + 0x2B2) = -d;
        return;
    }
    if (mode == 0) {
        int entry_point;

        piece = candidates[math_random_int_below(candidate_count)];
        entry_point = path_get_piece_end((int)moby, piece, (char *)(int)*(short *)(pvars + 0x2B4));
        *(short *)(pvars + 0x2B2) = entry_point == 0 ? 1 : -1;
        *(short *)(pvars + 0x2B6) = entry_point;
        path_push_piece_history(moby, piece);
        return;
    } else {
        char *exit_point[count];
        int entry_point[count];
        long long *exit_mask[count];
        int i;
        int best;

        for (i = 0; i < candidate_count; i++) {
            int *q;

            piece = candidates[i];
            entry_point[i] = path_get_piece_end((int)moby, piece, (char *)(int)*(short *)(pvars + 0x2B4));
            q = g_path_lists[g_path_piece_table[piece]];
            if (entry_point[i] == 0) {
                exit_point[i] = (char *)(q + *q * 4);
                exit_mask[i] = (long long *)(g_path_end_masks + 8 + (g_path_piece_table[piece] << 4));
            } else {
                exit_point[i] = (char *)(q + 4);
                exit_mask[i] = (long long *)(g_path_end_masks + (g_path_piece_table[piece] << 4));
            }
        }
        best = 0;
        switch (mode) {
        case 1: {
            float best_distance = 30000.0f;
            int j;

            for (j = 0; j < candidate_count; j++) {
                int blocked = 0;
                float d;

                if (only_allowed)
                    blocked = mothership_is_single_rejected_bit(*exit_mask[j]);
                d = fast_vec_dist(exit_point[j], *(void **)(pvars + 0x320));
                if ((d < best_distance && !blocked) || candidate_count == 1) {
                    best = j;
                    best_distance = d;
                }
            }
            break;
        }
        case 3: {
            float best_dot = -30000.0f;
            int j;

            for (j = 0; j < candidate_count; j++) {
                int blocked = 0;
                float d;

                if (only_allowed)
                    blocked = mothership_is_single_rejected_bit(*exit_mask[j]);
                FastVecSub(to_hero, g_hero_position, moby + 0x10);
                FastVecSub(to_exit, exit_point[j], moby + 0x10);
                d = FastVecDot(to_hero, to_exit);
                if ((best_dot < d && !blocked) || candidate_count == 1) {
                    best = j;
                    best_dot = d;
                }
            }
            break;
        }
        case 2:
        default: {
            float best_dot = 30000.0f;
            int j;

            for (j = 0; j < candidate_count; j++) {
                int blocked = 0;
                float d;

                if (only_allowed)
                    blocked = mothership_is_single_rejected_bit(*exit_mask[j]);
                FastVecSub(to_hero, g_hero_position, moby + 0x10);
                FastVecSub(to_exit, exit_point[j], moby + 0x10);
                d = FastVecDot(to_hero, to_exit);
                if ((d < best_dot && !blocked) || candidate_count == 1) {
                    best = j;
                    best_dot = d;
                }
            }
            break;
        }
        }
        if (entry_point[best] == 0) {
            piece = candidates[best];
            *(short *)(pvars + 0x2B2) = 1;
        } else {
            piece = candidates[best];
            *(short *)(pvars + 0x2B2) = -1;
        }
        *(short *)(pvars + 0x2B6) = entry_point[best];
        path_push_piece_history(moby, piece);
    }
}



/* Clears the selected-object flag and releases the object's two effects. */
void moby_clear_selected(char *moby) {
    g_selected_moby = 0;
    moby_stop_effects(moby);
}

extern void func_31A108(int);

/* Stops the two effects held by an object and empties their slots. */
void moby_stop_effects(char *moby) {
    int *effect_slot = (int *)(*(int *)(moby + 0x68) + 0x328);
    int i;

    for (i = 1; i >= 0; i--) {
        int effect = *effect_slot;

        if (effect != 0) {
            func_31A108(effect);
            *effect_slot = 0;
        }
        effect_slot++;
    }
}

/* func_L23_003C19E0 is defined in L23_0035CE90-g8.c (this unit has no $gp access for it). */

/* Starts an animation on an object and marks it as the selected object. */
void moby_select_play_anim(int moby) {
    func_3242D0(moby, 9, 2);
    g_selected_moby = moby;
}


/* func_L23_003C1B58 is matched in L23_003C1B58.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_003C1E88 is defined in L23_003C1E88-g8.c. */



/* func_L23_00415988 is in L23_0035CE90-f7-g8.c. */


/* Counts the frame age of an object up by one (stopping at the limit). */
void moby_increment_age(char *moby) {
    if (*(unsigned short *)(moby + 0x96) <= 0xFFFE)
        *(unsigned short *)(moby + 0x96) += 1;
}

/* func_L23_004160B0 is matched in L23_004160B0-g8.c (built with -g). */
