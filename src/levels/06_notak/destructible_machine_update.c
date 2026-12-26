#include "common.h"
#include "structs/moby.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DestructibleMachineVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 pad_70[0xC0];
    /* 0x130 */ s32 timer;
} DestructibleMachineVars;

extern void part_spawn_radial_emitters(char *);
extern void part_spawn_debris_pieces(char *);
extern void object_ring_spin_update(char *);
extern void *moby_get_hit(char *, int, int);
extern int moby_count_group_not_in_state(int, int);
extern void moby_set_state(char *, int, int);
extern int flag_set_first_pending(char *);
extern void set_moby_color(char *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern int fast_dec_word_timer(char *);
extern int snd_play_from_global_bank(int, int, int);
extern void value_set_entry_by_index(int, int);
extern char *part_spawn_shockwave_burst(char *, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_scaled_bolts(char *, int, float);
extern void DeleteMoby(char *);
extern int g_machine_hit_counter;
extern int g_machine_hit_flag[] __attribute__((sda));
/* This word is written through GP in state 0 and absolutely in state 4. */
extern int D_L06_001B3758_gp SDATA(D_L06_001B3758);
extern int g_machine_destroyed_flag;
/* 32-byte flag table, also scanned by func_002B0E90. */
extern unsigned char g_item_enabled_flags[ITEM_SPIDERBOT_GLOVE] __attribute__((sda));
typedef struct {
    char pad[0x160];
    float scale;
    int pad164;
    int duration;
    int timer;
    char pad170[0x10];
    float speed;
    int pad184;
    int limit;
} EffectState;
extern EffectState g_camera_state;

/* Runs a destructible machine: it waits until hit, then charges up and finally blows apart with a big effect. */
void destructible_machine_update(Moby *obj)
{
    DestructibleMachineVars *vars = obj->pvars;
    switch (obj->state) {
    case 0:
        part_spawn_radial_emitters((char *)obj);
        g_machine_hit_counter = 10;
        D_L06_001B3758_gp = 0;
        moby_set_state((char *)obj, 1, -1);
        break;
    case 1:
        if (moby_get_hit((char *)obj, 0x4010000, 0) &&
            !moby_count_group_not_in_state(vars->unk_64, -1) &&
            !moby_count_group_not_in_state(vars->unk_68, -1) &&
            !moby_count_group_not_in_state(vars->unk_6C, -1) &&
            !moby_count_group_not_in_state(vars->unk_60, -1))
            moby_set_state((char *)obj, 3, -1);
        obj->hit_slot = MOBY_NO_HIT;
        break;
    case 3:
        if (flag_set_first_pending((char *)obj)) {
            part_spawn_debris_pieces((char *)obj);
            obj->scale *= .9f;
            set_moby_color((char *)obj, 255, 127, 127);
            obj->flags |= 0x200;
            vars->timer = 180;
            g_camera_state.speed = .02f;
            g_camera_state.limit = 180;
            g_camera_state.scale = .4f;
            g_camera_state.duration = 120;
            g_camera_state.timer = 0;
            PlayMobySound(0, 0, (char *)obj);
        }
        object_ring_spin_update((char *)obj);
        if (g_machine_hit_counter < 127) ++g_machine_hit_counter;
        if (fast_dec_word_timer(&vars->timer)) moby_set_state((char *)obj, 4, -1);
        break;
    case 4:
        if (flag_set_first_pending((char *)obj)) {
            PlayMobySound(1, 0, (char *)obj);
            if (!g_item_enabled_flags[ITEM_DECOY_GLOVE]) {
                g_item_enabled_flags[ITEM_DECOY_GLOVE] = 1;
                snd_play_from_global_bank(1, 0, 0);
                value_set_entry_by_index(0x1233, -1);
                g_machine_destroyed_flag = 1;
            }
            part_spawn_shockwave_burst(obj->position, 1, 25, 20, 20, 20, 45, 1, 1, 1, 1, 7);
            part_spawn_scaled_bolts((char *)obj, 20, 0);
            g_machine_hit_flag[0] = 1;
            g_camera_state.speed = .05f;
            g_camera_state.limit = 180;
            g_camera_state.scale = .05f;
            g_camera_state.duration = 120;
            g_camera_state.timer = 0;
            DeleteMoby((char *)obj);
        }
    }
}
