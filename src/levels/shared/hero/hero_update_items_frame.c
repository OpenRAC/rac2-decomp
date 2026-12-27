#include "common.h"
#include "missions.h"
#include "globals/player_stats.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/ui.h"
#include "globals/hero_item_ease_entry.h"
#include "structs/hero.h"
#include "enums/cheat.h"
#include "enums/item_id.h"
#include "structs/hero_item_definition.h"
extern Hero g_hero;

extern void cam_scale_view_space_height(void *dst, void *src, float k);
extern void cam_set_view_space_height(void *dst, void *src, float k);

extern void cancel_hero_item_animation(void);
extern void UpdateHeroSlotCallbacks(void);
extern void hero_hide_mobys(void);
extern void hero_stop_slot_sounds(void);
extern void hero_update_collision_capsule(void);
extern void hero_clear_queued_anim(void);
extern int hero_set_move_state_l00(int, int);
extern char g_str_timed_state_text_a[];
extern char g_str_timed_state_text_b[];
extern char g_str_timed_state_text_c[];

extern void update_hero_item_slot_animation_blends(void);

extern void update_hero_held_items_and_orientation(void);

extern void hero_update_status_icon_overlay(void);

typedef float MatrixRow[4];

extern char g_hero_state_slot_chars[];

extern char g_hero_vector_block[];

extern char g_hero_zero_vector[] __attribute__((sda));

extern void hero_clear_speeds(void);

extern void cam_scale_view_space_sideways(int, int);

extern void cam_set_view_space_vector_length(int, int);

extern u8 g_hero_state_byte_view[];

typedef struct { u8 prefix[0xc38]; f32 plane; f32 depth; } GornFloatInterval64;

typedef struct {
    Vec4f r[4];
} M4;

extern Vec4f g_hero_position_vectors[];

extern void func_L00_002B3DC0_1(float, float, float);

extern char g_hero_steer_block[];

extern Vec4f g_hero_state_vectors[];

typedef struct {
    char pad0[6];
    unsigned char flag;
} HeroItemMobyClass;

/* One of the hero's item slots, 0x50 bytes each. */
typedef struct {
    Moby *moby;     /* 0x00 */
    Moby *other;    /* 0x04 */
    Moby *extra;    /* 0x08 */
    char pad0C[4];
    int buttonMask;         /* 0x10 */
    int respawnFrame;       /* 0x14 */
    unsigned char ammoFlag; /* 0x18 */
    char pad19[0x24 - 0x19];
    int state;              /* 0x24 */
    int id;                 /* 0x28 */
    char pad2C[0x50 - 0x2C];
} OwnHeroItemSlot;

typedef struct {
    char pad0[0x1220];
    OwnHeroItemSlot slots[5];      /* 0x1220 */
    char pad13B0[0x2290 - 0x13B0];
    Moby *heroMoby;     /* 0x2290 */
    char pad2294[39];
    unsigned char itemFlag;     /* 0x22BB */
    char pad22BC[12];
    int pendingItem;            /* 0x22C8 */
    char pad22CC[24];
    int selectedItem0;          /* 0x22E4 */
    char pad22E8[8];
    int selectedItem3;          /* 0x22F0 */
    char pad22F4[520];
    short packDisabled;         /* 0x24FC */
} HeroItemsCreateState;
extern HeroItemsCreateState D_00189E20_items;
extern unsigned char g_item_slot_to_record[];
extern PlayerStats g_player_stats __attribute__((sda));
extern int g_chosen_items[] __attribute__((sda));
extern int g_item_ammo_counts[];
extern int g_play_frame_count_l00[] __attribute__((sda)), g_level_frame_count_l00[] __attribute__((sda));
extern HeroItemEaseEntry g_hero_item_eases[];
extern HeroItemDefinition g_weapon_table_l00[];
extern char *tether_create_holder(int);

/* calls three measured no-argument functions in sequence */
/* Runs the three per-frame hero item updates one after another. */
void hero_update_items_frame(void) {
 update_hero_item_slot_animation_blends();
 update_hero_held_items_and_orientation();
 hero_update_status_icon_overlay();
}

#define ITEM_DEF(id) (&D_L00_00262570[g_item_slot_to_record[id]])
#define HERO_ITEMS (&D_00189E20_items)

