#include "names.h"
/* func_L00_003A3F30: firing effect and input-controlled cooldown. HeroView fields go through the
 * union view. Its own unit for -g: the line label before the cooldown division gives retail's
 * pre-div.s nop. */
#include "common.h"
#include "pvars/seeker_gun.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
typedef union { u8 b[0x2600]; s16 h[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; char *ptr[0x980]; } HeroView;
#define PAD ((HeroView *)D_00138180)
extern PadState g_pad_state;
extern float g_seeker_gun_speed_scale __attribute__((sda));
extern float g_weapon_effect_scale NOT_SDA;
extern int g_seeker_gun_fire_held;
extern unsigned char g_seeker_weapon_index[];
typedef struct { char prefix[0x54]; float fireRate; char tail[0x88]; } WeaponEntry;
extern WeaponRow g_weapon_l00_table[];
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern void ReleaseDeadOrExpiredSlots(void *);
extern s32 hero_l00_set_move_state(int, int);
extern int get_ammo(int);
extern void hud_add_moby_marker(void *, unsigned int, int, int, int, int, float, float, float);
extern int fast_dec_word_timer(void *);
extern int fast_dec_float_timer(void *);
extern int weapon_spend_ammo(int, int);
extern int PlayMobySound(int, int, char *);
extern char *hero_fire_effect_from_facing(void *, void *);

/* Update the firing effect and its input-controlled cooldown. */
/* Per-frame update for the Seeker Gun moby: plays the firing effect and sets the cooldown from the fire button. */
void seeker_gun_update(Moby *moby)
{
    float position[4];
    SeekerGunVars *cooldown = moby->pvars;
    int ready;
    if (moby->state == 0)
        moby->state = 1;
    if (moby->seq == moby->next_seq &&
        (moby->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    ReleaseDeadOrExpiredSlots(g_hero.moby);
    moby->scale = moby->pclass->scale * g_seeker_gun_speed_scale;
    g_weapon_effect_scale = 0.1f;
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_l00_set_move_state(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        unsigned int color;
        if (cooldown->charge > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else
            color = 0x600FFF0F;
        hud_add_moby_marker(moby, color, 0, 0x27, -1, 4, 2.0f, 0.0f, 90.0f);
    }
    if (g_hero.lock_target)
        g_hero.aim_target = g_hero.lock_target;
    ready = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (fast_dec_word_timer(&g_hero.weapon_cooldown) == 0)
            ready = 0;
    } else
        g_hero.weapon_cooldown = 40;
    if (fast_dec_float_timer(cooldown) && !g_hero.item_use_locked &&
        (g_pad_state.held & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames > 22 && ready) {
        if (weapon_spend_ammo(-1, 1)) {
            char *effect;
            g_seeker_gun_fire_held = 1;
            moby_transform_joint_to_world(moby, 0, (char *)position);
            PlayMobySound(1, 0, moby);
            anim_start_blended_with_flags(moby, 2, 0, 2, 0);
            effect = hero_fire_effect_from_facing(position, moby);
            if (effect)
                *(char **)(effect + 0xB8) = moby;
        } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_seeker_gun_fire_held == 1) {
            PlayMobySound(0, 0, moby);
            g_seeker_gun_fire_held = 0;
        }
        {
            WeaponEntry *entry = (WeaponEntry *)&g_weapon_l00_table[g_seeker_weapon_index[0]].is_weapon;
            cooldown->charge = 1.0f / entry->fireRate;
        }
    }
}
