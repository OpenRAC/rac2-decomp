#include "common.h"
#include "structs/particle.h"
#include "pal_frames.h"
#include "game/math.h"
/* fireboot_weapon_update_pal, the PAL copy of fireboot_weapon_update: the same C, where the 480-frame slot age
   becomes 400, g_fireboot_debris_count_base and g_fireboot_debris_kind_base are read as ints, and both spawn values take the
   50 Hz scale. */
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "globals/effect_path_node_entry.h"

extern unsigned char g_trail_slot_head __attribute__((sda));

extern unsigned char g_trail_slot_tail __attribute__((sda));

extern EffectPathNodeEntry g_effect_path_node_table[];

extern int g_fireboot_debris_count_base __attribute__((sda));
extern int g_fireboot_debris_kind_base __attribute__((sda));
extern int g_level_frame_count_l00 MACRO_ADDR;
/* One 28-byte entry of the slot table (layout as in node_free_slot.c): used holds the frame it was taken. */
typedef struct { unsigned char pad0[0xC]; int used; unsigned char pad10[4]; unsigned char id[8]; } SlotEntry1270;
extern float g_fireboot_trail_params_a[4];
extern float g_fireboot_trail_params_b[4];
extern void node_free_slot(int);
extern char *RecordHeroTrailNode(void *);
extern void *part_spawn_debris_two_mode(void *,int,int,int,int,int,void *,float,float);
extern void ref_L00_003B1270_0(int,int,int,void *,int);

/* Releases slot-table entries taken 400 or more frames ago, steps the moby's state 0, 1, 2, and in
   state 2 spawns a particle at the hero when the hero's button word has a bit of g_pad_state.held set
   (recording it in a new slot when RecordHeroTrailNode gives one); then hands both slot cursors to
   ref_L00_003B1270_0. */
void fireboot_weapon_update_pal(Moby *m)
{
    int stop = 0;
    Particle *result;
    short random;
    short random2;
    unsigned char slot;
    char *entry;

    while (!stop && g_trail_slot_tail != g_trail_slot_head) {
        if (g_level_frame_count_l00 - ((SlotEntry1270 *)g_effect_path_node_table)[g_trail_slot_tail].used < 400)
            stop = 1;
        else
            node_free_slot(g_trail_slot_tail);
    }
    switch ((unsigned char)(char)m->state) {
    case 0:
        m->state = 1;
        break;
    case 1:
        m->state = 2;
        break;
    case 2:
        if (g_pad_state.held & g_hero.items[0].button_mask) {
            entry = RecordHeroTrailNode(g_hero.motion.pos);
            if (entry) {
                slot = g_trail_slot_head - 1;
                random = PAL_FRAMES(g_fireboot_debris_count_base + (rand() & 7));
                result = part_spawn_debris_two_mode(g_hero.motion.pos, slot, 0, random, 1, (unsigned char)(PAL_FRAMES(g_fireboot_debris_kind_base + (rand() & 3))), m, 1, 1);
                *(int *)(entry + 0x10) = (int)result;
            } else {
                random2 = PAL_FRAMES(g_fireboot_debris_count_base + (rand() & 7));
                part_spawn_debris_two_mode(g_hero.motion.pos, 0, 1, random2, 1, (unsigned char)(PAL_FRAMES(g_fireboot_debris_kind_base + (rand() & 3))), m, 1, 1);
            }
        }
        break;
    }
    ref_L00_003B1270_0(0x41, 0x41, 0x80000000, g_fireboot_trail_params_a, g_trail_slot_head);
    ref_L00_003B1270_0(0x40, 0x40, 0x80F0F0F0, g_fireboot_trail_params_a, g_trail_slot_head);
    ref_L00_003B1270_0(0x41, 0x51, 0x80000000, g_fireboot_trail_params_b, g_trail_slot_tail);
    ref_L00_003B1270_0(0x40, 0x50, 0x80F0F0F0, g_fireboot_trail_params_b, g_trail_slot_tail);
}