/* Spawns the mobys for the hero's equipped item slots, releasing disabled slots. */
void SpawnHeroItemMobies(void)
{
    Moby *moby;
    int disabled;

    if (!HERO_ITEMS->slots[0].moby && g_play_frame_count_l00[0] > HERO_ITEMS->slots[0].respawnFrame &&
        (!HERO_ITEMS->pendingItem || HERO_ITEMS->pendingItem == HERO_ITEMS->selectedItem0)) {
        int id = HERO_ITEMS->selectedItem0;
        int saved, i;

        if (!id) {
            if (g_player_stats.holds_wrench || (saved = g_chosen_items[0]) == 0)
                id = 10;
            else
                id = saved;
        }
        SwitchCachedDiscAsset(ITEM_DEF(id)->object);
        for (i = 0; i < 3; i++) {
            FastMemSet(&g_hero_item_eases[i], 0, sizeof(HeroItemEaseEntry));
            g_hero_item_eases[i].joint = -1;
        }
        HERO_ITEMS->slots[0].id = id;
        moby = CreateMoby(ITEM_DEF(id)->object);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)HERO_ITEMS->heroMoby->light;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            HERO_ITEMS->slots[0].state = 2;
            HERO_ITEMS->slots[0].moby = moby;
            HERO_ITEMS->slots[0].ammoFlag = 0;
            if (ITEM_DEF(id)->ammo && !g_item_ammo_counts[id])
                HERO_ITEMS->slots[0].ammoFlag = 255;
            if (id == ITEM_WRENCH) {
                HERO_ITEMS->slots[0].buttonMask = 128;
                HERO_ITEMS->slots[0].state = 2;
                anim_start_blended(moby, 1, 0, 1);
            } else {
                HERO_ITEMS->slots[0].buttonMask = 32;
            }
            HERO_ITEMS->itemFlag = ITEM_DEF(HERO_ITEMS->slots[0].id)->flag;
        }
    }

    if (!HERO_ITEMS->slots[3].moby) {
        int id = HERO_ITEMS->selectedItem3;

        if (!id) {
            id = g_chosen_items[3];
            if (!id || id == ITEM_LEVITATOR || id == ITEM_HYDRO_PACK) {
                id = g_player_stats.has_thruster_pack ? 3 : 2;
                if (id)
                    g_chosen_items[3] = id;
            }
        }
        HERO_ITEMS->slots[3].id = id;
        moby = CreateMoby(ITEM_DEF(id)->object);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)HERO_ITEMS->heroMoby->light;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            HERO_ITEMS->slots[3].state = 2;
            HERO_ITEMS->slots[3].moby = moby;
            if (HERO_ITEMS->packDisabled)
                moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            if (!HERO_ITEMS->packDisabled && (HERO_ITEMS->slots[3].id == 3 || HERO_ITEMS->slots[3].id == 8)) {
                tether_create_holder(0);
                tether_create_holder(1);
            }
        }
    }

    if (!HERO_ITEMS->slots[3].other) {
        moby = CreateMoby(ITEM_DEF(1)->object);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)HERO_ITEMS->heroMoby->light;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            HERO_ITEMS->slots[3].state = 2;
            HERO_ITEMS->slots[3].other = moby;
            if (HERO_ITEMS->packDisabled)
                moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
    }

    disabled = 0;
    if (g_player_stats.armor == 4 || *(u8 *)&g_player_stats.cheats[9]
        || *(u8 *)&g_player_stats.cheats[CHEAT_2] || *(u8 *)&g_player_stats.cheats[11] || *(u8 *)&g_player_stats.cheats[10])
        disabled = 1;
    if (HERO_ITEMS->slots[2].moby && disabled) {
        DeleteMoby(HERO_ITEMS->slots[2].moby);
        HERO_ITEMS->slots[2].moby = 0;
    }
    if (!HERO_ITEMS->slots[2].moby && !disabled) {
        Moby *slotMoby;
        int id = g_chosen_items[2];

        if (!id)
            id = 47;
        HERO_ITEMS->slots[2].id = id;
        slotMoby = CreateMoby(ITEM_DEF(id)->object);
        if (slotMoby) {
            slotMoby->draw_dist = 32;
            slotMoby->in_view = 1;
            slotMoby->light = (long long)HERO_ITEMS->heroMoby->light;
            slotMoby->flags |= MOBY_NO_UPDATE;
            slotMoby->update = 0;
            if (((HeroItemMobyClass *)slotMoby->pclass)->flag)
                slotMoby->metal_dist = 16;
            slotMoby->flags |= 0x800;
            HERO_ITEMS->slots[2].moby = slotMoby;
            HERO_ITEMS->slots[2].state = 2;
        }
    }

    disabled = 0;
    if (g_player_stats.armor == 4 || *(u8 *)&g_player_stats.cheats[9]
        || *(u8 *)&g_player_stats.cheats[CHEAT_2] || *(u8 *)&g_player_stats.cheats[11] || *(u8 *)&g_player_stats.cheats[10])
        disabled = 1;
    if (disabled) {
        if (HERO_ITEMS->slots[1].moby) {
            DeleteMoby(HERO_ITEMS->slots[1].moby);
            HERO_ITEMS->slots[1].moby = 0;
        }
        if (HERO_ITEMS->slots[1].other) {
            DeleteMoby(HERO_ITEMS->slots[1].other);
            HERO_ITEMS->slots[1].other = 0;
        }
    }
    if (!HERO_ITEMS->slots[1].moby && !disabled) {
        if (g_level_frame_count_l00[0] < 3)
            HERO_ITEMS->slots[1].id = g_chosen_items[1] = g_player_stats.second_item;
        else
            HERO_ITEMS->slots[1].id = g_chosen_items[1];
        if (!HERO_ITEMS->slots[1].id)
            HERO_ITEMS->slots[1].id = 52;
        moby = CreateMoby(ITEM_DEF(HERO_ITEMS->slots[1].id)->object);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)HERO_ITEMS->heroMoby->light;
            moby->update = 0;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            HERO_ITEMS->slots[1].moby = moby;
            HERO_ITEMS->slots[1].state = 2;
        }
        moby = CreateMoby(ITEM_DEF(HERO_ITEMS->slots[1].id)->other);
        if (moby) {
            moby->draw_dist = 32;
            moby->in_view = 1;
            moby->light = (long long)HERO_ITEMS->heroMoby->light;
            moby->update = 0;
            if (((HeroItemMobyClass *)moby->pclass)->flag)
                moby->metal_dist = 16;
            HERO_ITEMS->slots[1].other = moby;
            HERO_ITEMS->slots[1].state = 2;
        }
    }

    if (!HERO_ITEMS->slots[4].moby && g_player_stats.items_owned[ITEM_MAPPER]) {
        Moby *slotMoby;

        slotMoby = CreateMoby(ITEM_DEF(5)->object);
        HERO_ITEMS->slots[4].id = 5;
        if (slotMoby) {
            slotMoby->draw_dist = 32;
            slotMoby->in_view = 1;
            slotMoby->light = (long long)HERO_ITEMS->heroMoby->light;
            if (((HeroItemMobyClass *)slotMoby->pclass)->flag)
                slotMoby->metal_dist = 16;
            HERO_ITEMS->slots[4].moby = slotMoby;
            HERO_ITEMS->slots[4].state = 2;
        }
    }
    if (!HERO_ITEMS->slots[4].other && g_player_stats.items_owned[ITEM_BOX_BREAKER]) {
        Moby *slotMoby;

        slotMoby = CreateMoby(ITEM_DEF(50)->object);
        HERO_ITEMS->slots[4].id = 50;
        if (slotMoby) {
            slotMoby->draw_dist = 32;
            slotMoby->in_view = 1;
            slotMoby->light = (long long)HERO_ITEMS->heroMoby->light;
            HERO_ITEMS->slots[4].other = slotMoby;
            HERO_ITEMS->slots[4].state = 2;
        }
    }
    if (!HERO_ITEMS->slots[4].extra && g_player_stats.items_owned[ITEM_ARMOR_MAGNETIZER]) {
        Moby *slotMoby;

        slotMoby = CreateMoby(ITEM_DEF(7)->object);
        HERO_ITEMS->slots[4].id = 7;
        if (slotMoby) {
            slotMoby->draw_dist = 32;
            slotMoby->in_view = 1;
            slotMoby->light = (long long)HERO_ITEMS->heroMoby->light;
            HERO_ITEMS->slots[4].extra = slotMoby;
            HERO_ITEMS->slots[4].state = 2;
        }
    }
}

