#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct {
    u8 pad0[0x14];
    u8 *target;
    f32 f18;
    f32 f1C;
    f32 f20;
} FollowVars;
extern u32 g_pad_pressed_flags;
extern unsigned int stub_empty(int);
extern unsigned int stub_empty_8(int, int);
extern void stub_empty_12(int, int, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern int CollLine(void *, void *, int, void *, void *);
extern void gfx_register_world_draw_callback(void (*)(char *), char *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern float fast_vec_dist(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern s32 swingshot_hook_spawn_pal(s32 arg0, f32 fparg0);
extern void gfx_draw_wavy_link_strip(char *);

/* Updates the Swingshot each frame. Its hook follows the hero's target, flies out to it, pulls the hero along, and lets go when the swing ends (PAL build). */
void swingshot_update_pal(Moby *self)
{
    FollowVars *data;
    u8 *vars;
    f32 dist;
    f32 delta[4];
    f32 hit_pos[4];

    if (g_hero.state.current == HERO_STATE_LOOK)
        stub_empty_8(0x1D, 1);
    data = self->pvars;
    if (data == 0)
        return;
    vars = 0;
    if (data->target == 0) {
        data->target = (u8 *)swingshot_hook_spawn_pal((s32)self, 0.96000004f);
        if (data->target == 0)
            goto have;
    }
    vars = *(u8 **)(data->target + 0x68);
have:
    if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer >= 2) {
        hud_add_moby_marker(self, 1.0f, 0xFF0000FF, 0, 0x24, 0.0f, -1, 90.0f, 4);
        if (g_hero.grapple_target_in_sight != 0 && g_hero.grapple_target != 0)
            hud_add_moby_marker(self, 1.4f, 0xFFFF0000, g_hero.grapple_target->position, 0x24, 0.0f, -1, 90.0f, 4);
        else if (g_hero.swing_target != 0)
            hud_add_moby_marker(self, 1.4f, 0xFFFF0000, g_hero.swing_target->position, 0x24, 0.0f, -1, 90.0f, 4);
    }

    switch (self->state) {
    case 0:
    case 1:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (self->next_seq != 1)
                anim_start_blended_pal(self, 1, 0, 8);
            self->state = 1;
        }
        if (data->target != 0) {
            u8 *t;
            moby_transform_joint_to_world(self, 0, data->target + 0x10);
            t = data->target;
            *(VecQuad *)(t + 0xC0) = *(VecQuad *)self->rot_rows;
            *(VecQuad *)(t + 0xD0) = *(VecQuad *)self->rot_rows[1];
            *(VecQuad *)(t + 0xE0) = *(VecQuad *)self->rot_rows[2];
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SHOOT || (g_hero.state.control_mode == HERO_MODE_GRIND && g_hero.grind_hook_flying != 0)) {
            if (vars != 0) {
                data->f20 = 0.28f;
                data->f1C = 1.0f;
                data->f18 = 0.0f;
                *(f32 *)(vars + 4) = 0.96000004f;
                if (self->next_seq != 3)
                    anim_start_blended_pal(self, 3, 0, 8);
                PlayMobySound(0, 0, (char *)self);
                self->state = 2;
            }
        } else if (g_hero.state.current == HERO_STATE_PULL_SHOOT) {
            if (vars != 0) {
                data->f20 = 0.28f;
                data->f1C = 1.0f;
                data->f18 = 0.0f;
                *(f32 *)(vars + 4) = 0.96000004f;
                if (self->next_seq != 3)
                    anim_start_blended_pal(self, 3, 0, 8);
                PlayMobySound(0, 0, (char *)self);
                self->state = 0xF;
            }
        } else if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING) {
            if (vars != 0) {
                f32 d = fast_vec_dist(g_hero.swing_target_moby->position, data->target + 0x10);
                int n = 6;
                if (g_hero.items[0].ready_frames <= 0x18)
                    n = 4;
                *(f32 *)(vars + 4) = d / (f32)n;
                data->f20 = 0.28f;
                data->f1C = 1.0f;
                data->f18 = 0.0f;
                if (self->next_seq != 3)
                    anim_start_blended_pal(self, 3, 0, 8);
                PlayMobySound(0, 0, (char *)self);
                self->state = 9;
            }
        }
        break;
    case 2:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        FastVecSub(delta, g_hero.grapple_target->position, data->target + 0x10);
        dist = *(f32 *)(vars + 4);
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (g_hero.state.control_mode == HERO_MODE_GRIND) {
            dist += g_hero.grind_speed;
        } else if ((g_hero.state.prev_control_mode == HERO_MODE_JUMP || g_hero.state.prev_control_mode == HERO_MODE_FALL) && g_hero.ground_distance > 2.0f) {
            dist = 0.96000004f;
        }
        qcopy(hit_pos, g_hero.motion.pos);
        hit_pos[2] += 0.5f;
        if (CollLine(hit_pos, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 0);
                stub_empty_12(stub_empty(0), 0, 12.0f);
            }
            self->state = 6;
        } else if (dist < fast_vec_dist(data->target + 0x10, g_hero.grapple_target->position)) {
            vec_scale_to_length(delta, delta, dist);
            FastVecAdd(data->target + 0x10, data->target + 0x10, delta);
        } else {
            qcopy(data->target + 0x10, g_hero.grapple_target->position);
            self->state = 3;
        }
        break;
    case 3:
        PlayMobySound(1, 0, (char *)self);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        qcopy(data->target + 0x10, g_hero.grapple_target->position);
        self->state = 4;
        break;
    case 4:
        moby_transform_joint_to_world(self, 0, delta);
        qcopy(delta, g_hero.motion.pos);
        delta[2] += 0.5f;
        if (CollLine(delta, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.air_frames != 0) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 1);
            }
            self->state = 6;
        } else {
            if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
                anim_start_blended_pal(self, 4, 0, 8);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
            data->f20 = data->f20 * 0.88f;
            data->f18 = data->f18 + 0.6981318f;
            if (data->f20 < 0.16800001f) {
                g_hero.grind_hook_flying = 0;
                if (data->target != 0 && fast_vec_dist(data->target + 0x10, g_hero.motion.pos) > 3.5f) {
                    if ((g_pad_pressed_flags & g_hero.items[0].button_mask) == 0) {
                        g_hero.swingshot_released = 1;
                        stub_empty_8(0, 0);
                        stub_empty_12(stub_empty(0), 0, 12.0f);
                        self->state = 6;
                    } else {
                        PlayMobySound(2, 0, (char *)self);
                        if (g_hero.grapple_hangs != 0) {
                            stub_empty_8(0x25, 1);
                        } else {
                            stub_empty_8(0x24, 1);
                        }
                        self->state = 5;
                    }
                } else {
                    stub_empty_8(0, 1);
                    self->state = 6;
                }
            }
        }
        break;
    case 5:
        qcopy(data->target + 0x10, g_hero.grapple_target->position);
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        data->f20 = data->f20 * 0.88f;
        data->f18 = data->f18 + 0.6981318f;
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_PULL && g_hero.state.current != HERO_STATE_GRAPPLE_HANG)
            self->state = 6;
        break;
    case 6:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        *(f32 *)(vars + 4) = 1.6000001f;
        self->state = 7;
        break;
    case 7:
        moby_transform_joint_to_world(self, 0, hit_pos);
        FastVecSub(delta, hit_pos, data->target + 0x10);
        dist = *(f32 *)(vars + 4);
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (dist < fast_vec_dist(data->target + 0x10, hit_pos)) {
            vec_scale_to_length(delta, delta, dist);
            FastVecAdd(data->target + 0x10, data->target + 0x10, delta);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        } else {
            qcopy(data->target + 0x10, hit_pos);
            if (self->next_seq != 1)
                anim_start_blended_pal(self, 1, 0, 8);
            self->state = 1;
        }
        break;
    case 9:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        FastVecSub(delta, g_hero.swing_target_moby->position, data->target + 0x10);
        if (*(f32 *)(vars + 4) < FastVecLength(delta)) {
            vec_scale_to_length(delta, delta, *(f32 *)(vars + 4));
            FastVecAdd(data->target + 0x10, data->target + 0x10, delta);
        } else {
            qcopy(data->target + 0x10, g_hero.swing_target_moby->position);
            self->state = 0xB;
            PlayMobySound(1, 0, (char *)self);
        }
        break;
    case 10:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        self->state = 0xB;
        break;
    case 11:
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        data->f20 = data->f20 * 0.27999997f;
        data->f18 = data->f18 + 0.6981318f;
        if (data->f20 < 0.16800001f) {
            g_hero.swing_hooked = 1;
            self->state = 0xC;
        }
        break;
    case 12:
        if (g_hero.swing_target_moby != 0)
            qcopy(data->target + 0x10, g_hero.swing_target_moby->position);
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        data->f20 = data->f20 * 0.27999997f;
        data->f18 = data->f18 + 0.6981318f;
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_SWING)
            self->state = 0xD;
        break;
    case 13:
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        *(f32 *)(vars + 4) = 1.6000001f;
        self->state = 0xE;
        break;
    case 14:
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        moby_transform_joint_to_world(self, 0, hit_pos);
        FastVecSub(delta, hit_pos, data->target + 0x10);
        if (*(f32 *)(vars + 4) < fast_vec_dist(data->target + 0x10, hit_pos)) {
            vec_scale_to_length(delta, delta, *(f32 *)(vars + 4));
            FastVecAdd(data->target + 0x10, data->target + 0x10, delta);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        } else {
            qcopy(data->target + 0x10, hit_pos);
            if (self->next_seq != 1)
                anim_start_blended_pal(self, 1, 0, 8);
            self->state = 1;
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING && vars != 0) {
            *(f32 *)(vars + 4) = fast_vec_dist(g_hero.swing_target_moby->position, data->target + 0x10) * 0.1f;
            data->f1C = 1.0f;
            data->f20 = 0.0f;
            data->f18 = 0.0f;
            if (self->next_seq != 3)
                anim_start_blended_pal(self, 3, 0, 8);
            self->state = 9;
        }
        break;
    case 15:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        qcopy(delta, g_hero.motion.pos);
        delta[2] += 0.5f;
        if (CollLine(delta, g_hero.pull_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 0);
                stub_empty_12(stub_empty(0), 0, 12.0f);
            }
            self->state = 0x13;
        } else {
            FastVecSub(hit_pos, g_hero.pull_target->position, data->target + 0x10);
            if (*(f32 *)(vars + 4) < FastVecLength(hit_pos)) {
                vec_scale_to_length(hit_pos, hit_pos, *(f32 *)(vars + 4));
                FastVecAdd(data->target + 0x10, data->target + 0x10, hit_pos);
            } else {
                qcopy(data->target + 0x10, g_hero.pull_target->position);
                self->state = 0x11;
                PlayMobySound(1, 0, (char *)self);
            }
        }
        break;
    case 16:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        self->state = 0x11;
        break;
    case 17:
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        data->f20 = data->f20 * 0.27999997f;
        data->f18 = data->f18 + 0.6981318f;
        if (data->f20 < 0.16800001f) {
            g_hero.pull_hook_landed = 1;
            self->state = 0x12;
        }
        break;
    case 18:
        if (g_hero.pull_target != 0)
            qcopy(data->target + 0x10, g_hero.pull_target->position);
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        data->f20 = data->f20 * 0.27999997f;
        data->f18 = data->f18 + 0.6981318f;
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        if (g_hero.state.control_mode != HERO_MODE_PULL)
            self->state = 0x13;
        break;
    case 19:
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        *(f32 *)(vars + 4) = 1.6000001f;
        self->state = 0x14;
        break;
    case 20:
        if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 4)
            anim_start_blended_pal(self, 4, 0, 8);
        moby_transform_joint_to_world(self, 0, hit_pos);
        FastVecSub(delta, hit_pos, data->target + 0x10);
        if (*(f32 *)(vars + 4) < fast_vec_dist(data->target + 0x10, hit_pos)) {
            vec_scale_to_length(delta, delta, *(f32 *)(vars + 4));
            FastVecAdd(data->target + 0x10, data->target + 0x10, delta);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)self);
        } else {
            qcopy(data->target + 0x10, hit_pos);
            if (self->next_seq != 1)
                anim_start_blended_pal(self, 1, 0, 8);
            self->state = 1;
        }
        if (g_hero.state.control_mode == HERO_MODE_PULL && vars != 0) {
            *(f32 *)(vars + 4) = fast_vec_dist(g_hero.pull_target->position, data->target + 0x10) * 0.1f;
            data->f1C = 1.0f;
            data->f20 = 0.0f;
            data->f18 = 0.0f;
            if (self->next_seq != 3)
                anim_start_blended_pal(self, 3, 0, 8);
            self->state = 0xF;
        }
        break;
    case 21:
    default:
        break;
    }
}
