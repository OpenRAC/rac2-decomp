#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShellVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} ShellVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselMobyPlayVars {
    /* 0x00 */ u8 pad_00[0x2A0];
    /* 0x2A0 */ void *unk_2A0;
} DamoselMobyPlayVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselMobyResetVars {
    /* 0x00 */ u8 pad_00[0x178];
    /* 0x178 */ s16 unk_178;
    /* 0x17A */ u8 pad_17A[0xE2];
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0x40];
    /* 0x2A0 */ void *unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0x110];
    /* 0x3B4 */ s32 unk_3B4;
} DamoselMobyResetVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselPathChooseVars {
    /* 0x00 */ u8 pad_00[0x2B2];
    /* 0x2B2 */ s16 unk_2B2;
    /* 0x2B4 */ s16 unk_2B4;
    /* 0x2B6 */ s16 unk_2B6;
    /* 0x2B8 */ u8 pad_2B8[0x6];
    /* 0x2BE */ s16 slot;
    /* 0x2C0 */ u8 pad_2C0[0x60];
    /* 0x320 */ void *unk_320;
} DamoselPathChooseVars;

typedef int TI16 __attribute__((mode(TI)));

extern int func_419CA0(int);


extern const int g_moby_idle_link_count __attribute__((sda));

extern int *g_path_piece_table __attribute__((sda));

extern int *g_path_lists[];

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(void *, void *, float);

extern float fast_vec_dist(void *, void *);

extern void path_push_piece_history(Moby *arg0, int arg1);

extern void func_3242D0(int, int, int);

extern void moby_stop_effects(Moby *arg0);

extern int g_selected_moby __attribute__((sda));


/* func_L23_00394218 is defined in L23_00394218.c. */

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
typedef struct { char pad[0x70]; float material; char tail[0x6C]; } Material;

extern unsigned char g_bouncing_weapon_index;


extern int g_shell_model_pointer __attribute__((sda));

extern Collision g_last_ray_hit;

extern Material g_item_l23_material_table[];

extern int CollLine(void *, void *, int, void *, void *);

extern int fast_dec_word_timer(char *);

extern void FastVecAdd(char *, char *, char *);

extern void FastVecScale(void *, void *, float);

extern void vec_scale_to_length(void *, void *, float);

extern void vec_set_length_xy(void *, void *, float);

extern void reflect_vector(void *, void *, void *);

extern void gravity_get_up_direction(void *, void *, int);

extern void table_clear_entry_flag(int);

extern void part_spawn_big_explosion(void *, void *, void *);

extern void part_l00_spawn_impact_burst(void *, void *, void *);

extern void part_spawn_random_bubble(void *);


/* Moves a thrown shell one step, checks what it hits, and on impact makes it bounce or burst. */
void shell_update_thrown(Moby *shell) {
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
    ShellVars *pvars = shell->pvars;
    char *position = shell->position;
    char *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, pvars);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(shell);
    frame.packet.moby = shell;
    frame.packet.flags = 0x830000;
    /* +0x18 is probably a lifetime countdown: below 290 the shot can also strike the hero and
       the Bomb Glove. */
    if (pvars->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material = (g_bouncing_weapon_index + g_item_l23_material_table)->material;
    qcopy(&frame.packet.vector, pvars);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.kind = 2;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.class_id = (u16)shell->oclass;
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.active = 1;
    (pvars->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, shell, &frame.packet)) {
        collision = &g_last_ray_hit;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == MOBY_CLASS_BOMB_GLOVE) && pvars->timer >= 0x122)
                goto finish;
            reread = &g_last_ray_hit;
            model = reread->hit;
            if (*(int *)(model + 0x64) == g_shell_model_pointer && *(short *)(model + 0xAA) != 0x336 /* moby class 822 */)
                goto finish;
            shell->unk_BC = 1;
            {
                void *source = &reread->point;
                void *dest = shell->position;
                qcopy(dest, source);
            }
            reflect_vector(&frame.velocity, pvars, &reread->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
        } else {
            collision = &g_last_ray_hit;
            if (collision->count <= 0)
                goto finish;
            shell->unk_BC = 1;
            qcopy(position, &collision->point);
            reflect_vector(&frame.velocity, pvars, &collision->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
        }
    } else if (fast_dec_word_timer(&pvars->timer)) {
        shell->unk_BC = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, pvars);
    }