#undef HERO_ITEMS
#undef ITEM_DEF

/* Nested 3x3 sweep over two rows-of-four arrays: sums the results of calling the same routine with the difference of each of the nine element pairs, returns the sum. */
/* Measures how different two sets of rotation numbers are by adding up the gaps between matching entries. */
float mat_measure_difference(MatrixRow *matrixA, MatrixRow *matrixB)
{
    float sum = 0.0f;
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            sum += math_fabs(matrixA[i][j] - matrixB[i][j]);
    return sum;
}

/* for one fixed 80-byte slot: stores a value, rewrites a state word, dispatches through a function pointer at entry+100 unless the entry is null or carries a 253/254 sentinel, then releases two stored entry pointers, skipping the second when the slot index is 3 */
/* Frees one hero item slot: lets the item run its last callback, then removes its game objects. */
void hero_release_item_slot(int slot, int value)
{
    char *entry;
    void (*callback)(char *);

    {
        Hero *slotBase = g_hero_state_slot_chars + slot * 80;

        slotBase->items[0].respawn_frame = value;
        if (slotBase->items[0].state != 3) {
            slotBase->items[0].state = 3;
            entry = slotBase->items[0].moby;
            if (entry != 0) {
                if (*(unsigned char *)(entry + 0x20) != 254) {
                    if (*(unsigned char *)(entry + 0x20) != 253) {
                        callback = *(void (**)(char *))(entry + 100);
                        if (callback != 0)
                            callback(entry);
                    }
                }
            }
        }
    }
    {
        Hero *slotBase = g_hero_state_slot_chars + slot * 80;

        entry = slotBase->items[0].moby;
        slotBase->items[0].state = 0;
        slotBase->items[0].item_id = 0;
        if (entry != 0) {
            DeleteMoby(entry);
            slotBase->items[0].moby = 0;
        }
        entry = slotBase->items[0].moby2;
        if (entry != 0 && slot != 3) {
            DeleteMoby(entry);
            slotBase->items[0].moby2 = 0;
        }
    }
}

