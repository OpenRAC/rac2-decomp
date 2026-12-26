#include "common.h"
#include "pvars/falling_object.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_flash_frame_counter MACRO_ADDR;
extern int g_aim_hit_result NOT_SDA;
extern float g_falling_object_rate __attribute__((sda));
extern Vec4 g_falling_object_vec __attribute__((sda));
extern char g_effect_color_params[] __attribute__((sda));
extern float func_0031CD58(void *, int, float);
extern int platform_is_player_inside_footprint(void *);
extern void func_002EF398(void *, void *, void *);
extern void func_0031D090(void *, void *, int, void *, float);
extern void func_0031D2B0(void *, void *);
extern float func_002EF078(void *, void *);
extern void func_00327FF8(void *, int, int, int, int, int, int, void *);
extern void func_003629B8(int, int, void *);
extern void func_002EEEE8(void *, void *, void *);
extern void func_00323370(void *, void *, void *, void *);
/* Updates the falling object: it drops to the ground, hurts the player if it lands on
   them, and wakes up when the player stays close for a while. */
void falling_l17_object_update(Moby *self) {
    Vec4 oldpos, delta;
    char collision[0x30];
    char *position;
    FallingObjectVars *data = self->pvars;
    float ground;
    if (data->unk_AC == 1) return;
    position = self->position;
    oldpos.q = *(VecQuad *)self->position;
    if (self->state == 0) {
        if (data->respawn_group != -1) {
            ground = func_0031CD58(position, 0, 0.5f);
            data->hit_moby = g_aim_hit_result;
            if (ground < self->position[2]) {
                data->fall_speed += g_falling_object_rate * 0.00027777778f;
                self->position[2] -= data->fall_speed;
            } else {
                data->fall_speed = 0;
                self->position[2] = ground;
            }
            if (platform_is_player_inside_footprint(self)) {
                func_002EF398(&delta, &g_falling_object_vec, self->rot_rows);
                func_0031D090(collision, self, 0x10001, &delta, 2.0f);
                func_0031D2B0(g_hero.moby, collision);
            }
        }
    }
    if (g_flash_frame_counter >= 31) {
        if (data->is_falling == 0 && data->shake_frames >= 51 &&
            func_002EF078(position, g_hero.motion.pos) < 15.0f && self->state == 0) {
            func_00327FF8(self, 0x931, 0, 0x931, 4, 6, 0, g_effect_color_params);
            func_003629B8(0, 0, self);
            self->state = 1;
            self->collision = 0;
            self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            return;
        } else if (data->is_falling) {
            data->is_falling = 0;
            data->shake_frames = 0;
        } else {
            data->shake_frames += 1;
        }
    }
    func_002EEEE8(&delta, position, &oldpos);
    func_00323370(&data->ride, &delta, self->rot, self->rot);
}
