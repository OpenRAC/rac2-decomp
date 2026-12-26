/* text_measure_font_texture_us2, the USA v2.00 copy of text_draw_fixed: the same C. */
#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/gameplay.h"


/* Frozen Batch A A18-void-store-16; acknowledged claim 4cf4f8b91176606a7af1fd853f7ccd89fa63964199d0883686e46fb6a47255a8. */
typedef unsigned char BatchA_A18_u8;

typedef int BatchA_A18_s32;

/* Frozen Batch A A09-cond-select-36; acknowledged claim 3dadb64036892dfb357f8b3f0f7b47fc608b60613dcd8c823ef8df1bc26f7e5b. */
typedef unsigned char BatchA_A09_u8;

typedef int BatchA_A09_s32;


/* hero_update_frame_input */
/* ClipHeroVelocityAtWall */
/* Partial probe-collision record: only the hit object, hit count and surface normal are modeled. */
extern CollisionHit g_hero_ground_hit;
/* hero_build_relative_point(float *out, s32 flag, float x, float y, float z) elsewhere: this typed
   interleaving keeps both EE argument banks unchanged and gives retail's argument setup order. */
extern BatchA_A18_s32 ref_L18_002E4090_00(BatchA_A18_s32 a0, BatchA_A18_s32 a1);

extern int text_measure_width_scaled(void *a0, void *a1, const char *a2);
extern char g_str_font_texture[];

/* Measures the width of text with the font texture. */
void text_measure_font_texture_us2(void *draw_ctx, void *font_ctx) {
    text_measure_width_scaled(draw_ctx, font_ctx, g_str_font_texture);
}

BatchA_A18_s32 moby_set_table_entry_byte(BatchA_A18_u8 *s, BatchA_A18_s32 a1, BatchA_A18_s32 a2);

extern BatchA_A18_s32 point_in_path_xy(BatchA_A18_s32 a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2);
extern BatchA_A18_s32 g_path_pointer_table[];

/* hands the slot's payload to its handler; the slot table entry holds count then payload */
BatchA_A18_s32 point_in_path_xy_by_id(BatchA_A18_s32 a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2);

extern float path_find_best_point(void *a0, void *a1, void *a2, char *a3, float f12);
extern BatchA_A18_s32 g_path_pointer_table[];

/* GCC 2.9's zero-length trailing array describes the variable point payload. */
/* Finds the best projected point on the path, breaking near ties by distance. */
f32 path_find_best_point(void *out, void *origin, void *direction, char *path, float scale);

extern void protopet_end_action(void *a0, void *a1);
/* Advances the object's step counter, refreshes the emitter and asks the particle
   system for the new position; the distance test only runs when the flag is set. */

extern BatchA_A18_s32 protopet_is_in_either_active_state(BatchA_A18_u8 *s);

BatchA_A18_s32 protopet_is_near_pickup_ready(BatchA_A18_u8 *a0, BatchA_A18_u8 *a1);

/* protopet_is_target_close_front */
/* The 1.5707964 spelling is load-bearing: this assembler under-rounds by an ulp
   (PI / 2, (PI / 2) and even (PI / 2) all encode 0x3FC90FDB,
   retail holds 0x3FC90FDC).  Measured by sweeping spellings, COMPILER-NOTES. */

extern u8 *protopet_count_group(BatchA_A18_s32 a0, BatchA_A18_u8 *a1);

/* runs the 0x1E gate and, when it clears, the record query into a local buffer;
   answers whether the query found anything */
BatchA_A18_s32 protopet_find_for_group(BatchA_A18_u8 *a0);

extern void protopet_reset_to_idle(BatchA_A18_u8 *a0);

void protopet_end_action(void *a0, void *a1);

void protopet_reset_to_idle(BatchA_A18_u8 *a0);

/* The group id lists, the entity bank base and the resident group count. The two scalars are
   `sda` arrays of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui`/`lw`) as retail has it in this -G0 unit. */
extern unsigned short *g_condition_target_lists[];
extern char *g_moby_l18_table[] __attribute__((sda));
extern int g_max_l18_group_index[] __attribute__((sda));

/* Counts the entities of kind 0xB69 in state 1 that the group's id list names, stores the count
   through a1 and returns the last of them (0 when there is none). Retail compares the state with
   0xFE and 0xFD before testing it for 1. */
u8 *protopet_count_group(BatchA_A18_s32 a0, BatchA_A18_u8 *a1);


/* the object's state flags and aim angle are set, then the target is handed
   over to the object's controller */
void protopet_choose_anim_by_target(BatchA_A18_u8 *a0);

extern void protopet_choose_anim_by_target(BatchA_A18_u8 *a0);
/* Moves the object's state word, refreshes the two transform matrices through the
   shared helpers and writes the measured distance back into the object. */
