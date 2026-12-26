#include "include_asm.h"

#include "common.h"
#include "pvars/color.h"
#include "structs/moby.h"

extern float FastAddRotations(float a0, float a1);
typedef struct {
    char pad_000[0x140];
    float x_140;
    float y_144;
    float z_148;
} Aimvec_F0b10;
extern Aimvec_F0b10 g_camera_l00_state;
extern Aimvec_F0b10 g_camera_l00_state;
extern void DeleteMoby(char *);
extern int IsPointInCuboid(void *, int);
extern float FastSin(float);
extern int FastTweenColor(int, int, float);
extern void func_L00_0036EF68(char *, int, int, int);
extern void ref_L00_003F3160_00(void *, void *);
extern void gfx_draw_lit_group_points(char *);
extern int g_tie_group_count __attribute__((sda));
extern unsigned short **g_level_reloc_record __attribute__((sda));
extern unsigned char *g_tie_table __attribute__((sda));
extern void DeleteMoby(char *a0);

/* A three-state object whose record (the pointer at +0x68) carries a group index at +0, two
   RGB triples and two RGBA quadruples as separate bytes, a packed colour at +0x10 and a few
   angle and flag words. State 0 arms it: an index outside the group table releases the object;
   otherwise the two angles are turned into radians, the byte triples are packed into the words
   at +0x14, +0x18, +0x30 and +0x34, and the object is handed to the binder with
   func_L00_003F3518 as its handler (state 2), or parked in state 1 when the word at +0x1C is set.
   State 1 steps the angle at +0xC and eases the colour at +0x10 towards one of the two packed
   colours; when it changed, its three bytes go to every entity of the group's id list. State 2
   re-binds the handler. The two stores of the byte at +0x30 sit in the arms of the select: the
   record's word at +0x68 either supplies its low byte or the object gets 0xFF. */
void color_l00_fade_update_pal(Moby *obj)
{
    ColorVars *vars = obj->pvars;
    int group;
    int prev_color;
    int stamp;
    int word_a, word_b;
    int target;
    float angle;
    unsigned short *group_list;
    unsigned char *tie;
    int r, g, b;

    switch (obj->state) {
    case 0:
        group = vars->group;
        if (group >= g_tie_group_count || g_level_reloc_record[group] == 0 || group == -1) {
            DeleteMoby(obj);
            return;
        }
        vars->angle_limit = vars->angle_limit * 0.017453294f;
        vars->angle_speed = vars->angle_speed * 0.0003490659f;
        vars->target_14 = vars->blue_a << 16 | vars->green_a << 8 | vars->red_a;
        vars->target_18 = vars->blue_b << 16 | vars->green_b << 8 | vars->red_b;
        if (vars->stamp != 0) {
            stamp = *(unsigned char *)&vars->stamp;
            obj->update_dist = stamp;
        } else {
            stamp = 0xFF;
            obj->update_dist = stamp;
        }
        if (vars->is_active != 0) {
            obj->state = 1;
            return;
        }
        word_a = vars->glow_alpha_a << 24 | vars->glow_blue_a << 16;
        word_a |= vars->glow_green_a << 8;
        word_a |= vars->glow_red_a;
        vars->color_a = word_a;
        word_b = vars->glow_alpha_b << 24 | vars->glow_blue_b << 16;
        word_b |= vars->glow_green_b << 8;
        word_b |= vars->glow_red_b;
        vars->color_b = word_b;
        if (vars->unk_40 == 0.0f && vars->unk_44 == 0.0f &&
            vars->unk_48 == 0.0f)
            vars->is_started = 1;
        ref_L00_003F3160_00((void *)gfx_draw_lit_group_points, obj);
        obj->state = 2;
        return;
    case 1:
        if (vars->cuboid_index != -1) {
            if (IsPointInCuboid(&g_camera_l00_state.x_140, vars->cuboid_index) == 0)
                return;
        }
        angle = FastAddRotations(vars->angle, vars->angle_speed);
        prev_color = vars->red;
        vars->angle = angle;
        if (vars->angle_limit != 0.0f) {
            target = vars->target_14;
            if (angle > vars->angle_limit)
                target = vars->target_18;
            vars->red = FastTweenColor(prev_color, target, 0.120000005f);
        } else {
            vars->red = FastTweenColor(vars->target_14, vars->target_18,
                                                FastSin(angle) * 0.5f + 0.5f);
        }
        if (vars->red == prev_color)
            return;
        group_list = g_level_reloc_record[vars->group];
        r = vars->red & 0xFF;
        g = (vars->red >> 8) & 0xFF;
        b = (vars->red >> 16) & 0xFF;
        for (; group_list != 0 && ((short)group_list[-1] >= 0 || group_list == g_level_reloc_record[vars->group]) &&
               (tie = g_tie_table + ((*group_list & 0x7FFF) << 5)) != 0;
             group_list++)
            func_L00_0036EF68((char *)tie, r, g, b);
        return;
    case 2:
        if (vars->cuboid_index == -1 ||
            IsPointInCuboid(&g_camera_l00_state.x_140, vars->cuboid_index) != 0)
            ref_L00_003F3160_00((void *)gfx_draw_lit_group_points, obj);
        return;
    }
}

