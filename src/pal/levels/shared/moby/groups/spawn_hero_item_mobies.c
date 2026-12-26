#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "enums/item_id.h"

extern void DeleteMoby(void *moby);
extern void anim_start_blended_pal(void *, int, int, int);
typedef struct {
    char pad0[6];
    unsigned char flag;
} HeroItemMobyClass;
typedef struct {
    Moby *moby;      
    Moby *other;     
    Moby *extra;     
    char pad0C[4];
    int buttonMask;          
    int respawnFrame;        
    unsigned char ammoFlag;  
    char pad19[0x24 - 0x19];
    int state;               
    int id;                  
    char pad2C[0x50 - 0x2C];
} HeroItemSlotView;
typedef struct {
    char pad0[0x1220];
    HeroItemSlotView slots[5];       
    char pad13B0[0x2290 - 0x13B0];
    Moby *heroMoby;      
    char pad2294[39];
    unsigned char itemFlag;      
    char pad22BC[12];
    int pendingItem;             
    char pad22CC[24];
    int selectedItem0;           
    char pad22E8[8];
    int selectedItem3;           
    char pad22F4[520];
    short packDisabled;          
} HeroItemsCreateState;
extern u8 g_item_slot_to_record[];
extern unsigned char g_player_stats[] __attribute__((sda));
extern int g_menu_choice_table[] __attribute__((sda));
extern int g_item_ammo_counts[];
extern int g_ring_animation_counter[] __attribute__((sda)), g_frame_l00_counter[] __attribute__((sda));
typedef struct {
    char pad0[0xA0];
    short joint;
    char padA2[14];
} HeroItemEase;
extern HeroItemEase g_hero_item_ease_table[];
typedef struct {
    char pad0[0x14];
    int object;
    int other;
    unsigned char flag;
    char pad1[0x71];
    unsigned short ammo;
    char pad2[0x50];
} HeroItemDefinition;
extern HeroItemDefinition g_weapon_l00_table[];
extern void SwitchCachedDiscAsset_pal(int);
extern Moby *CreateMoby(int);
extern void FastMemSet(void *, int, int);
extern char *tether_create_holder(int);
extern int g_ring_animation_counter[] __attribute__((sda));

