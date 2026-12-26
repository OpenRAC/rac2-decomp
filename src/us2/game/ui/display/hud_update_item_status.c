/* func_US2_0034DBE0 (3,316 bytes): the USA v2.00 copy of func_0034CEA0 (src/game/gameplay/update_item_status_hud.c), the
 * weapon quick-select HUD. Hud.ammoIcon is followed by 0x10 more bytes and boltText is 0xB0, so
 * the fields after it move +0x20. The larger object also moves PRE's expression-hash
 * buckets: -frac2-gcse-hash-fp-59 and -frac2-gcse-hash-parm-91 (tools/compiler/transformers/
 * gcse_hash_fp_59.py, owner ruling of 14 November 2026) take the place of the v1.01 unit's fp-54
 * and parm-85 and give retail's spill-slot order. The v1.01 unit's FAKEMATCH sites are kept
 * (fakematches allowed in PAL and USA v2.00 functions, owner ruling of 14 November 2026).
 * The v1.01 header follows.
 */
#include "common.h"
#include "structs/ui_us2.h"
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

typedef struct {
    UiSprite ammoDigits[2];
    UiSprite ammoBar;
    char ammoText[0x1C];
    UiBar ammoIcon;
    char padAmmoIcon[0x10];
    UiIcon selectedIcon;
    UiSprite boltDigits[2];
    char boltText[0xB0];
    int *boltCount;
    UiSprite background;
    UiSprite alphaSource;
    UiSprite slotColors[8];
    UiSprite prompt;
    UiIcon slots[8];
    char pad7E4[4];
    char meter[0x404];
    UiKeyframes hideWidgets[6];
    UiMorph ammoWidgets[3];
    UiKeyframes middleWidget;
    UiMorph endAmmoWidget;
    UiMorph boltWidgets[4];
    char pad1444[8];
    UiKeyframes warningWidgets[2];
    int ammo, maxAmmo, ammoTimer, ammoHidden, boltTimer, boltHidden;
    int hideTimer, hidden, selectionMode, selected, boltMode, alternateBolts;
} Hud;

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

/* Updates the item status HUD: the radial menu slots, the selected item's icon, ammo and bolt counters, fading
   widgets and meter. (USA v2.00) */