/* The level's own dispatch table: 31 absolute code addresses, five of them (the cases
 * 14, 26, 27, 43 and 44) pointing at the arm that writes the two shorts and the rest at
 * the return.  It lives in the level's data, so it is named by its address. */

/* Dispatches on the argument through the level's table: the five listed cases write
 * 0x46 at +0x1FC and 3 at +0x24F4 of the resident block, the other twenty-six and every
 * argument out of the range only return. */
/* For a few special hero modes, sets a short timer and a state value. Other modes do nothing. */
void hero_start_timed_state_for_mode(int mode)
{

    switch (mode) {
    case 14:
    case 26:
    case 27:
    case 43:
    case 44:
        g_hero.condition_item = 3;
        g_hero.condition_anim_timer = 0x46;
    default:
        return;
    }
}

extern void ApplyHeroEquipmentRequest(int);
/* Read through its macro symbol: the copy reorg puts in a branch delay slot assembles
 * $gp-relative, the one in ordinary flow as lui/lw. */
extern int g_play_frame_count_l00[] __attribute__((sda));

/* Per-frame pass over the seven 80-byte slots at +0x1220: an empty slot is released; in
 * state 2 a slot counts a tick, is released and, for a flagged entry whose animation set
 * allows it, starts animation 1; in state 3 it counts a byte tick and slots 0 and 1 (or a
 * flagged entry) are reinstalled with the shared value plus 2.  The entry's update
 * callback then runs, except for slot 6, a 253/254 sentinel entry, or slot 0 while the
 * block's word at +0x1500 is set and its mode at +0x1248 is not 10. */
