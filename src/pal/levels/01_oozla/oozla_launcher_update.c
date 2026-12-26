#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* func_PAL_L01_003D6A78, the PAL copy of func_L01_003D2890: the same C, with the launcher timers scaled to 50 Hz. */

typedef struct {
    float f0, f4, f8, f12, f16, f20;
    unsigned char f24, f25; short f26;
    unsigned char f28, f29, f30, f31;
    unsigned char pad32[16];
    short f48, f50; int f52, f56, f60;
} PoolRecord64;
extern void STUB_printf(const char *, ...);
extern void moby_set_state(unsigned char *, int, int);
extern void moby_set_byte_on_group(int, int);
extern int IsPointInCuboid(void *, int);
extern int fast_dec_word_timer(int *);
extern PoolRecord64 *cam_alloc_override_slot(int);
extern void cam_end_override(unsigned char *);
extern unsigned char *moby_l01_spawn_child(unsigned char *, Vec4 *, Vec4 *, int, int);
extern unsigned char *g_moby_l01_table __attribute__((sda));
extern unsigned char *g_swamp_patrol_positions __attribute__((sda));
extern char g_str_launcher_debug_format[], g_str_launcher_debug_format_alt[];
extern int g_launcher_command_table[];
typedef struct { int delay, startId, endId, unused; int first[2], second[2]; int p20, p24, timer, duration; short selection, mode; PoolRecord64 *pool; int event, command; } LaunchState;
#define POOL (*(PoolRecord64 **)(data + 0x34))
/* Updates the launcher. In turn it waits for its trigger, fires projectiles on its timer, and holds the camera override while the hero is in its zone (PAL: 50 Hz timers). */
void oozla_launcher_update_pal(Moby *moby)
{
    LaunchState *state = moby->pvars;
    unsigned char *data = (unsigned char *)state;
    Vec4 point, target;
    int i, command;
    int *first_ids, *second_ids;
    switch (moby->state) {
    case 0:
        POOL = 0;
        for (i = 0; i < 2; i++) {
            if (state->first[i] == -1) {
                STUB_printf(g_str_launcher_debug_format, moby->oclass, moby->uid, i);
                moby_set_state(moby, 4, -1);
            }
            if (state->second[i] == -1) {
                STUB_printf(g_str_launcher_debug_format_alt, moby->oclass, moby->uid, i);
                moby_set_state(moby, 4, -1);
            }
        }
        if (moby->state == 0) moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->command) {
            g_moby_l01_table[*(int *)(data + 4) * 256 + 0xbc] = 1;
            *(int *)(data + 0x28) = 0;
            moby->command = 0;
            *(int *)(data + 0x3c) = 0;
            *(int *)(data + 0x2c) = (*(int *)(data + 0x24) * 5 + 2) / 6;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (fast_dec_word_timer((int *)(data + 0x28))) {
            command = g_launcher_command_table[*(int *)(data + 0x3c)];
            switch (command) {
            case 0: *(short *)(data + 0x30) = 0; *(short *)(data + 0x32) = 0; break;
            case 1: *(short *)(data + 0x30) = 1; *(short *)(data + 0x32) = 1; break;
            case 2: *(short *)(data + 0x32) = 1; *(short *)(data + 0x30) = 0; break;
            }
            {
                unsigned char *base = g_swamp_patrol_positions;
                int index;
                int selection = *(short *)(data + 0x30);
                (*(int *)(data + 0x3c))++;
                index = state->second[selection];
                qcopy_nc(&point, base + index * 128 + 0x30);
                qcopy_nc(&target, base + index * 128 + 0x70);
                moby_l01_spawn_child(moby, &point, &target, *(short *)(data + 0x32) + 0xa9e, *(short *)(data + 0x30));
            }
            {
                int duration = (*(int *)(data + 0) * 5 + 2) / 6;
                int trigger_index = *(int *)(data + 8);
                state->timer = duration;
                g_moby_l01_table[trigger_index * 256 + 0xbc] = 1;
            }
        }
        if (*(int *)(data + 0x28) < (*(int *)(data + 0) * 5 + 2) / 6 - 33)
            g_moby_l01_table[*(int *)(data + 8) * 256 + 0xbc] = 0;
        if (fast_dec_word_timer((int *)(data + 0x2c))) moby_set_state(moby, 3, -1);
        break;
    case 3:
        g_moby_l01_table[*(int *)(data + 4) * 256 + 0xbc] = 0;
        moby_set_byte_on_group(moby->group, 0);
        moby_set_state(moby, 1, -1);
        break;
    }
    if (moby->state == 2 && *(int *)(data + 0x38) != -1 && IsPointInCuboid(&g_hero.motion, *(int *)(data + 0x38))) {
        if (POOL == 0) {
            POOL = cam_alloc_override_slot(5);
            qzero((unsigned char *)POOL + 0x20);
            *(float *)((unsigned char *)POOL + 0x20) = -1.0f;
            POOL->f24 = 1;
            POOL->f4 = 6.0f;
            POOL->f26 = 1;
            POOL->f30 = 1;
        }
    } else if (POOL) {
        cam_end_override((unsigned char *)POOL);
        POOL = 0;
    }
}