void hud_update_item_status_us2(Hud *self)
{
    int x, y, color, bolt_count;
    int selX, selY, selColor;
    UiIcon *slotWidget;
    UiIcon *slotAlphaWidget;
    int selected, present;
    int previous, item, threshold, low;
    UIWord limit;
    UiBar *widget;
    float scale, width;
    UiMorph *ammo_widget_0;
    UiMorph *bolt;
    UIWord slotWord;
    self->alternateBolts = save_count_items_above_baseline();
    if (g_radial_menu_pages[0]) {
        int i;
        for (i = 0; i < 8; i++) {
            if (!g_radial_menu_pages[0]->slots[i].present)
            widget_set_visible(&self->slots[i], 0);
            else {
                widget_set_visible(&self->slots[i], 1);
                icon_set(&self->slots[i], g_radial_menu_pages[0]->slots[i].present, 0);
            }
            widget = (UiBar *)menu_return_object_unchanged(&g_ui[0]->hud) + i;
            widget_set_visible(widget, 0);
            /* FAKEMATCH: volatile x store + volatile D_001B18D4 load below keep the x/y/color zero stores ahead of the slot-table load (retail +0x114..+0x124) */
            *(volatile int *)&x = 0; y = 0; color = 0;
            shop_choose_item_colors((*(MenuSlots * volatile *)&g_radial_menu_pages[0])->slots[i].item, &x, &y, &color); /* FAKEMATCH: volatile load, see above */
            {
                UIColor *c = widget_get_colors(&self->slots[i]);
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
    if (self->selectionMode) selected = self->selected;
    else selected = weapon_get_usable_selected();
    selX = 0; selY = 0; selColor = 0;
    present = (&g_weapon_table[g_item_slot_to_record[selected]])->is_weapon;
    shop_choose_item_colors(selected, &selX, &selY, &selColor);
    widget_get_colors(&self->selectedIcon)->word = selColor;
    if (selected && present) {
        icon_set(&self->selectedIcon, (&g_weapon_table[g_item_slot_to_record[selected]])->icon, 0);
        if (!self->selectionMode)
        hud_show_ammo(self, (&g_weapon_table[g_item_slot_to_record[selected]])->icon, 10);
    }
    morph_update(self->ammoWidgets);
    morph_update(&self->ammoWidgets[1]);
    morph_update(&self->ammoWidgets[2]);
    keyframes_update(&self->middleWidget, 1);
    morph_update(&self->endAmmoWidget);
    meter_set_health(self->meter, g_hero.health.hp);
    {
        unsigned char state = g_hero.vehicle_mode;
        if (!state) goto heroFallback;
        if (state == 1)
        meter_set_max_health(self->meter, 4);
        else {
heroFallback:
            meter_set_max_health(self->meter, g_player_stats[0]);
        }
    }
    meter_update(self->meter);
    keyframes_update(self->hideWidgets, 1);
    keyframes_update(&self->hideWidgets[1], 1);
    keyframes_update(&self->hideWidgets[2], 1);
    keyframes_update(&self->hideWidgets[3], 1);
    keyframes_update(&self->hideWidgets[4], 1);
    {
        UIWord w = widget_get_colors(self->slots)->word;
        {
            int i;
            for (i = 1; i < 8; i++) {
                UIColor *c = widget_get_colors(&self->slots[i]);
                c->word = (c->word & 0xFFFFFF) | ((w >> 24) << 24);
            }
        }
    }
    keyframes_update(&self->hideWidgets[5], 1);
    slotWord = widget_get_colors(self->slotColors)->word;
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
                    UiSprite *w = &self->slotColors[previous];
                    /* FAKEMATCH: do { } while (0) adds loop notes, so flow counts the 0x70202080 register's refs at a deeper loop level; global then allocates it (s6) before `low`, as retail */
                    do { UIWord color = 0x70202080;
                    widget_get_colors(w)->word = color; } while (0);
                } else {
                    UIWord color = 0x60442D00;
                    widget_get_colors(&self->slotColors[previous])->word = color;
                }
            }
            {
                UIColor *c = widget_get_colors(&self->slotColors[previous]);
                c->word = (c->word & 0xFFFFFF) | ((slotWord >> 24) << 24);
            }
        }
    }
    {
        UIColor *c = widget_get_colors(&self->background);
        c->word = (c->word & 0xFFFFFF) | ((slotWord >> 24) << 24);
    }
    {
        UIWord promptAlpha = widget_get_colors(&self->alphaSource)->word & 0xFF000000;
        {
            UIColor *c = widget_get_colors(&self->prompt);
            c->word = (c->word & 0xFFFFFF) | promptAlpha;
        }
    }
    {
        UIWord alpha, alpha2;
        alpha = widget_get_colors(&self->ammoIcon)->word & 0xFF000000;
        alpha2 = widget_get_colors(&self->selectedIcon)->word & 0xFF000000;
        limit = widget_get_colors(self)->word & 0xFF000000;
        if (limit < alpha) alpha = limit;
        {
            UIColor *c = widget_get_colors(&self->ammoIcon);
            if (limit < alpha2) alpha2 = limit;
            c->word = (c->word & 0xFFFFFF) | alpha;
        }
        {
            UIColor *c = widget_get_colors(&self->selectedIcon);
            c->word = (c->word & 0xFFFFFF) | alpha2;
        }
    }
    bolt = self->boltWidgets;
    morph_update(bolt);
    morph_update(&self->boltWidgets[1]);
    morph_update(&self->boltWidgets[2]);
    morph_update(&self->boltWidgets[3]);
    if (self->ammoTimer && --self->ammoTimer == 0) { UiMorph *first_widget; if (!((first_widget = self->ammoWidgets)->running)) {
        morph_start_backward(first_widget, 0);
        morph_start_backward(&self->ammoWidgets[1], 0);
        morph_start_backward(&self->ammoWidgets[2], 0);
        keyframes_start(&self->middleWidget, -1);
        morph_start_backward(&self->endAmmoWidget, 0);
        self->ammoHidden = 1;
    } }
    if (self->boltTimer && --self->boltTimer == 0) if (!bolt->running) {
        morph_start_backward(bolt, 0);
        morph_start_backward(&self->boltWidgets[1], 0);
        morph_start_backward(&self->boltWidgets[2], 0);
        self->boltHidden = 1;
        morph_start_backward(&self->boltWidgets[3], 0);
    }
    if (self->hideTimer && --self->hideTimer == 0 && self->hidden != 1) {
        self->hidden = 1;
        widget_set_visible(&self->prompt, 0);
        keyframes_start(self->hideWidgets, -1);
        keyframes_start(&self->hideWidgets[1], -1);
        keyframes_start(&self->hideWidgets[2], -1);
        keyframes_start(&self->hideWidgets[3], -1);
        keyframes_start(&self->hideWidgets[4], -1);
        keyframes_start(&self->hideWidgets[5], -1);
        keyframes_set_speed(self->hideWidgets, g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->hideWidgets[1], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->hideWidgets[2], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->hideWidgets[3], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->hideWidgets[4], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
        keyframes_set_speed(&self->hideWidgets[5], g_is_pal_video[0] ? 0.14f : 0.11666667461395264f);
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
        *sprite_get_frame(&self->ammoBar) = width;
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
        *sprite_get_frame(self) = width;
        *sprite_get_frame(&self->ammoDigits[1]) = width;
        threshold = (int)((float)(&g_weapon_table[g_item_slot_to_record[selected]])->max_ammo * 0.1f);
        if (!threshold) threshold = 1;
        if (threshold < g_item_ammo_counts[selected]) low = 0;
        if (!g_item_ammo_counts[selected]) {
            keyframes_restart(self->warningWidgets);
            keyframes_restart(&self->warningWidgets[1]);
        }
        if (low) {
            keyframes_set_running(self->warningWidgets, 1);
            keyframes_set_running(&self->warningWidgets[1], 1);
        } else {
            keyframes_set_running(self->warningWidgets, 0);
            keyframes_set_running(&self->warningWidgets[1], 0);
            ammo_widget_0 = self->ammoWidgets;
            if (!ammo_widget_0->running) {
                UiMorph *ammo_widget_1 = &self->ammoWidgets[1];
                ammo_widget_0->time = 1.0f;
                ammo_widget_1->time = 1.0f;
                ammo_widget_0->running = 1;
                ammo_widget_1->running = 1;
                morph_update(ammo_widget_0);
                morph_update(ammo_widget_1);
            }
        }
    }
    keyframes_update(self->warningWidgets, 1);
    keyframes_update(&self->warningWidgets[1], 1);
    {UiMorph *first_ammo_widget = self->ammoWidgets;
    if (first_ammo_widget->running || !present) {
        UIWord alpha, alpha2;
        alpha = widget_get_colors(self)->word & 0xFF000000;
        alpha2 = widget_get_colors(&self->ammoDigits[1])->word & 0xFF000000;
        if (limit < alpha) alpha = limit;
        {
            UIColor *c = widget_get_colors(self);
            if (limit < alpha2) alpha2 = limit;
            c->word = (c->word & 0xFFFFFF) | alpha;
        }
        {
            UIColor *c = widget_get_colors(&self->ammoDigits[1]);
            c->word = (c->word & 0xFFFFFF) | alpha2;
        }
    }}
    bolt_count = *(self->boltMode ? &self->alternateBolts : self->boltCount);
    sprintf(self->boltText, g_str_count_format, bolt_count);
    {
        int count;
        count = func_001157AC(self->boltText) - 1;
        if (count > 6) count = 6;
        if (count < 0) count = 0;
        width = (float)count;
        *sprite_get_frame(self->boltDigits) = width;
        *sprite_get_frame(&self->boltDigits[1]) = width;
    }
    meter_update(self->meter);
}
