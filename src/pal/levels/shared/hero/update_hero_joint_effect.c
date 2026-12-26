#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Vector __attribute__((mode(TI)));
extern unsigned char g_unlocked_item_flags[] __attribute__((sda));
extern void func_002A0F48(char *);
extern void hero_queue_glow_draw_routine(void);
extern void moby_transform_joint_point(char *, int, char *);
extern void copy_matrix3x4(void *, void *);
extern float ApproachValue(float *, float, float);
extern float FastAddRotations(float, float);
extern int FastDecTimer(short *);
extern int PlayMobySound(int, int, char *);
extern float FastSin(float);
extern unsigned int FastTweenColor(unsigned int, unsigned int, float);

/* Create and pose the hero effect object, then advance and blend its colors. */
void UpdateHeroJointEffect_pal(void)
{
    float joint[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    float scale;
    unsigned int first;
    unsigned int second;
    unsigned int color;
    if (g_hero.antenna_moby == 0) {
        char *created;
        created = CreateMoby(0x4B4);
        g_hero.antenna_moby = created;
        if (created) {
            *(unsigned int *)(created + 0x78) = 0x801432D7;
            g_hero.antenna_glow_color = 0x301432D7;
            {
                char *placed = g_hero.antenna_moby;
                qcopy_nc(placed + 0x10, (Vector *)g_hero.motion.pos);
                qcopy_nc(placed + 0xF0, (Vector *)g_hero.motion.rot);
                *(short *)(placed + 0x32) = 0x40;
                g_hero.antenna_moby->in_view = 1;
                g_hero.antenna_moby->update_dist = 0;
                g_hero.antenna_moby->flags = 0;
                g_hero.antenna_moby->scale *= 1.7f;
                g_hero.antenna_moby->flags |= 0x10;
                func_002A0F48(g_hero.antenna_moby);
            }
        }
    }
    if ((g_hero.moby->flags ^ 1) & 1) {
        moby_transform_joint_to_world(g_hero.moby, 7, (char *)joint);
        qcopy((Vector *)g_hero.glow_pos[3], joint);
        hero_queue_glow_draw_routine();
        if (g_hero.antenna_moby) {
            moby_transform_joint_point(g_hero.moby, 7, (char *)matrix);
            qcopy_nc(g_hero.antenna_moby->position, matrix + 12);
            copy_matrix3x4(g_hero.antenna_moby->rot_rows, matrix);
            func_002A0F48(g_hero.antenna_moby);
            scale = 1.7f;
            if (g_unlocked_item_flags[3])
                scale = 3.1f;
            if (g_hero.antenna_flash_timer)
                scale *= 1.4f;
            ApproachValue(&g_hero.antenna_moby->scale, *(float *)(((char *)g_hero.antenna_moby->pclass) + 0x24) * scale, 0.02f);
        }
    }
    g_hero.glow_phase = FastAddRotations(g_hero.glow_phase, 0.059341207f);
    first = 0x281414C8;
    second = 0x1E00004B;
    if (!FastDecTimer((short *)&g_hero.antenna_flash_timer)) {
        g_hero.glow_phase = FastAddRotations(g_hero.glow_phase, 0.24434614f);
        switch (g_hero.antenna_flash_kind) {
        case 1: first = 0x2814C814; second = 0x1E004B00; break;
        case 2: first = 0x2814C8C8; second = 0x1E004B4B; break;
        case 3: first = 0x323232FA; second = 0x1E000078; break;
        case 4: first = 0x28F01414; second = 0x1E4B0000; break;
        }
        if (g_hero.antenna_flash_timer >= 41 && (g_hero.antenna_flash_timer & 1))
            PlayMobySound(g_hero.antenna_flash_kind + 16, 0, g_hero.moby);
    }
    color = FastTweenColor(first, second, FastSin(g_hero.glow_phase) * 0.5f + 0.5f);
    if (g_hero.antenna_moby)
        g_hero.antenna_moby->glow_color = FastTweenColor(g_hero.antenna_moby->glow_color, color, 0.120000005f);
    g_hero.antenna_glow_color = FastTweenColor(g_hero.antenna_glow_color, color, 0.120000005f);
}
