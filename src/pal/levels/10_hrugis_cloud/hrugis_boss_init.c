#include "common.h"
#include "pvars/hrugis_cloud_boss.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern u32 *func_0037BA88(u8 *arg0);
extern s32 func_003351C0(s32 mode);
extern s32 func_003737B8(s32 a, s32 b, u8 *c, s32 d);
extern void func_0037CCB0(u8 *arg0, s32 a1);
extern f32 func_00335320(void);
extern u8 *func_0037B670(u8 *arg0);
extern s32 func_003062A0(u8 *a0);
extern s32 func_0037D390(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern s32 func_00335200(s32 a0, s32 a1);
extern f32 func_00309138(f32 f12);
extern f32 func_00309120(f32 f12);
extern s32 moby_process_collision_hit(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern s32 snd_play_from_class_bank(s32 index, s32 value, u8 *object, s32 kind);
extern s32 func_0037D6E0(u8 *a0);
extern u8 *g_unused_pointer_table[];
extern u8 *g_moby_pool_base;
extern u8 g_group_state_buffer[];
extern u8 g_effect_l10_record_table[];
extern u8 g_mission_state[];
extern SoundVoices g_sound_state;
extern s32 g_unused_sda_word_a __attribute__((sda));
extern s32 g_unused_sda_word_b __attribute__((sda));

/* Sets the Hrugis boss up: its state, health, size and timers (PAL copy of hrugis_boss_init). */
void hrugis_boss_init_pal(Moby *moby) {
    HrugisCloudBossVars *vars = moby->pvars;

    *(s32 *)((u8 *)func_0037BA88(moby) + 0x148) = 0x1E;
    func_0037CCB0(moby, 1);
    vars->info.health = 30.0f;
    moby->state = 1;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x1FF;
    vars->unk_2BC = func_00335320();
    vars->unk_2B8 = moby->position[2];
    *(s32 *)&vars->list_2C0 = 0;
    *(s32 *)&vars->list_2C4 = 0;
    *(s32 *)&vars->childpos = 0;
    moby->scale = moby->pclass->scale * 6.4f;
    vars->fire_delay = 0x21C;
    *(s32 *)&vars->unk_2D0 = 0;
    *(s32 *)&vars->unk_2CC = 0;
    moby->parts_left = 0xFF;
}