void UpdateHeroSlotCallbacks(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        u8 *base = g_hero_state_byte_view;
        Hero *slot = base + i * 80;
        Moby *entry = slot->items[0].moby;
        void (*callback)(char *);

        if (entry != 0) {
            switch (slot->items[0].state) {
            case 2:
                ++slot->items[0].ready_frames;
                ApplyHeroEquipmentRequest(i);
                if ((entry->anim_flags & MOBY_ANIM_ENDED) && entry->next_seq == 0
                    && ((u8 *)entry->pclass)[0xC] >= 2)
                    anim_start_blended(entry, 1, 0, 2);
                break;
            case 3:
                ++slot->items[0].released_frames;
                if ((entry->anim_flags & MOBY_ANIM_ENDED) || i == 1 || i == 0)
                    hero_release_item_slot(i, g_play_frame_count_l00[0] + 2);
                break;
            }
            {
                Hero *block = g_hero_state_byte_view;

                if (block->item_mode != 0 && i == 0
                    && block->items[0].item_id != ITEM_WRENCH)
                    continue;
            }
            if (entry != 0 && entry->state != MOBY_FREE && entry->state != MOBY_DELETED && i != 6) {
                callback = entry->update;
                if (callback != 0)
                    callback((char *)entry);
            }
        } else {
            ApplyHeroEquipmentRequest(i);
        }
    }
}

/* Reset the hero update state, install the requested mode and object, and update the mode-one counters. */
void SetHeroMode(int mode, int value, char *object)
{
    Hero *hero;
    char *currentMoby;
    int newHealth;

    cancel_hero_item_animation();
    hero = (Hero *)g_hero_state_byte_view;
    hero->force_wrench = 1;
    UpdateHeroSlotCallbacks();
    hero->moby = hero->own_moby;
    moby_trail_end((hero->trail.pos[0]));
    moby_trail_end((hero->wrench_trail.pos[0]));
    currentMoby = hero->moby;
    *(int *)(currentMoby + 0x9C) = -1;
    if (mode != 4 || (unsigned char)hero->vehicle_mode != mode)
        hero_hide_mobys();
    hero_stop_slot_sounds();
    attachment_reset_all();
    {
        Hero *heroAlias = (Hero *)g_hero_state_byte_view;

        heroAlias->vehicle_mode = (char)mode;
        heroAlias->vehicle_moby = (int)object;
        heroAlias->moby = (int)object;
        if ((unsigned char)mode == 1 && (g_pad_state.held & PAD_TRIANGLE) != 0) {
            hud_set_slot_contents(0x23, 0, g_str_timed_state_text_a,
                             g_str_timed_state_text_b, g_str_timed_state_text_c, 0, 0);
            hud_init_element(3);
        }
        {
            Hero *heroBlock = g_hero_state_byte_view;

            hero_update_collision_capsule();
            heroBlock->capsule_top = heroBlock->capsule_top_target;
            heroBlock->capsule_bottom = heroBlock->capsule_bottom_target;
            heroBlock->moby->flags |= 6;
            heroBlock->anim_frame_rate = heroBlock->anim_speed = 1.0f;
            hero_clear_queued_anim();
            light_moby_from_zones(heroBlock->moby);
            heroBlock->condition_anim = (short)value;
            if (mode == 1) {
                heroBlock->health.saved_hp = *(short *)(&heroBlock->health.hp);
                newHealth = heroBlock->health.vehicle_mode_hp;
                heroBlock->health.hp = newHealth;
                if (newHealth >= 5)
                    heroBlock->health.hp = 4;
            }
            hero_set_move_state_l00(value, 2);
        }
    }
}

typedef struct {
    /* 0x000 */ u8 pad_000[0x170];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 pad_174[0x4];
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ u8 pad_17C[0x28];
    /* 0x1A4 */ s32 unk_1A4;
} HeroResetSpeedsAndVectorsBlock;

/* Zeroes a 16-byte global block, calls a setup helper, runs a per-slot reset helper over seven 16-byte units of a global table, then clears three word fields of a block 256 bytes below the table base. */
/* Clears the hero speed values and a group of saved vectors. */
void hero_reset_speeds_and_vectors(void)
{
    char *block;

    *(volatile VecQuad *)g_hero_zero_vector = 0;
    hero_clear_speeds();
    block = g_hero_vector_block;
    vec_clear_128(block);
    vec_clear_128(block - 16);
    vec_clear_128(block + 16);
    vec_clear_128(block + 32);
    vec_clear_128(block + 48);
    vec_clear_128(block + 96);
    vec_clear_128(block - 96);
    block = block - 256;
    ((HeroResetSpeedsAndVectorsBlock *)block)->unk_1A4 = 0;
    ((HeroResetSpeedsAndVectorsBlock *)block)->unk_178 = 0;
    ((HeroResetSpeedsAndVectorsBlock *)block)->unk_170 = 0;
    pad_clear_port_state();
}

