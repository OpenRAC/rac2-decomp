#include "common.h"
extern unsigned short *g_spawn_list_table[];
extern char *g_feltzin_target_mobys;
extern char *g_feltzin_enemy_table;
extern char *ref_L05_0037CEE0_0 __attribute__((sda));
extern char *ref_L05_0037CEE0_1 __attribute__((sda));
struct CountListCE {
    char pad[0x90];
    int count;
    int pad94, pad98;
    int list[1];
};
extern struct CountListCE g_feltzin_challenge_state;
extern float func_332C18(void);
extern void func_33B330(void *, float, float, float);
extern void func_306630(void *, void *, void *);
extern void func_306660(void *, void *, void *);
extern void func_306AD8(void *, void *, void *);
extern void func_3068F8(void *, void *, float);
extern int func_338168(void *, int);
/* Places every moby in this moby's group at a random point `radius` units from `center`. A point
   that lands inside one of the challenge's listed cuboids is pushed out of it; if it is still
   inside one, the group moby itself is moved to that cuboid's position. */
void moby_scatter_group_on_radius(char *moby, void *center, float radius)
{
    float offset[4], local_offset[4], pushed_offset[4];
    int member_index, i, j;
    unsigned short *entry;
    float angle_a, angle_b;
    char *cuboid;
    short entry_value;
    if (!g_spawn_list_table[*(unsigned char *)(moby + 0x21)])
        return;
    entry = g_spawn_list_table[*(unsigned char *)(moby + 0x21)];
    do {
        member_index = *entry & 0x7fff;
        angle_a = func_332C18();
        angle_b = func_332C18();
        func_33B330(offset, radius, angle_a, angle_b);
        func_306630(g_feltzin_target_mobys + member_index * 256 + 0x10, offset, center);
        for (i = 0; i < g_feltzin_challenge_state.count; i++) {
            if (func_338168(g_feltzin_target_mobys + member_index * 256 + 0x10, g_feltzin_challenge_state.list[i])) {
                cuboid = g_feltzin_enemy_table + g_feltzin_challenge_state.list[i] * 128;
                func_306660(local_offset, ref_L05_0037CEE0_0 + member_index * 256 + 0x10, cuboid + 0x30);
                local_offset[3] = 0;
                func_306AD8(pushed_offset, local_offset, cuboid + 0x40);
                func_3068F8(pushed_offset, pushed_offset, 1.05f);
                func_306AD8(pushed_offset, pushed_offset, cuboid);
                func_306630(g_feltzin_target_mobys + member_index * 256 + 0x10, pushed_offset, cuboid + 0x30);
                for (j = 0; j < g_feltzin_challenge_state.count; j++)
                    if (func_338168(g_feltzin_target_mobys + member_index * 256 + 0x10, g_feltzin_challenge_state.list[j]))
                        qcopy(moby + 0x10, ref_L05_0037CEE0_1 + g_feltzin_challenge_state.list[j] * 128 + 0x30);
            }
        }
        entry_value = *(short *)entry;
        entry++;
    } while (entry_value >= 0);
}
