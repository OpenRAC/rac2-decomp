/* func_0034CEA0 (3,316 bytes, boot): the weapon quick-select HUD. A FAKEMATCH unit (owner ruling,
 * 13 November 2026; config/fakematch.tsv): three marked sites below. It builds with the switches of
 * tools/compiler/transformers/cea0_rules.py and earlier ones (config/cflags.txt;
 * docs/build/compiler-notes.md). */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/ui.h"

typedef unsigned int UIWord;
typedef union { UIWord word; unsigned char bytes[4]; } UIColor;
typedef struct { int present; char pad[20]; int item; } MenuSlot;
typedef struct { MenuSlot *slots; } MenuSlots;
typedef struct { int present; unsigned char enabled; char pad5[0x37]; unsigned short icon; char pad3E[0x2E]; int capacity; char pad70[0x18]; unsigned short flags; char pad8A[4]; unsigned short maxAmmo; char pad90[0x50]; } ItemRecord;


extern MenuSlots *g_radial_menu_pages[] __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern int g_help_entry_state[], g_item_ammo_counts[];
extern int g_player_stats[] __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern float g_hud_ammo_scale_factor __attribute__((sda));
extern char g_str_hud_ammo_format[], g_str_count_format[];
extern int save_count_items_above_baseline(void);
extern void widget_set_visible(void *, int);
extern UIColor *widget_get_colors(void *);
extern void icon_set(void *, int, int);
extern void *menu_return_object_unchanged(void *);
extern void shop_choose_item_colors(int, int *, int *, int *);
extern void bar_set_fill_colors(void *, int, int);
extern void bar_set_max(void *, int);
extern void bar_set_value(void *, int);
extern int weapon_get_usable_selected(void);
extern void hud_show_ammo(void *, int, int);
extern void morph_update(void *);
extern void keyframes_update(void *, int);
extern void meter_set_health(void *, int);
extern void meter_set_max_health(void *, int);
extern void meter_update(void *);
extern void morph_start_backward(void *, int);
extern void keyframes_start(void *, int);
extern void keyframes_set_speed(void *, float);
extern float *sprite_get_frame(void *);
extern int sprintf(char *, const char *, ...);
extern int func_001157AC(const char *);
extern float keyframes_restart(void *);
extern int keyframes_set_running(void *, int);

