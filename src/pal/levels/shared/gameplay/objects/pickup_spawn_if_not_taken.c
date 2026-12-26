/* func_PAL_L05_00432530, the PAL copy of func_L05_0042C928: the same C, where 0.00029088825f
   becomes 0.0003490659f; func_L01_00397950 becomes func_PAL_L01_0039AD60. */
#include "include_asm.h"
#include "names.h"
#include "common.h"
#include "structs/moby.h"

typedef struct ListMoby {
    char pad0[0x28];
    struct ListMoby *next;
    char pad2C[0x7E];
    short oclass;
} ListMoby;
extern u8 g_level_progress_flags[] MACRO_ADDR;
extern int g_current_map_index_word;
extern char *g_hero_moby NOT_SDA;
extern float g_collectible_spin_x __attribute__((sda));
extern float g_collectible_spin_y __attribute__((sda));
extern float g_collectible_spin_z __attribute__((sda));
extern ListMoby *g_pickup_first_moby __attribute__((sda));
extern ListMoby *g_moby_l05_list_head;
extern float math_random_angle(void);
extern void moby_init_randomized_vars_pal(char *a0);
extern void set_moby_color(char *a0, s32 a1, s32 a2, s32 a3);

/* Creates a collectible of class 0x126C at a position, unless that one has already been collected (PAL). */
char *pickup_spawn_if_not_taken_pal(float *pos, u32 kind, s32 a2, s32 a3)
{
    Moby *moby;
    char *vars;
    ListMoby *p;
    u8 *collected = g_level_progress_flags;

    if (kind >= 4 || collected[kind + (g_current_map_index_word << 2)] != 0)
        return 0;
    moby = CreateMoby(0x126C);
    if (moby != 0) {
        float x, y, z, r;

        vars = moby->pvars;
        moby->light = *(long *)(g_hero_moby + 0x38);
        qcopy(moby->position, pos);
        moby->draw_dist = 0x40;
        moby->update_dist = 0x40;
        moby->in_view = 1;
        *(u32 *)vars = kind;
        qcopy(vars + 0x10, moby->position);
        *(float *)(vars + 0x1C) = moby->rot[2];
        moby->rot[0] = math_random_angle();
        moby->rot[1] = math_random_angle();
        moby->rot[2] = math_random_angle();
        r = math_random_angle();
        x = g_collectible_spin_x;
        y = g_collectible_spin_y;
        z = g_collectible_spin_z;
        moby->rot[3] = r;
        *(s32 *)(vars + 8) = a3;
        *(s32 *)(vars + 4) = a2;
        x *= 0.0003490659f;
        y *= 0.0003490659f;
        z *= 0.0003490659f;
        *(float *)(vars + 0x60) = z;
        *(float *)(vars + 0x68) = x;
        *(float *)(vars + 0x64) = y;
        moby->state = 1;
        moby_init_randomized_vars_pal(moby);
        set_moby_color(moby, 0x82, 0x82, 0x82);
        if (g_pickup_first_moby == 0) {
            for (p = g_moby_l05_list_head; p != 0; p = p->next) {
                if (p->oclass == 0xFBF)
                    g_pickup_first_moby = p;
            }
        }
    }
    return moby;
}