finish:
    if (shell->unk_BC) {
        table_clear_entry_flag(pvars->unk_1C);
        if (pvars->unk_14 < 20)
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
void moby_tick_timers(Moby *moby) {
    char *pvars = moby->pvars;

    func_2F7DD0(pvars + 0x250);
    func_2F7E00(pvars + 0x254);
    if (moby->state_time <= 0xFFFE)
        moby->state_time += 1;
}

/* func_L23_003BFE90 is matched in L23_003BFE90.c (built with -frac2-zero-ti-barrier). */

extern void func_323FF0(char *, int, int, int);

/* Plays animation anim_id on the moby (bit 0 of target_bits) and/or on the linked moby held at
   pvars+0x2A0 (bit 1). arg2, arg3 and arg5 are ignored. */
void moby_play_anim_and_link(Moby *moby, int anim_id, int arg2, int arg3, int target_bits, float arg5) {
    DamoselMobyPlayVars *pvars = moby->pvars;

    if (target_bits & 1)
        func_323FF0(moby, anim_id, 0, 4);
    if (target_bits & 2)
        func_323FF0(pvars->unk_2A0, anim_id, 0, 4);
}

extern void func_367150(int);

/* Puts an object back to its idle look: clears its links and effects and starts the idle animation. */
void moby_reset_idle_clear_links(Moby *moby) {
    DamoselMobyResetVars *pvars = moby->pvars;
    int none = -1;

    moby_stop_effects(moby);
    pvars->unk_178 = 0;
    *(unsigned short *)(((char *)pvars->unk_2A0) + 0x34) |= 0x41;
    *(unsigned short *)(((char *)pvars->unk_2A0) + 0x34) &= 0xEFFF;
    *(int *)(((char *)pvars->unk_2A0) + 0x98) = 0;
    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    func_3242D0(moby, 0xD, 4);
    pvars->unk_25C = 0;
    if (pvars->unk_3B4 != none) {
        func_367150(pvars->unk_3B4);
        pvars->unk_3B4 = none;
    }
}

/* func_L23_003C00D0 is matched in L23_003C00D0.c (built with -g). */

/* func_L23_003C01F8 is matched in L23_003C01F8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_003C02C8 is defined in L23_003C02C8-g8.c ($gp). */

/* func_L23_003C0A60 is defined in L23_003C0A60-g8.c ($gp). */

/* Finds the path point nearest to a probe point 4 units from the moby on its far side from the
   hero. Each closer point found pushes its piece into the moby's history and stores the point
   number at pvars+0x2B6; only_allowed skips pieces that func_419CA0 rejects. */
void SelectNearestPathNode(Moby *moby, int only_allowed) {
    struct {
        TI16 a;
        float b[4];
    } probe;
    char *position = moby->position;
    DamoselPathChooseVars *pvars;
    float best_distance;
    int i;

    pvars = moby->pvars;
    qcopy(&probe.a, position);
    FastVecSub(probe.b, position, g_hero.motion.pos);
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
                pvars->unk_2B6 = k;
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
void path_push_piece_history(Moby *moby, int new_piece) {
    DamoselPathChooseVars *pvars = moby->pvars;
    short slot = pvars->slot;
    unsigned short old_piece = (unsigned short)pvars->unk_2B4;
    int offset;
    int next_slot;

    next_slot = (slot + 1) % 3;
    offset = next_slot * 2;
    pvars->slot = next_slot;
    *(short *)((char *)pvars + offset + 0x2B8) = old_piece;
    pvars->unk_2B4 = new_piece;
}

extern const int g_path_piece_count __attribute__((sda));

extern int *g_path_piece_table __attribute__((sda));

extern int *g_path_lists[];

extern char g_path_end_masks[];


extern int math_list_set_bit_indices(int arg0, unsigned long long v, int *arg2, int arg3);

extern int path_get_piece_end(int arg0, int index, char *arg);

extern void path_push_piece_history(Moby *arg0, int arg1);

extern int math_random_int_below(int);

extern int mothership_is_single_rejected_bit(long long);

extern float fast_vec_dist(void *, void *);

extern void FastVecSub(void *, void *, void *);

extern float FastVecDot(void *, void *);

/* Chooses the next path piece among the set bits of mask: at random (mode 0), with its exit
   nearest the point at pvars+0x320 (mode 1), with its exit most toward the hero (mode 3) or most
   away from the hero (mode 2 and others). Stores the travel direction and entry point; with no
   candidate it reverses the direction. */
void path_choose_next_piece(Moby *moby, unsigned long long mask, int mode, int only_allowed)
{
    DamoselPathChooseVars *pvars = moby->pvars;
    int count = g_path_piece_count;
    int candidates[count];
    int candidate_count;
    int piece;
    float to_hero[4];
    float to_exit[4];

    candidate_count = math_list_set_bit_indices((int)moby, mask, candidates, only_allowed);
    if (candidate_count == 0) {
        int d = pvars->unk_2B2;

        pvars->unk_2B2 = -d;
        return;
    }
    if (mode == 0) {
        int entry_point;

        piece = candidates[math_random_int_below(candidate_count)];
        entry_point = path_get_piece_end((int)moby, piece, (char *)(int)pvars->unk_2B4);
        pvars->unk_2B2 = entry_point == 0 ? 1 : -1;
        pvars->unk_2B6 = entry_point;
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
            entry_point[i] = path_get_piece_end((int)moby, piece, (char *)(int)pvars->unk_2B4);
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
                d = fast_vec_dist(exit_point[j], pvars->unk_320);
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
                FastVecSub(to_hero, g_hero.motion.pos, moby->position);
                FastVecSub(to_exit, exit_point[j], moby->position);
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
                FastVecSub(to_hero, g_hero.motion.pos, moby->position);
                FastVecSub(to_exit, exit_point[j], moby->position);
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
            pvars->unk_2B2 = 1;
        } else {
            piece = candidates[best];
            pvars->unk_2B2 = -1;
        }
        pvars->unk_2B6 = entry_point[best];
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
void moby_stop_effects(Moby *moby) {
    int *effect_slot = (int *)((int)moby->pvars + 0x328);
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
void moby_increment_age(Moby *moby) {
    if (moby->state_time <= 0xFFFE)
        moby->state_time += 1;
}

/* func_L23_004160B0 is matched in L23_004160B0-g8.c (built with -g). */
