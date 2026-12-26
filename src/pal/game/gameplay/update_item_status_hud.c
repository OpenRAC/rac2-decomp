/* func_PAL_0034F068 (3,316 bytes): the PAL copy of func_0034CEA0 (src/game/gameplay/update_item_status_hud.c), the
 * weapon quick-select HUD. Hud.ammoIcon is followed by 0x10 more bytes and boltText is 0xB0, so
 * the fields after it move +0x20 and the func_0034CAE8 argument is 8 instead of 10. The larger object also moves PRE's expression-hash
 * buckets: -frac2-gcse-hash-fp-59 and -frac2-gcse-hash-parm-91 (tools/compiler/transformers/
 * gcse_hash_fp_59.py, owner ruling of 14 November 2026) take the place of the v1.01 unit's fp-54
 * and parm-85 and give retail's spill-slot order. The v1.01 unit's FAKEMATCH sites are kept
 * (fakematches allowed in PAL and USA v2.00 functions, owner ruling of 14 November 2026).
 * The v1.01 header follows.
 */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
/* func_0034CEA0 (3,316 bytes, boot): the weapon quick-select HUD. A FAKEMATCH unit (owner ruling,
 * 13 November 2026; config/fakematch.tsv): three marked sites below. It builds with the switches of
 * tools/compiler/transformers/cea0_rules.py and earlier ones (config/cflags.txt;
 * docs/build/compiler-notes.md). */

typedef unsigned int UIWord;
typedef union { UIWord word; unsigned char bytes[4]; } UIColor;
typedef struct { int present; char pad[20]; int item; } MenuSlot;
typedef struct { MenuSlot *slots; } MenuSlots;
typedef struct { int present; unsigned char enabled; char pad5[0x37]; unsigned short icon; char pad3E[0x2E]; int capacity; char pad70[0x18]; unsigned short flags; char pad8A[4]; unsigned short maxAmmo; char pad90[0x50]; } ItemRecord;

typedef struct { char data[0x3C]; } Ui3C;
typedef struct { char data[0x48]; } Ui48;
typedef struct { char data[0x4C]; } Ui4C;
typedef struct { char pad00[0x10]; float value; char pad14[8]; int state; char pad20[0x68]; } Ui88;
typedef struct { char pad00[0x10]; float value; char pad14[8]; int state; char pad20[0x74]; } Ui94;
typedef struct {
    Ui4C ammoDigits[2];
    Ui4C ammoBar;
    char ammoText[0x1C];
    Ui48 ammoIcon;
    char padAmmoIcon[0x10];
    Ui3C selectedIcon;
    Ui4C boltDigits[2];
    char boltText[0xB0];
    int *boltCount;
    Ui4C background;
    Ui4C alphaSource;
    Ui4C slotColors[8];
    Ui4C prompt;
    Ui3C slots[8];
    char pad7E4[4];
    char meter[0x404];
    Ui88 hideWidgets[6];
    Ui94 ammoWidgets[3];
    Ui88 middleWidget;
    Ui94 endAmmoWidget;
    Ui94 boltWidgets[4];
    char pad1444[8];
    Ui88 warningWidgets[2];
    int ammo, maxAmmo, ammoTimer, ammoHidden, boltTimer, boltHidden;
    int hideTimer, hidden, selectionMode, selected, boltMode, alternateBolts;
} Hud;

extern MenuSlots *g_radial_menu_pages[] __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern int g_help_entry_state[], g_item_ammo_counts[];
extern int g_player_stats[] __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern char *g_resident_data_base[] __attribute__((sda));
extern float g_hud_ammo_scale_factor __attribute__((sda));
extern char g_str_hud_ammo_format[], g_str_count_format[];
extern int save_count_items_above_baseline(void);
extern void object_set_flag_value(void *, int);
extern UIColor *object_get_fourth_field(void *);
extern void hud_set_widget_value_pair(void *, int, int);
extern void *menu_return_object_unchanged(void *);
extern void shop_choose_item_colors(int, int *, int *, int *);
extern void object_set_first_pair(void *, int, int);
extern void meter_set_max(void *, int);
extern void meter_set_value(void *, int);
extern int weapon_get_usable_selected(void);
extern void menu_set_screen_value_restart_fades(void *, int, int);
extern void anim_step_morph(void *);
extern void anim_update_keyframe(void *, int);
extern void menu_set_first_field(void *, int);
extern void meter_set_value_start_timers(void *, int);
extern void meter_screen_update(void *);
extern void fade_start_backward(void *, int);
extern void fade_start_direction(void *, int);
extern void fade_set_speed(void *, float);
extern float *object_get_field_a(void *);
extern int sprintf(char *, const char *, ...);
extern int func_001157AC(const char *);
extern float fade_reset_amount(void *);
extern int fade_swap_field_28(void *, int);