/* A18-void-store-16 freshly exact-verified under family reservation */
/* A18-cond-select twin of 003F8E80: two independent state gates */
BatchA_A18_s32 protopet_is_in_either_active_state(BatchA_A18_u8 *s);

/* A09-cond-select-36 freshly exact-verified under family reservation */
BatchA_A09_s32 protopet_is_in_state_substate(BatchA_A09_u8 *s);

/* Slot i of the object's eight group ids (the words at +0x60). Retail rebuilds the slot address
   at every test of the walk, which is what an inline helper expanded in place does. */

/* Walks the id list of each of the object's eight groups and, for every entity in it, calls the
   handler of its kind (0xD5C, 0x11CC, 0xD9B, 0x11CF or 0xB69), clears the entity's word at +0x98
   and sets bits 0 and 1 of its flags at +0x34; then stores -1 at +0x88 of the object. */
/* Slot i of the state block's eight group ids (the words at +0x60). */
#define L18_GROUP_ID(i) (*(int *)(state + 0x60 + (i) * 4))

/* The engine's walk over a group's terminated stream of 15-bit actor indices, written as in
   the other matched walks (FOR_EACH_ID in spark_burst_on_hit_update.c). Its repeated `entry != 0` adds a
   label to the exit test that jump.c cannot thread before cse, so the rolled test is not copied
   in front of the loop; the PRE copies then land behind NOTE_INSN_LOOP_BEG, last in the init. */
#define L18_FOR_EACH_ID(entry, i) \
    for (entry = g_condition_target_lists[L18_GROUP_ID(i)]; \
         (L18_GROUP_ID(i) & 0xFF) != 0xFF && L18_GROUP_ID(i) <= g_max_l18_group_index[0] && entry != 0 && \
         ((entry != 0 && (short)entry[-1] >= 0) || entry == g_condition_target_lists[L18_GROUP_ID(i)]); \
         entry++)

/* Disables every actor of group i: clears flag bits 0, 1 and 6 and sets bit 12 at +0x34,
   copies the word at +0x10 of the actor's +0x24 block to +0x98 and, unless the owner is of
   kind 0xB69, also clears the byte at +0x31 and sets bit 0 again. */
#define L18_DISABLE_GROUP(i) \
    L18_FOR_EACH_ID(entry, i) { \
        member = g_moby_l18_table[0] + (*entry & 0x7fff) * 0x100; \
        if (member == 0) \
            break; \
        flags = *(unsigned short *)(member + 0x34) & 0xffbc; \
        *(unsigned short *)(member + 0x34) = flags | 0x1000; \
        *(int *)(member + 0x98) = *(int *)(*(char **)(member + 0x24) + 0x10); \
        if (*(short *)(owner + 0xaa) != 0xb69) { \
            member[0x31] = 0; \
            *(unsigned short *)(member + 0x34) = flags | 0x1001; \
        } \
    }

/* Disables the actor groups that belong to mode 0-4 of the owner's state block. */
#undef L18_DISABLE_GROUP
#undef L18_FOR_EACH_ID
#undef L18_GROUP_ID

/* The bank base and group count again, read-only here: this walk calls nothing, and retail loads
   both once before the walk of each group (the count also once for the whole function) instead of
   rereading them after the stores, as const data lets loop.c hoist them. */
/* Walks the id list of each of the object's eight groups like protopet_wake_group_members and, for every
   entity in it, clears its word at +0x98 and sets bits 0, 1 and 6 of its flags at +0x34 while
   clearing bit 12. */
BatchA_A18_s32 protopet_try_use_counter(BatchA_A18_u8 *s);

/* Each scan reads the current slot id again when advancing its group iterator. */

/* Selects the source, secondary member and target from the owner's three group
   lists. The first target scan prefers entries passing the flag and distance tests. */
/* store -1 into field 0x74 of the object at s[0x68] */
extern int fast_dec_word_timer(void *a0);

/* the object's scale angles are re-submitted in degrees, then the matrix is rebuilt */
extern int fast_dec_word_timer(void *a0);

extern BatchA_A18_s32 path_measure_moby_against_entry(BatchA_A18_u8 *a0, BatchA_A18_s32 a1, float f12);
extern BatchA_A18_s32 path_apply_entry_to_moby(BatchA_A18_u8 *a0, BatchA_A18_s32 a1,
                                        BatchA_A18_s32 a2, BatchA_A18_s32 a3);

/* re-seats the object on a new animation; -1 means "leave it to the level" */
BatchA_A18_s32 moby_set_path(BatchA_A18_u8 *a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2);


BatchA_A18_s32 moby_toggle_anim_helper(BatchA_A18_u8 *a0);

/* shooter_flag_group: 144 bytes against retail's 148; the chain pointer and the
   stored 1 take each other's register. Deposited in nonmatching/levels/. */