/* Spawns the mobys for the hero's equipped item slots, releasing disabled slots. */
void SpawnHeroItemMobies_pal(void)
{
    Moby *moby;
    int disabled;

    if (!g_hero.items[0].moby && g_ring_animation_counter[0] > g_hero.items[0].respawn_frame &&
        (!g_hero.pending_item[0] || g_hero.pending_item[0] == g_hero.selected_item[0])) {
        int id = g_hero.selected_item[0];
        int saved, i;

        if (!id) {
            if (g_player_stats[8] || (saved = g_menu_choice_table[0]) == 0)
                id = 10;
            else
                id = saved;
        }
        SwitchCachedDiscAsset_pal((&g_weapon_l00_table[g_item_slot_to_record[id]])->object);
        for (i = 0; i < 3; i++) {
            FastMemSet(&g_hero_item_ease_table[i], 0, sizeof(HeroItemEase));
            g_hero_item_ease_table[i].joint = -1;
        }
        g_hero.items[0].item_id = id;
        moby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[id]])->object);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)(((Moby *)g_hero.moby))->light;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            g_hero.items[0].state = HERO_ITEM_READY;
            g_hero.items[0].moby = moby;
            *(unsigned char *)&g_hero.items[0].timer = 0;
            if ((&g_weapon_l00_table[g_item_slot_to_record[id]])->ammo && !g_item_ammo_counts[id])
                *(unsigned char *)&g_hero.items[0].timer = 255;
            if (id == 10) {
                g_hero.items[0].button_mask = 128;
                g_hero.items[0].state = HERO_ITEM_READY;
                anim_start_blended_pal(moby, 1, 0, 1);
            } else {
                g_hero.items[0].button_mask = 32;
            }
            g_hero.item_hands = (&g_weapon_l00_table[g_item_slot_to_record[g_hero.items[0].item_id]])->flag;
        }
    }

    if (!g_hero.items[3].moby) {
        int id = g_hero.selected_item[3];

        if (!id) {
            id = g_menu_choice_table[3];
            if (!id || id == 8 || id == 4) {
                id = g_player_stats[0x9] ? 3 : 2;
                if (id)
                    g_menu_choice_table[3] = id;
            }
        }
        g_hero.items[3].item_id = id;
        moby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[id]])->object);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)(((Moby *)g_hero.moby))->light;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            g_hero.items[3].state = HERO_ITEM_READY;
            g_hero.items[3].moby = moby;
            if (g_hero.pack_disabled)
                moby->flags |= 0x41;
            if (!g_hero.pack_disabled && (g_hero.items[3].item_id == ITEM_THRUSTER_PACK || g_hero.items[3].item_id == ITEM_LEVITATOR)) {
                tether_create_holder(0);
                tether_create_holder(1);
            }
        }
    }

    if (!g_hero.items[3].moby2) {
        moby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[ITEM_PLAIN_PACK]])->object);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)(((Moby *)g_hero.moby))->light;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            g_hero.items[3].state = HERO_ITEM_READY;
            g_hero.items[3].moby2 = moby;
            if (g_hero.pack_disabled)
                moby->flags |= 0x41;
        }
    }

    disabled = 0;
    if (*(short *)(g_player_stats + 0x18) == 4 || g_player_stats[0x49]
        || g_player_stats[0x42] || g_player_stats[0x4B] || g_player_stats[0x4A])
        disabled = 1;
    if (g_hero.items[2].moby && disabled) {
        DeleteMoby(g_hero.items[2].moby);
        g_hero.items[2].moby = 0;
    }
    if (!g_hero.items[2].moby && !disabled) {
        Moby *slotMoby;
        int id = g_menu_choice_table[2];

        if (!id)
            id = 47;
        g_hero.items[2].item_id = id;
        slotMoby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[id]])->object);
        if (slotMoby) {
            slotMoby->draw_dist = 32;
            slotMoby->in_view = 1;
            slotMoby->light = (long long)(((Moby *)g_hero.moby))->light;
            slotMoby->flags |= 2;
            slotMoby->update = 0;
            if (((HeroItemMobyClass *)slotMoby->pclass)->flag)
                slotMoby->metal_dist = 16;
            slotMoby->flags |= 0x800;
            g_hero.items[2].moby = slotMoby;
            g_hero.items[2].state = HERO_ITEM_READY;
        }
    }

    disabled = 0;
    if (*(short *)(g_player_stats + 0x18) == 4 || g_player_stats[0x49]
        || g_player_stats[0x42] || g_player_stats[0x4B] || g_player_stats[0x4A])
        disabled = 1;
    if (disabled) {
        if (g_hero.items[1].moby) {
            DeleteMoby(g_hero.items[1].moby);
            g_hero.items[1].moby = 0;
        }
        if (g_hero.items[1].moby2) {
            DeleteMoby(g_hero.items[1].moby2);
            g_hero.items[1].moby2 = 0;
        }
    }
    if (!g_hero.items[1].moby && !disabled) {
        if (g_frame_l00_counter[0] < 3)
            g_hero.items[1].item_id = g_menu_choice_table[1] = (*(short *)(g_player_stats + 0x24));
        else
            g_hero.items[1].item_id = g_menu_choice_table[1];
        if (!g_hero.items[1].item_id)
            g_hero.items[1].item_id = ITEM_GRINDBOOTS_52;
        moby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[g_hero.items[1].item_id]])->object);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)(((Moby *)g_hero.moby))->light;
            moby->update = 0;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            g_hero.items[1].moby = moby;
            g_hero.items[1].state = HERO_ITEM_READY;
        }
        moby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[g_hero.items[1].item_id]])->other);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)(((Moby *)g_hero.moby))->light;
            moby->update = 0;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            g_hero.items[1].moby2 = moby;
            g_hero.items[1].state = HERO_ITEM_READY;
        }
    }

    if (!g_hero.items[4].moby && g_player_stats[0xFD]) {
        Moby *slotMoby;

        slotMoby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[ITEM_MAPPER]])->object);
        g_hero.items[4].item_id = ITEM_MAPPER;
        if (slotMoby) {
            slotMoby->draw_dist = 32;
            slotMoby->in_view = 1;
            slotMoby->light = (long long)(((Moby *)g_hero.moby))->light;
            if (((HeroItemMobyClass *)slotMoby->pclass)->flag)
                slotMoby->metal_dist = 16;
            g_hero.items[4].moby = slotMoby;
            g_hero.items[4].state = HERO_ITEM_READY;
        }
    }
    if (!g_hero.items[4].moby2 && g_player_stats[0x12A]) {
        Moby *slotMoby;

        slotMoby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[ITEM_BOX_BREAKER]])->object);
        g_hero.items[4].item_id = ITEM_BOX_BREAKER;
        if (slotMoby) {
            slotMoby->draw_dist = 32;
            slotMoby->in_view = 1;
            slotMoby->light = (long long)(((Moby *)g_hero.moby))->light;
            g_hero.items[4].moby2 = slotMoby;
            g_hero.items[4].state = HERO_ITEM_READY;
        }
    }
    if (!((HeroItemsCreateState *)&g_hero)->slots[4].extra && g_player_stats[0xFF]) {
        Moby *slotMoby;

        slotMoby = CreateMoby((&g_weapon_l00_table[g_item_slot_to_record[ITEM_ARMOR_MAGNETIZER]])->object);
        g_hero.items[4].item_id = ITEM_ARMOR_MAGNETIZER;
        if (slotMoby) {
            slotMoby->draw_dist = 32;
            slotMoby->in_view = 1;
            slotMoby->light = (long long)(((Moby *)g_hero.moby))->light;
            *(Moby * *)((char *)&g_hero + 0x1368) = slotMoby;
            g_hero.items[4].state = HERO_ITEM_READY;
        }
    }
}