/* Refreshes the weapon quick-select HUD every frame: slot icons and colors, ammo and bolt counts, fades and the auto-hide timers (PAL: 50 Hz fade speed). */
void update_item_status_hud_pal(Hud *self)
{
    int x, y, color, rgb;
    int sel_x, sel_y, sel_color;
    Ui3C *slot_widget;
    Ui3C *slot_alpha_widget;
    int selected, present;
    int previous, item, threshold, low;
    UIWord limit;
    Ui48 *widget;
    float scale, width;
    Ui94 *first_ammo;
    Ui94 *bolt;
    UIWord slot_word;
    self->alternateBolts = save_count_items_above_baseline();
    if (g_radial_menu_pages[0]) {
        int i;
        for (i = 0; i < 8; i++) {
            if (!g_radial_menu_pages[0]->slots[i].present)
            object_set_flag_value(&self->slots[i], 0);
            else {
                object_set_flag_value(&self->slots[i], 1);
                hud_set_widget_value_pair(&self->slots[i], g_radial_menu_pages[0]->slots[i].present, 0);
            }
            widget = (Ui48 *)menu_return_object_unchanged(g_resident_data_base[0] + 0x36F28) + i;
            object_set_flag_value(widget, 0);
            /* FAKEMATCH: volatile x store + volatile D_001B18D4 load below keep the x/y/color zero stores ahead of the slot-table load (retail +0x114..+0x124) */
            *(volatile int *)&x = 0; y = 0; color = 0;
            shop_choose_item_colors((*(MenuSlots * volatile *)&g_radial_menu_pages[0])->slots[i].item, &x, &y, &color); /* FAKEMATCH: volatile load, see above */
            {
                UIColor *c = object_get_fourth_field(&self->slots[i]);
                c->word = (c->word & 0xFF000000) | (color & 0xFFFFFF);
            }
            widget = (Ui48 *)menu_return_object_unchanged(g_resident_data_base[0] + 0x36F28) + i;
            object_set_flag_value(widget, 1);
            object_set_first_pair(widget, x, y);
            meter_set_max(widget, 100);
            meter_set_value(widget, 100);
            {
                ItemRecord *rec = ((ItemRecord *)&g_weapon_table[g_item_slot_to_record[g_radial_menu_pages[0]->slots[i].item]]);
                if (rec->present) {
                    int enabled = rec->enabled != 0;
                    int capacity = rec->capacity;
                    if (capacity || enabled) {
                        meter_set_max(widget, capacity);
                        if ((&g_weapon_table[g_item_slot_to_record[g_radial_menu_pages[0]->slots[i].item]])->xp_next > 0)
                            meter_set_value(widget, g_help_entry_state[g_radial_menu_pages[0]->slots[i].item] >> 5);
                    }
                }
            }
        }
    }
    if (self->selectionMode) selected = self->selected;
    else selected = weapon_get_usable_selected();
    sel_x = 0; sel_y = 0; sel_color = 0;
    present = (&g_weapon_table[g_item_slot_to_record[selected]])->is_weapon;
    shop_choose_item_colors(selected, &sel_x, &sel_y, &sel_color);
    object_get_fourth_field(&self->selectedIcon)->word = sel_color;
    if (selected && present) {
        hud_set_widget_value_pair(&self->selectedIcon, (&g_weapon_table[g_item_slot_to_record[selected]])->icon, 0);
        if (!self->selectionMode)
        menu_set_screen_value_restart_fades(self, (&g_weapon_table[g_item_slot_to_record[selected]])->icon, 8);
    }
    anim_step_morph(self->ammoWidgets);
    anim_step_morph(&self->ammoWidgets[1]);
    anim_step_morph(&self->ammoWidgets[2]);
    anim_update_keyframe(&self->middleWidget, 1);
    anim_step_morph(&self->endAmmoWidget);
    menu_set_first_field(self->meter, g_hero.health.hp);
    {
        unsigned char state = g_hero.vehicle_mode;
        if (!state) goto hero_fallback;
        if (state == 1)
        meter_set_value_start_timers(self->meter, 4);
        else {
hero_fallback:
            meter_set_value_start_timers(self->meter, g_player_stats[0]);
        }
    }
    meter_screen_update(self->meter);
    anim_update_keyframe(self->hideWidgets, 1);
    anim_update_keyframe(&self->hideWidgets[1], 1);
    anim_update_keyframe(&self->hideWidgets[2], 1);
    anim_update_keyframe(&self->hideWidgets[3], 1);
    anim_update_keyframe(&self->hideWidgets[4], 1);
    {
        UIWord w = object_get_fourth_field(self->slots)->word;
        {
            int i;
            for (i = 1; i < 8; i++) {
                UIColor *c = object_get_fourth_field(&self->slots[i]);
                c->word = (c->word & 0xFFFFFF) | ((w >> 24) << 24);
            }
        }
    }
    anim_update_keyframe(&self->hideWidgets[5], 1);
    slot_word = object_get_fourth_field(self->slotColors)->word;
    {
        int i;
        for (i = 0; i < 8; i++) {
            previous = i;
            previous--;
            if (previous < 0) previous = 7;
            if (g_radial_menu_pages[0] && g_radial_menu_pages[0]->slots[i].present) {
                MenuSlot *slot = &g_radial_menu_pages[0]->slots[i];
                ItemRecord *rec;
                item = slot->item;
                rec = ((ItemRecord *)&g_weapon_table[g_item_slot_to_record[item]]);
                if (rec->present && !g_item_ammo_counts[item] && rec->flags) {
                    Ui4C *w = &self->slotColors[previous];
                    /* FAKEMATCH: do { } while (0) adds loop notes, so flow counts the 0x70202080 register's refs at a deeper loop level; global then allocates it (s6) before `low`, as retail */
                    do { UIWord color = 0x70202080;
                    object_get_fourth_field(w)->word = color; } while (0);
                } else {
                    UIWord color = 0x60442D00;
                    object_get_fourth_field(&self->slotColors[previous])->word = color;
                }
            }
            {
                UIColor *c = object_get_fourth_field(&self->slotColors[previous]);
                c->word = (c->word & 0xFFFFFF) | ((slot_word >> 24) << 24);
            }
        }
    }
    {
        UIColor *c = object_get_fourth_field(&self->background);
        c->word = (c->word & 0xFFFFFF) | ((slot_word >> 24) << 24);
    }
    {
        UIWord prompt_alpha = object_get_fourth_field(&self->alphaSource)->word & 0xFF000000;
        {
            UIColor *c = object_get_fourth_field(&self->prompt);
            c->word = (c->word & 0xFFFFFF) | prompt_alpha;
        }
    }
    {
        UIWord alpha, alpha_2;
        alpha = object_get_fourth_field(&self->ammoIcon)->word & 0xFF000000;
        alpha_2 = object_get_fourth_field(&self->selectedIcon)->word & 0xFF000000;
        limit = object_get_fourth_field(self)->word & 0xFF000000;
        if (limit < alpha) alpha = limit;
        {
            UIColor *c = object_get_fourth_field(&self->ammoIcon);
            if (limit < alpha_2) alpha_2 = limit;
            c->word = (c->word & 0xFFFFFF) | alpha;
        }
        {
            UIColor *c = object_get_fourth_field(&self->selectedIcon);
            c->word = (c->word & 0xFFFFFF) | alpha_2;
        }
    }
    bolt = self->boltWidgets;
    anim_step_morph(bolt);
    anim_step_morph(&self->boltWidgets[1]);
    anim_step_morph(&self->boltWidgets[2]);
    anim_step_morph(&self->boltWidgets[3]);
    if (self->ammoTimer && --self->ammoTimer == 0) { Ui94 *ammo_widget_0; if (!((ammo_widget_0 = self->ammoWidgets)->state)) {
        fade_start_backward(ammo_widget_0, 0);
        fade_start_backward(&self->ammoWidgets[1], 0);
        fade_start_backward(&self->ammoWidgets[2], 0);
        fade_start_direction(&self->middleWidget, -1);
        fade_start_backward(&self->endAmmoWidget, 0);
        self->ammoHidden = 1;
    } }
    if (self->boltTimer && --self->boltTimer == 0) if (!bolt->state) {
        fade_start_backward(bolt, 0);
        fade_start_backward(&self->boltWidgets[1], 0);
        fade_start_backward(&self->boltWidgets[2], 0);
        self->boltHidden = 1;
        fade_start_backward(&self->boltWidgets[3], 0);
    }
    if (self->hideTimer && --self->hideTimer == 0 && self->hidden != 1) {
        self->hidden = 1;
        object_set_flag_value(&self->prompt, 0);
        fade_start_direction(self->hideWidgets, -1);
        fade_start_direction(&self->hideWidgets[1], -1);
        fade_start_direction(&self->hideWidgets[2], -1);
        fade_start_direction(&self->hideWidgets[3], -1);
        fade_start_direction(&self->hideWidgets[4], -1);
        fade_start_direction(&self->hideWidgets[5], -1);
        fade_set_speed(self->hideWidgets, g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        fade_set_speed(&self->hideWidgets[1], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        fade_set_speed(&self->hideWidgets[2], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        fade_set_speed(&self->hideWidgets[3], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        fade_set_speed(&self->hideWidgets[4], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        fade_set_speed(&self->hideWidgets[5], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
    }
    if (selected && present) {
        int count;
        if ((&g_weapon_table[g_item_slot_to_record[selected]])->xp_next > 0) {
            width = (float)(g_help_entry_state[selected] >> 5) / (float)(&g_weapon_table[g_item_slot_to_record[selected]])->xp_next;
            scale = g_hud_ammo_scale_factor * (0.5f - width * 0.5f);
            width *= 30.0f;
            scale = scale > 1.0f ? scale : 1.0f;
            width *= scale;
            width = width < 30.0f ? width : 30.0f;
        } else width = 30.0f;
        width = width > 0.0f ? width : 0.0f;
        *object_get_field_a(&self->ammoBar) = width;
        {
            int ammo = g_item_ammo_counts[selected];
            int max;
            self->ammo = ammo;
            low = 1;
            max = (&g_weapon_table[g_item_slot_to_record[selected]])->max_ammo;
            self->maxAmmo = max;
            sprintf(self->ammoText, g_str_hud_ammo_format, ammo, max);
        }
        count = func_001157AC(self->ammoText) - 3;
        if (count > 5) count = 5;
        if (count < 0) count = 0;
        width = (float)count;
        *object_get_field_a(self) = width;
        *object_get_field_a(&self->ammoDigits[1]) = width;
        threshold = (int)((float)(&g_weapon_table[g_item_slot_to_record[selected]])->max_ammo * 0.1f);
        if (!threshold) threshold = 1;
        if (threshold < g_item_ammo_counts[selected]) low = 0;
        if (!g_item_ammo_counts[selected]) {
            fade_reset_amount(self->warningWidgets);
            fade_reset_amount(&self->warningWidgets[1]);
        }
        if (low) {
            fade_swap_field_28(self->warningWidgets, 1);
            fade_swap_field_28(&self->warningWidgets[1], 1);
        } else {
            fade_swap_field_28(self->warningWidgets, 0);
            fade_swap_field_28(&self->warningWidgets[1], 0);
            first_ammo = self->ammoWidgets;
            if (!first_ammo->state) {
                Ui94 *second_ammo = &self->ammoWidgets[1];
                first_ammo->value = 1.0f;
                second_ammo->value = 1.0f;
                first_ammo->state = 1;
                second_ammo->state = 1;
                anim_step_morph(first_ammo);
                anim_step_morph(second_ammo);
            }
        }
    }
    anim_update_keyframe(self->warningWidgets, 1);
    anim_update_keyframe(&self->warningWidgets[1], 1);
    {Ui94 *ammo_widget_first = self->ammoWidgets;
    if (ammo_widget_first->state || !present) {
        UIWord alpha, alpha_2;
        alpha = object_get_fourth_field(self)->word & 0xFF000000;
        alpha_2 = object_get_fourth_field(&self->ammoDigits[1])->word & 0xFF000000;
        if (limit < alpha) alpha = limit;
        {
            UIColor *c = object_get_fourth_field(self);
            if (limit < alpha_2) alpha_2 = limit;
            c->word = (c->word & 0xFFFFFF) | alpha;
        }
        {
            UIColor *c = object_get_fourth_field(&self->ammoDigits[1]);
            c->word = (c->word & 0xFFFFFF) | alpha_2;
        }
    }}
    rgb = *(self->boltMode ? &self->alternateBolts : self->boltCount);
    sprintf(self->boltText, g_str_count_format, rgb);
    {
        int count;
        count = func_001157AC(self->boltText) - 1;
        if (count > 6) count = 6;
        if (count < 0) count = 0;
        width = (float)count;
        *object_get_field_a(self->boltDigits) = width;
        *object_get_field_a(&self->boltDigits[1]) = width;
    }
    meter_screen_update(self->meter);
}
