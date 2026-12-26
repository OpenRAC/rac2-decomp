#include "common.h"
#include "pvars/meteor_gun.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "enums/item_id.h"

typedef struct {
    char pad[0x54];
    float rate;
    char rest[0x88];
} Entry;
extern PadState g_pad_state;
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern char g_meteor_gun_muzzle[] __attribute__((sda));
extern void meteor_gun_draw_glow(void);
extern int fast_dec_word_timer(void *), fast_dec_float_timer(void *);
extern int weapon_spend_ammo(int, int), get_ammo(int);
extern void anim_start_blended_with_flags(char *, int, int, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern int AcquireEntitySlot(char *, int, void *);
extern unsigned char *level_get_slot_body(int, int);
extern void vec_clear_128(void *), matrix_mul_vec3(void *, void *, void *);
extern char *projectile_spawn_small_pal(char *, int, void *, void *);
extern void ref_L00_003EA540_00(void *, char *);

/* Updates the Meteor Gun weapon: fires a shot when the player presses the button and the gun is ready (PAL: 50 Hz). */
void meteor_gun_update_pal(Moby *self)
{
    float direction[4];
    int scratch[4];
    MeteorGunVars *vars = self->pvars;
    int ready = 1;
    char *shot;

    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown))
            ready = 0;
    } else {
        g_hero.weapon_cooldown = 33;
    }
    if (self->seq == self->next_seq &&
        (self->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(self, 1, 0, 2, 0);
    if ((int)g_hero.lock_target)
        *(int *)&g_hero.aim_target = (int)g_hero.lock_target;

    switch (self->state) {
    case 0:
        self->state = 1;
        vars->unk_0C = 0;
        vars->charge = 0;
        vars->shot_slot = AcquireEntitySlot(self, 0, scratch);
        *(int *)&vars->buffer = level_get_slot_body(self->oclass, vars->shot_slot);
        /* Fall through. */
    case 1:
        if (fast_dec_float_timer(vars) && ready && g_hero.items[0].ready_frames >= 19 &&
            (g_pad_state.held & g_hero.items[0].button_mask) &&
            !g_hero.item_use_locked && weapon_spend_ammo(-1, 1)) {
            vec_clear_128(direction);
            direction[1] = -1.0f;
            matrix_mul_vec3(direction, direction, self->rot_rows);
            moby_transform_joint_to_world(self, 0, g_meteor_gun_muzzle);
            shot = projectile_spawn_small_pal(self, vars->shot_slot, g_meteor_gun_muzzle, direction);
            PlayMobySound(0, 0, self);
            if (self->next_seq != 2)
                anim_start_blended_pal(self, 2, 0, 0);
            self->anim_speed = 2.0f;
            if (shot)
                *(char **)(shot + 0xB8) = self;
            {
                int selected = g_item_slot_to_record[ITEM_LAVA_GUN];
                Entry *entry = (Entry *)&g_weapon_l00_table[selected].is_weapon;
                *(float *)&vars->charge = 1.0f / entry->rate;
            }
        } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) &&
                   !get_ammo(-1) && !g_hero.item_use_locked) {
            PlayMobySound(2, 0, self);
        }
    }
    ref_L00_003EA540_00(meteor_gun_draw_glow, self);
}
