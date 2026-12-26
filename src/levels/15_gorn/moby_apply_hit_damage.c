#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GornMobyApplyVars {
    /* 0x00 */ void *health;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ void *attached_part;
} GornMobyApplyVars;

/* Small-data unit: the bodies whose state lives at $gp-relative offsets. */

extern int g_challenge_menu_choice __attribute__((sda));
extern int g_cutscene_l15_started_flag __attribute__((sda));
extern int g_gorn_enabled_flag __attribute__((sda));

extern unsigned char g_gorn_challenge_vars[];
extern unsigned char g_weapon_l15_table[];

extern int func_80381310(int a0);
extern void func_80380770(int a0, void *a1);
extern void func_80383FB8(void);
extern void func_803807B0(void);

/* Publishes the level's frame budget: seeds the counters and points the stage at
   the record the factory returned, then runs the three stage hooks. */
/* func_L15_0042FD40 is defined in L15_0042FD40-g8.c. */

extern int g_challenge_completed_a __attribute__((sda));
extern int g_challenge_completed_b;
extern int g_challenge_completed_c;
extern int g_challenge_completed_d;
extern u8 g_sound_volume_slots[];

/* Copies the four clamped channel bytes into the render block's colour slots. */

extern char *moby_get_hit(char *a0, int a1, int a2);
extern void gfx_update_color_fade(char *a0, char *a1);
extern void gfx_start_color_fade(char *a0, char *a1);
extern int snd_play_from_class_bank(int index, int value, char *object, int kind);
/* The effect call is declared as returning int on purpose: its (unused) result
   stays in $v0, which is what keeps the $gp load below out of $v0. */
extern char *part_spawn_shockwave_burst(void *a0, void *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                             int a8, int a9, int a10, float f12);
extern void space_drop_random_bonus(char *a0, int a1, int a2);
extern int moby_is_in_use(char *a0);
extern void moby_release_from_group(char *a0);
extern void moby_reset_action_state(char *a0);

/* The moby's death timer: it ticks the stored time down and, once it reaches zero,
   fires the object's effect and takes the moby down, which it reports. */
int moby_l15_apply_hit_damage(Moby *obj, int flag)
{
    char *attached_part;
    float *health_ptr;
    char *hit_info;
    GornMobyApplyVars *vars;
    short class_id;
    int ret = 0;

    hit_info = moby_get_hit(obj, 0x230000, 0);
    obj->hit_slot = MOBY_NO_HIT;
    vars = obj->pvars;
    attached_part = vars->attached_part;
    health_ptr = vars->health;
    if (attached_part != 0) {
        gfx_update_color_fade(obj, attached_part);
    }
    if (hit_info != 0) {
        if (attached_part != 0) {
            *(unsigned char *)(attached_part + 7) = 0xFF;
            gfx_start_color_fade(obj, attached_part);
        }
        *health_ptr = *health_ptr - *(float *)(hit_info + 0x2C);
        class_id = obj->oclass;
        if (class_id != 0xB73 /* moby class 2931 */) {
            if (class_id == 0x1211 /* moby class 4625 */) {
                snd_play_from_class_bank(5, 0, obj, 0x1211);
            } else {
                snd_play_from_class_bank(0xD, 0, obj, 0xFBF);
            }
        }
        if (*health_ptr <= 0.0f) {
            *health_ptr = 0.0f;
            part_spawn_shockwave_burst(obj->position, 0, 0x32, 0x1E, 0x1E, 0x1E, 0x28, 1, 1, 0, 0, 0.75f);
            if (g_challenge_completed_a == 0) {
                space_drop_random_bonus(obj, 1, 0xF);
            } else {
                space_drop_random_bonus(obj, 0, 0xF);
            }
            if (moby_is_in_use(obj)) {
                moby_release_from_group(obj);
            }
            if (flag == 0) {
                moby_reset_action_state(obj);
            }
            ret = 1;
        }
    }
    return ret;
}