/* Updates the item and bolt HUD every frame: slot icons and colors, the selected weapon and its ammo, fades and the bolt count. */
void UpdateItemStatusHud(UiHud *self)
{
    int x, y, color, boltValue;
    int selX, selY, selColor;
    UiIcon *slotWidget;
    UiIcon *slotAlphaWidget;
    int selected, present;
    int previous, item, threshold, low;
    UIWord limit;
    UiBar *widget;
    float scale, width;
    UiMorph *ammoWidgetA;
    UiMorph *bolt;
    UIWord slotWord;
    self->other_item_count = save_count_items_above_baseline();
    if (g_radial_menu_pages[0]) {
        int i;
        for (i = 0; i < 8; i++) {
            if (!g_radial_menu_pages[0]->slots[i].present)
            widget_set_visible(&self->ring_icons[i], 0);
            else {
                widget_set_visible(&self->ring_icons[i], 1);
                icon_set(&self->ring_icons[i], g_radial_menu_pages[0]->slots[i].present, 0);
            }
            widget = (UiBar *)menu_return_object_unchanged(&g_ui[0]->hud) + i;
            widget_set_visible(widget, 0);
            /* FAKEMATCH: volatile x store + volatile D_001B18D4 load below keep the x/y/color zero stores ahead of the slot-table load (retail +0x114..+0x124) */
            *(volatile int *)&x = 0; y = 0; color = 0;
            shop_choose_item_colors((*(MenuSlots * volatile *)&g_radial_menu_pages[0])->slots[i].item, &x, &y, &color); /* FAKEMATCH: volatile load, see above */
            {
                UIColor *c = widget_get_colors(&self->ring_icons[i]);
                c->word = (c->word & 0xFF000000) | (color & 0xFFFFFF);
            }
            widget = (UiBar *)menu_return_object_unchanged(&g_ui[0]->hud) + i;
            widget_set_visible(widget, 1);
            bar_set_fill_colors(widget, x, y);
            bar_set_max(widget, 100);
            bar_set_value(widget, 100);
            {
                ItemRecord *rec = ((ItemRecord *)&g_weapon_table[g_item_slot_to_record[g_radial_menu_pages[0]->slots[i].item]]);
                if (rec->present) {
                    int enabled = rec->enabled != 0;
                    int capacity = rec->capacity;
                    if (capacity || enabled) {
                        bar_set_max(widget, capacity);
                        if ((&g_weapon_table[g_item_slot_to_record[g_radial_menu_pages[0]->slots[i].item]])->xp_next > 0)
                            bar_set_value(widget, g_help_entry_state[g_radial_menu_pages[0]->slots[i].item] >> 5);
                    }
                }
            }
        }
    }
    if (self->has_fixed_weapon) selected = self->fixed_weapon;
    else selected = weapon_get_usable_selected();
    selX = 0; selY = 0; selColor = 0;
    present = (&g_weapon_table[g_item_slot_to_record[selected]])->is_weapon;
    shop_choose_item_colors(selected, &selX, &selY, &selColor);
    widget_get_colors(&self->weapon_icon)->word = selColor;
    if (selected && present) {
        icon_set(&self->weapon_icon, (&g_weapon_table[g_item_slot_to_record[selected]])->icon, 0);
        if (!self->has_fixed_weapon)
        hud_show_ammo(self, (&g_weapon_table[g_item_slot_to_record[selected]])->icon, 10);
    }
    morph_update(&self->ammo_panel_morph);
    morph_update(&self->ammo_frame_morph);
    morph_update(&self->ammo_label_morph);
    keyframes_update(&self->ammo_bar_fade, 1);
    morph_update(&self->weapon_icon_morph);
    meter_set_health(&self->meter, g_hero.health.hp);
    {
        unsigned char state = g_hero.vehicle_mode;
        if (!state) goto heroFallback;
        if (state == 1)
        meter_set_max_health(&self->meter, 4);
        else {
heroFallback:
            meter_set_max_health(&self->meter, g_player_stats[0]);
        }
    }
    meter_update(&self->meter);
    keyframes_update(&self->ring_slot_fade, 1);
    keyframes_update(&self->ring_slot_scale, 1);
    keyframes_update(&self->ring_frame_fade, 1);
    keyframes_update(&self->ring_frame_scale, 1);
    keyframes_update(&self->ring_icon_fade, 1);
    {
        UIWord w = widget_get_colors(self->ring_icons)->word;
        {
            int i;
            for (i = 1; i < 8; i++) {
                UIColor *c = widget_get_colors(&self->ring_icons[i]);
                c->word = (c->word & 0xFFFFFF) | ((w >> 24) << 24);
            }
        }
    }
    keyframes_update(&self->ring_show, 1);
    slotWord = widget_get_colors(self->ring_slots)->word;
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
                    UiSprite *w = (UiSprite *)&self->ring_slots[previous];
                    /* FAKEMATCH: do { } while (0) adds loop notes, so flow counts the 0x70202080 register's refs at a deeper loop level; global then allocates it (s6) before `low`, as retail */
                    do { UIWord color = 0x70202080;
                    widget_get_colors(w)->word = color; } while (0);
                } else {
                    UIWord color = 0x60442D00;
                    widget_get_colors(&self->ring_slots[previous])->word = color;
                }
            }
            {
                UIColor *c = widget_get_colors(&self->ring_slots[previous]);
                c->word = (c->word & 0xFFFFFF) | ((slotWord >> 24) << 24);
            }
        }
    }
    {
        UIColor *c = widget_get_colors(&self->ring_back);
        c->word = (c->word & 0xFFFFFF) | ((slotWord >> 24) << 24);
    }
    {
        UIWord promptAlpha = widget_get_colors(&self->ring_frame)->word & 0xFF000000;
        {
            UIColor *c = widget_get_colors(&self->ring_cursor);
            c->word = (c->word & 0xFFFFFF) | promptAlpha;
        }
    }
    {
        UIWord alpha, alpha2;
        alpha = widget_get_colors(&self->ammo_label)->word & 0xFF000000;
        alpha2 = widget_get_colors(&self->weapon_icon)->word & 0xFF000000;
        limit = widget_get_colors(self)->word & 0xFF000000;
        if (limit < alpha) alpha = limit;
        {
            UIColor *c = widget_get_colors(&self->ammo_label);
            if (limit < alpha2) alpha2 = limit;
            c->word = (c->word & 0xFFFFFF) | alpha;
        }
        {
            UIColor *c = widget_get_colors(&self->weapon_icon);
            c->word = (c->word & 0xFFFFFF) | alpha2;
        }
    }
    bolt = &self->bolt_panel_morph;
    morph_update(bolt);
    morph_update(&self->bolt_frame_morph);
    morph_update(&self->bolt_label_morph);
    morph_update(&self->bolt_icon_morph);
    if (self->ammo_timer && --self->ammo_timer == 0) { UiMorph *firstAmmoWidget; if (!((firstAmmoWidget = &self->ammo_panel_morph)->running)) {
        morph_start_backward(firstAmmoWidget, 0);
        morph_start_backward(&self->ammo_frame_morph, 0);
        morph_start_backward(&self->ammo_label_morph, 0);
        keyframes_start(&self->ammo_bar_fade, -1);
        morph_start_backward(&self->weapon_icon_morph, 0);
        self->ammo_hidden = 1;
    } }
    if (self->bolt_timer && --self->bolt_timer == 0) if (!bolt->running) {
        morph_start_backward(bolt, 0);
        morph_start_backward(&self->bolt_frame_morph, 0);
        morph_start_backward(&self->bolt_label_morph, 0);
        self->bolts_hidden = 1;
        morph_start_backward(&self->bolt_icon_morph, 0);
    }
    if (self->ring_timer && --self->ring_timer == 0 && self->ring_hidden != 1) {
        self->ring_hidden = 1;
        widget_set_visible(&self->ring_cursor, 0);
        keyframes_start(&self->ring_slot_fade, -1);
        keyframes_start(&self->ring_slot_scale, -1);
        keyframes_start(&self->ring_frame_fade, -1);
        keyframes_start(&self->ring_frame_scale, -1);
        keyframes_start(&self->ring_icon_fade, -1);
        keyframes_start(&self->ring_show, -1);
        keyframes_set_speed(&self->ring_slot_fade, g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->ring_slot_scale, g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->ring_frame_fade, g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->ring_frame_scale, g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->ring_icon_fade, g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->ring_show, g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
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
        *sprite_get_frame(&self->ammo_bar) = width;
        {
            int ammo = g_item_ammo_counts[selected];
            int max;
            self->ammo = ammo;
            low = 1;
            max = (&g_weapon_table[g_item_slot_to_record[selected]])->max_ammo;
            self->max_ammo = max;
            sprintf(self->ammo_text, g_str_hud_ammo_format, ammo, max);
        }
        count = func_001157AC(self->ammo_text) - 3;
        if (count > 5) count = 5;
        if (count < 0) count = 0;
        width = (float)count;
        *sprite_get_frame(self) = width;
        *sprite_get_frame(&self->ammo_frame) = width;
        threshold = (int)((float)(&g_weapon_table[g_item_slot_to_record[selected]])->max_ammo * 0.1f);
        if (!threshold) threshold = 1;
        if (threshold < g_item_ammo_counts[selected]) low = 0;
        if (!g_item_ammo_counts[selected]) {
            keyframes_restart(&self->low_ammo_color);
            keyframes_restart(&self->low_ammo_scale);
        }
        if (low) {
            keyframes_set_running(&self->low_ammo_color, 1);
            keyframes_set_running(&self->low_ammo_scale, 1);
        } else {
            keyframes_set_running(&self->low_ammo_color, 0);
            keyframes_set_running(&self->low_ammo_scale, 0);
            ammoWidgetA = &self->ammo_panel_morph;
            if (!ammoWidgetA->running) {
                UiMorph *ammoWidgetB = (UiMorph *)&self->ammo_frame_morph;
                ammoWidgetA->time = 1.0f;
                ammoWidgetB->time = 1.0f;
                ammoWidgetA->running = 1;
                ammoWidgetB->running = 1;
                morph_update(ammoWidgetA);
                morph_update(ammoWidgetB);
            }
        }
    }
    keyframes_update(&self->low_ammo_color, 1);
    keyframes_update(&self->low_ammo_scale, 1);
    {UiMorph *ammoWidget0 = &self->ammo_panel_morph;
    if (ammoWidget0->running || !present) {
        UIWord alpha, alpha2;
        alpha = widget_get_colors(self)->word & 0xFF000000;
        alpha2 = widget_get_colors(&self->ammo_frame)->word & 0xFF000000;
        if (limit < alpha) alpha = limit;
        {
            UIColor *c = widget_get_colors(self);
            if (limit < alpha2) alpha2 = limit;
            c->word = (c->word & 0xFFFFFF) | alpha;
        }
        {
            UIColor *c = widget_get_colors(&self->ammo_frame);
            c->word = (c->word & 0xFFFFFF) | alpha2;
        }
    }}
    boltValue = *(self->counts_other_items ? &self->other_item_count : self->bolt_count);
    sprintf(self->bolt_text, g_str_count_format, boltValue);
    {
        int count;
        count = func_001157AC(self->bolt_text) - 1;
        if (count > 6) count = 6;
        if (count < 0) count = 0;
        width = (float)count;
        *sprite_get_frame(&self->bolt_panel.base.position) = width;
        *sprite_get_frame(&self->bolt_frame) = width;
    }
    meter_update(&self->meter);
}
