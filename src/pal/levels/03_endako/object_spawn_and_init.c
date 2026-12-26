#include "include_asm.h"

#include "common.h"
#include "pvars/projectile3.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern s32  func_32AB10(char *a0);
extern s32  func_360A80(s32 a0, s32 a1, char *a2);
extern f32  func_31BAE8(f32 a0, f32 a1);
extern f32  func_2F0000(f32 a0, f32 a1);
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
extern void func_002A0F48(void *);

/* Spawns a kind-0xB1B object owned by OWNER at POSITION: opaque, a 0.015 rate, its state
   taking the two vectors, the three floats (in reverse order), a 0x10E word and the
   three bytes (the last twice). Returns the object, or 0. */
u8 *object_spawn_and_init_pal(char *owner, void *position, void *first, void *second,
                        u8 a, u8 b, u8 c, f32 x, f32 y, f32 z)
{
    Moby *object;
    Projectile3Vars *state;

    object = CreateMoby(0xB1B);
    if (object != 0) {
        qcopy(object->position, position);
        object->update_dist = object->draw_dist = 0xFF;
        object->scale = 0.015f;
        object->parent = owner;
        object->state = 0;
        state = object->pvars;
        qcopy(state, first);
        qcopy(state->trail_points, second);
        state->approach_rate = z;
        state->count_min = a;
        state->count_max = b;
        state->interval = c;
        state->start_interval = c;
        state->unk_68 = y;
        state->damage = x;
        state->life = 0xE1;
        func_002A0F48(object);
    }
    return object;
}