/* dispatch on the second integer argument: each arm runs a pair of sub-calls passing the first argument twice, the second call also forwarding the float argument */
/* Flattens a push vector in one of two ways and then sets its strength. */
void hero_flatten_push_vector(void *vec, int useAlternate, float unusedScale, float scale)
{
    if (useAlternate != 0) {
        cam_scale_view_space_sideways(vec, vec);
        cam_scale_view_space_height(vec, vec, scale);
    } else {
        cam_set_view_space_vector_length(vec, vec);
        cam_set_view_space_height(vec, vec, scale);
    }
}

extern int g_current_map_index[] __attribute__((sda));
extern int g_deaths[] __attribute__((sda));
extern int g_deaths_in_mission[] __attribute__((sda));
extern int g_deaths_by_level[];
extern unsigned char g_saved_mission_flags[][16];
extern int g_deaths_by_mission[][16];
extern void level_clear_entry_top_bits(void);

/* Counts a death of the hero: in all, for the level and for the mission of the area where it happened.
 * The last line counts it a second time (docs/game/original_bugs.md). */
void hero_record_death(void)
{
    int threshold;
    int mode;

    g_deaths_by_level[g_current_map_index[0]]++;
    g_deaths[0]++;
    level_clear_entry_top_bits();
    if (((Hero *)g_hero_state_byte_view)->last_area_mission != 0xFF) {
        mode = ((Hero *)g_hero_state_byte_view)->state.current;
        if (mode == HERO_STATE_FATAL_FALL || mode == HERO_STATE_BURN_DEATH)
            threshold = 1800;
        else
            threshold = 900;
        if (g_level_frame_count_l00[0] >= threshold) {
            int level = g_current_map_index[0];
            int slot = ((Hero *)g_hero_state_byte_view)->last_area_mission;
            if ((g_saved_mission_flags[level][slot] & MISSION_DONE) == 0)
                g_deaths_by_mission[level][slot & 0xF]++;
        }
        g_deaths_in_mission[((Hero *)g_hero_state_byte_view)->last_area_mission & 0xF]++;
    }
    g_deaths_in_mission[((Hero *)g_hero_state_byte_view)->last_area_mission]++;
    FadeToBlack(0x10);
    ((Hero *)g_hero_state_byte_view)->fall_fade_pending = 1;
}

/* Tells whether a moby is the wrench. */
s32 moby_is_wrench(Moby *object) {
 if(object==0) return 0;
 return object->oclass==MOBY_CLASS_WRENCH;
}

extern CameraSystem g_camera_l00;

extern float hero_get_direction_angle_delta(char *, int);

/* Checks whether the hero is turned far enough away (at least the given angle) while a button is held. */
int hero_is_turned_past_angle(float minAngle) {
    float angle;

    if ((g_pad_state.held & (PAD_L2 | PAD_R2)) != 0) {
        if (g_hero.gravity_mode != 0)
            angle = math_fabs(hero_get_direction_angle_delta((char *)g_camera_l00.matrix[0], 0));
        else
            angle = FastDiffRots(g_hero.motion.rot[2], g_camera_l00.rot[2]);
        if (angle < minAngle)
            return 0;
        return 1;
    }
    return 0;
}

extern char g_player_state[];

/* Works out how hard the player is pushing the stick, from 0 to 1. */
float hero_get_stick_magnitude(void) {
    float absX = math_fabs(g_hero.stick_x);
    float absY = math_fabs(g_hero.stick_y);
    float largest;
    float magnitude;

    if (absY < absX)
        largest = math_fabs(g_hero.stick_x);
    else
        largest = math_fabs(g_hero.stick_y);
    magnitude = (largest + FastVecLength(g_player_state)) * 0.5f;
    if (1.0f < magnitude)
        magnitude = 1.0f;
    return magnitude;
}

/* Test whether a scalar lies below a plane within its configured depth, rejecting unordered values */
/* Tells whether a value is just below a flat limit, no further than the allowed depth. */
int math_is_below_plane_within_depth(f32 value)
{
    GornFloatInterval64 *root = (GornFloatInterval64 *)g_hero_state_byte_view;
    if (value < root->plane) {
        if (root->plane - value <= root->depth)
            return 1;
    }
    return 0;
}

