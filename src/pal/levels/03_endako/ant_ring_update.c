#include "common.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/ant_ring.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern s32  func_32AB10(char *a0);
extern char g_sound_l03_slot_table[];
extern s32  func_312898(s32 a0, s32 a1, void *a2);
extern u8  *g_moby_record_base;
extern u8   g_clank_scene_done_flag;
extern u8   g_remote_view_done_flag;
extern u8   g_barlow_hint_inside_flag;
extern u8   g_unused_byte_c;
extern u8   g_unused_byte_a;
extern u8   g_unused_byte_d;
extern u8   g_unused_byte_b;
extern u8   g_unused_byte_e;
extern u8 *D_L03_001B2A1C_tbl[] __asm__("D_L03_001B2A1C") __attribute__((sda));


/* Picks the actor's next motion slot: case 0 draws a random turn rate, case 1
   re-checks the 0x70-stride table entry before refreshing the aim. */
void ant_ring_update_pal(char *moby)
{
    Moby *obj = moby;
    AntRingVars *vars = obj->pvars;

    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        vars->turn_speed = math_random_signed_float_range(60.0f, 90.0f) * 0.0003490659f;
        vars->sound = -1;
        break;
    case 1: {
        s32 has_sound = vars->active;

        if (has_sound != 0) {
            char *slot = g_sound_l03_slot_table + vars->sound * 0x70;

            if (*(char **)(slot + 0x88) != obj || *(u8 *)(slot + 0x74) == 0)
                vars->sound = PlayMobySound(0, 4, obj);
        }
        obj->rot[2] = FastAddRotations(obj->rot[2],
            vars->turn_speed);
        break;
    }
    }
}