/* clears the two floats at the head of the window block; the second store is the one the
   scheduler parks in the jr delay slot, so it is written second */
/* Sets the hero target speed and current speed to zero. */
void hero_clear_speeds(void)
{
    g_hero.target_speed = 0.0f;
    g_hero.ground_speed = 0.0f;
}

/* builds one 64-byte block from a 3-float vector of the incoming scalars and another from a static table record one element in, combines them, then scales the result again from that record */
/* Turns the hero matrix by a rotation given as three numbers. */
void hero_rotate_matrix(f32 x, f32 y, f32 z) {
    Vec4f rotation;
    M4 rotationMatrix;
    M4 heroMatrix;
    rotation.x = x;
    rotation.y = y;
    rotation.z = z;
    euler_to_matrix(&rotationMatrix, &rotation);
    euler_to_matrix(&heroMatrix, &g_hero_position_vectors[1]);
    multiply_matrix(&heroMatrix, &heroMatrix, &rotationMatrix);
    mat_get_euler_angles(&heroMatrix, &g_hero_position_vectors[1]);
}

/* Fills a two-float scratch buffer from one region of a fixed global, passes it with three forwarded floats and an out-parameter to another callee, stores the returned float back into the global, then feeds that out value to a final callee. */
/* Smoothly turns the hero toward a direction in the special movement mode. */
void hero_steer_heading_special(int index, float first, float second, float third)
{
    float offsetXY[2];
    char *block = g_hero_steer_block;
    float turnOut;
    float angleToTarget;

    transform_vector(offsetXY, block, block - 336);
    angleToTarget = fast_arc_tan(offsetXY[0], offsetXY[1]);
    turnOut = 0.0f;
    *(float *)(block + 0x18) = math_approach_with_velocity(&turnOut, angleToTarget, block + 20, first, second, third, index);
    func_L00_002B3DC0_1(0.0f, 0.0f, turnOut);
}

/* Smoothly turns the hero toward the wanted direction, using the normal or the special method. */
void hero_steer_heading(int index, float first, float second, float third) {
    if (g_hero.gravity_mode != 0)
        hero_steer_heading_special(index, first, second, third);
    else
        g_hero.motion.yaw_error = math_approach_with_velocity(&g_hero.motion.rot[2], g_hero.motion.move_yaw, &g_hero.motion.yaw_rate, first, second, third, index);
}

/* Moves the hero current speed toward the wanted speed, faster when speeding up than when slowing down. */
void hero_approach_speed(float riseRate, float fallRate) {
    if (g_hero.ground_speed < g_hero.target_speed)
        ApproachValue(&g_hero.ground_speed, g_hero.target_speed, riseRate);
    else
        ApproachValue(&g_hero.ground_speed, g_hero.target_speed, fallRate);
}

extern char g_drive_velocity_view[];

/* Copies a direction into the hero push vector and gives it the stored push length. */
void hero_set_push_direction(void *direction) {
    vec_scale_to_length(g_drive_velocity_view, direction, *(float *)(g_drive_velocity_view + 0xC4));
}

/* Builds the hero movement push from the stick values and shrinks it, or clears it when it is very small. */
void hero_build_move_impulse(float scale, float deadZone) {
    char *impulse = (&g_hero)->move_impulse;
    float length;

    vec_build_spherical_offset(impulse, g_hero.impulse_speed, g_hero.impulse_yaw, g_hero.impulse_pitch);
    FastVecScale(impulse, impulse, scale);
    length = FastVecLength(impulse);
    if (length <= deadZone)
        vec_clear_128(impulse);
    else
        vec_scale_to_length(impulse, impulse, length - deadZone);
}

/* scales four 16-byte records of a static table in place by a scalar, then multiplies one float field of a later record by the same scalar */
/* Scales a few saved hero vectors by the same amount. */
void hero_scale_saved_vectors(f32 scale) {
    Vec4f *vectors = &g_hero_state_vectors[17];
    FastVecScale(vectors, vectors, scale);
    FastVecScale(vectors + 1, vectors + 1, scale);
    FastVecScale(vectors - 2, vectors - 2, scale);
    FastVecScale(vectors + 5, vectors + 5, scale);
    g_hero_state_vectors[27].y = g_hero_state_vectors[27].y * scale;
}
