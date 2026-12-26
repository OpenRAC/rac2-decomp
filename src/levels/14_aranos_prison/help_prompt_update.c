#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "enums/hero_state.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosActorPlayVars {
    /* 0x00 */ u8 pad_00[0x740];
    /* 0x740 */ f32 unk_740;
    /* 0x744 */ f32 unk_744;
    /* 0x748 */ u8 pad_748[0x20];
    /* 0x768 */ f32 unk_768;
    /* 0x76C */ u8 pad_76C[0xA];
    /* 0x776 */ s16 unk_776;
    /* 0x778 */ u8 pad_778[0x2];
    /* 0x77A */ s16 unk_77A;
} AranosActorPlayVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosActorRestartVars {
    /* 0x00 */ u8 pad_00[0x776];
    /* 0x776 */ u16 unk_776;
    /* 0x778 */ u16 unk_778;
    /* 0x77A */ u16 unk_77A;
} AranosActorRestartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosActorAimVars {
    /* 0x00 */ u8 pad_00[0x664];
    /* 0x664 */ f32 angle_664;
    /* 0x668 */ u8 pad_668[0x7C];
    /* 0x6E4 */ f32 angle_6E4;
    /* 0x6E8 */ u8 pad_6E8[0x5C];
    /* 0x744 */ f32 angle_744;
    /* 0x748 */ u8 pad_748[0x2E];
    /* 0x776 */ u16 unk_776;
} AranosActorAimVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SndVars {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ f32 unk_68;
} SndVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosActorVars {
    /* 0x00 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ u8 pad_2E0[0x1C];
    /* 0x2FC */ f32 unk_2FC;
} AranosActorVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosHudInitVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} AranosHudInitVars;

extern void moby_set_state(void *, int, int);
extern int math_random_int_range(int, int);
extern int flag_set_first_pending(void *);
extern void snd_stop_voice(int);
extern char g_sound_state[];
extern void gfx_draw_scrolling_surface_quad(void *);
extern char g_tether_l14_origin_vec[];
extern char g_hero_state_block[];
extern void VU1_addGSregister(unsigned int, unsigned long);
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern float FastCos(float);
extern float FastSin(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void draw_world_quad(void *, int, int);

extern char g_hero_position[];
extern char g_identity_l14_matrix[] __attribute__((sda));
/* The same entity-base pointer is read both absolutely and through $gp. */
extern char *D_L14_001B259C_gp SDATA(D_L14_001B259C);
extern char *D_L14_001B259C_direct __asm__("D_L14_001B259C") __attribute__((sda));
extern int moby_count_group_not_in_state(int, int);
extern float vec_distance_xy(void *, void *);
extern int flag_is_third_pending_set(void *);
extern int IsPointInCuboid(void *, int);
extern void anim_start_blended(void *, int, int, int);
extern int coll_test_point(void *, float, int, void *);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void DeleteMoby(void *);


typedef int PrisonQword __attribute__((mode(TI)));
typedef struct { PrisonQword v[4]; } PrisonMatrix;
typedef struct {
    float pos[4][4];
    int color[4];
    float uv[4][2];
    long long mode;
    char pad[24];
} PrisonQuad;
extern PrisonMatrix g_billboard_matrix;


extern void gfx_draw_rotated_billboard(void *, int, int, int, float, float, float);
extern float math_wrap_angle_full_turn(float);
extern void part_draw_spark_quads(void *);
extern int prisonStartSound(int, int, void *) __asm__("func_002E5CF8");
typedef struct { char pad[0x74]; unsigned char active; char gap[0x13]; void *owner; } PrisonSoundAnchor;
extern int PlayMobySound(int, int, void *);
extern int fast_dec_word_timer(void *);
extern void group_sync_counter(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastAddRotations(float, float);
extern void enemy_attach_turn_child_parts(void *, void *, int, void *, float);
extern void value_set_and_smooth(void *, void *, int, int, float);

extern char g_path_probe_direction[];

extern void func_00282F20_2(void *out, void *in, float scale);

extern void func_00282CC0_6(void *out, void *in1, void *in2);

extern int CollLine(void *a, void *b, int mode, void *self, int flag);

extern void func_00282D30_6(void *out, void *in, float scale);

/* Help-message (subtitle) history: how often each message was shown, when, and in which levels. */
typedef struct {
    unsigned short count, pad;
    unsigned int time, levels;
} SubtitleHistory;

typedef struct {
    char pad[4];
    unsigned char level;
    char rest[0xDB];
} PrisonGadget;

typedef struct {
    int zone[4];
    int row;
    int hintZone;
    int count;
    int pad1C;
    int target;
    char *moby;
    int active;
} PrisonHelpState;

extern SubtitleHistory g_subtitle_history[];
extern unsigned char g_item_slot_to_record[];
extern unsigned char g_help_prompt_flags;
extern u8 g_moby_group_flags[];
extern PrisonGadget g_item_l14_materials[];
extern int g_shop_mode __attribute__((sda));
extern short g_help_l14_prompt_flags[] __attribute__((sda));
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int subtitle_request_voice_line(int, int);
extern int flag_is_byte_set(void);
extern int menu_seek_chain_entry(int, int);
extern void gfx_run_screen_update_steps(int);
extern void moby_rotate_about_point(void *, void *, float, float, float);

/* True once the gadget in slot 10 has been upgraded. */
static inline int prisonGadgetUpgraded(void)
{
    int level = (g_item_l14_materials + g_item_slot_to_record[10])->level;

    return level >= 2;
}

/* Shows help message MSG unless its history entry IDX says it was shown in the last 18 seconds. */
static inline void prisonHelpTimed(int msg, int idx)
{
    if (g_frame_counter - g_subtitle_history[idx].time > 1080 || !g_subtitle_history[idx].time)
        subtitle_request_voice_line(msg, idx);
    else if (g_subtitle_history[idx].time < g_frame_counter)
        g_subtitle_history[idx].time = g_frame_counter;
}

/* The first time only records history entry IDX as seen in this level; later times show MSG. */
static inline void prisonHelp(int msg, int idx)
{
    if (g_subtitle_history[idx].count) {
        prisonHelpTimed(msg, idx);
    } else {
        g_subtitle_history[idx].count++;
        if (g_subtitle_history[idx].time < g_frame_counter)
            g_subtitle_history[idx].time = g_frame_counter;
        g_subtitle_history[idx].levels = (g_subtitle_history[idx].levels | (1u << g_current_map_index)) | 0x80000000u;
    }
}

/* Drives the prison's help prompts: links the target moby, plays the hints at the trigger zones
   and records which help messages were already shown. */
void help_prompt_update(Moby *obj)
{
    PrisonHelpState *st = obj->pvars;
    float vel[4] __attribute__((aligned(16)));

    switch (obj->state) {
    case 0:
        obj->state_time = 0;
        obj->update_dist = 0xFF;
        if (st->target >= 0)
            st->moby = D_L14_001B259C_direct + (st->target << 8);
        else
            st->moby = 0;
        if (!prisonGadgetUpgraded()) {
            if (st->moby)
                st->active = 1;
            else
                st->active = 0;
        } else {
            if (st->moby) {
                *(unsigned short *)(st->moby + 0x34) |= 1;
                st->moby[0x31] = 0;
            }
            st->active = 0;
        }
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(obj))
            st->count = 0;
        if (IsPointInCuboid(g_hero_position, st->zone[0])) {
            if (!prisonGadgetUpgraded())
                moby_set_state(obj, 2, -1);
        }
        if (st->active) {
            qcopy(vel, g_identity_l14_matrix);
            vel[1] -= 0.1f;
            moby_rotate_about_point(st->moby, vel, 0.05f, 0.0f, 0.0f);
        }
        break;
    case 2:
        if (flag_set_first_pending(obj))
            st->count = 0;
        if (g_shop_mode != 2 && st->count >= 6) {
            if (flag_is_byte_set())
                menu_seek_chain_entry(10, 5);
            else
                menu_seek_chain_entry(10, 2);
            gfx_run_screen_update_steps(2);
            if (st->moby) {
                *(unsigned short *)(st->moby + 0x34) |= 1;
                st->moby[0x31] = 0;
            }
            st->active = 0;
            moby_set_state(obj, 1, -1);
        }
        break;
    }

    if (IsPointInCuboid(g_hero_position, st->zone[1]) && !(g_help_prompt_flags & 2))
        prisonHelpTimed(0xA2C, 131);
    if (IsPointInCuboid(g_hero_position, st->zone[2])) {
        prisonHelp(0xA09, 96);
        g_subtitle_history[97].count = 0xFFFF;
    }
    if (IsPointInCuboid(g_hero_position, st->zone[3]) && g_help_l14_prompt_flags[2])
        prisonHelp(0xA0A, 97);
    if (IsPointInCuboid(g_hero_position, st->hintZone) && !(g_moby_group_flags[st->row + g_current_map_index * 16] & 0x80) &&
        g_subtitle_history[94].count < 2)
        prisonHelp(0xA07, 94);
    st->count++;
}


/* Returns the word at offset 0x18 of the moby's pvars. */
unsigned int moby_get_owner_vars_word(unsigned int moby)
{
    unsigned int pvars;
    unsigned int value;

    pvars = *(unsigned int *)(moby + 0x68);
    value = *(unsigned int *)(pvars + 0x18);
    return value;
}

/* Casts a line along the object's axis at +0xE0, from 0.1 ahead of its position to 3 behind.
   Writes the probe direction global (probably the surface normal) on a hit, otherwise the
   reversed axis; the result is negated when keep_direction is 0. */
void path_compute_probe_direction(char *self, char *out_dir, int keep_direction)
{
    float line_start[4];
    float line_end[4];

    func_00282F20_2(line_start, self + 224, 0.1f);
    func_00282F20_2(line_end, self + 224, -3.0f);
    func_00282CC0_6(line_start, line_start, self + 16);
    func_00282CC0_6(line_end, line_end, self + 16);

    if (CollLine(line_start, line_end, 2, self, 0))
        func_00282F20_2(out_dir, g_path_probe_direction, 1.0f);
    else
        func_00282F20_2(out_dir, self + 224, -1.0f);

    if (keep_direction == 0)
        func_00282D30_6(out_dir, out_dir, -1.0f);
}

extern unsigned char *g_moby_l14_pool __attribute__((sda));
extern void route_init_pool_record(void *);
extern int path_find_route_node_containing_point(void *, void *, int, int *);

typedef struct {
    int id;
    unsigned char links[4];
    unsigned char pad08[24];
} PrisonGraphNode;

typedef struct {
    unsigned char pad00[0x80];
    PrisonGraphNode nodes[32];
    int count;
} PrisonGraphState;

/* Looks up the graph nodes of first and second and, when they differ, sets (or with clear,
   clears) bit 7 of the link between them in both nodes' four link bytes. The links of node 0
   serve as the base for both scans, and both scans read the two ids from their stack slots. */
void path_set_link_blocked_flag(int index, void *first, void *second, int clear) {
    Moby *self = g_moby_l14_pool + index * 256;
    PrisonGraphState *state = self->pvars;
    int id0, id1;
    int i;
    unsigned char *links;
    unsigned char *entry;

    if (!self->state)
        route_init_pool_record(self);
    id0 = id1 = -1;
    if (path_find_route_node_containing_point(first, state->nodes, state->count, &id0)) {
        if (path_find_route_node_containing_point(second, state->nodes, state->count, &id1)) {
            if (id0 != id1) {
                links = state->nodes[0].links;
                i = 0;
                do {
                    entry = &links[id0 * sizeof(PrisonGraphNode) + i];
                    if ((*entry & 127) == id1) {
                        if (clear)
                            *entry &= 127;
                        else
                            *entry |= 128;
                        break;
                    }
                    ++i;
                } while (i < 4);
                i = 0;
                do {
                    entry = &links[id1 * sizeof(PrisonGraphNode) + i];
                    if ((*entry & 127) == id0) {
                        if (clear)
                            *entry &= 127;
                        else
                            *entry |= 128;
                        break;
                    }
                    ++i;
                } while (i < 4);
            }
        }
    }
}

/* func_L14_00421BC0 is in L14_003F4F98-f7-g8.c. */

/* func_L14_004221D8 is defined in L14_003F4F98-ribbon-g8.c (it reaches data through $gp and needs -frac2-qcopy). */


/* func_L14_004228C0 is defined in L14_003F4F98-g8.c. */

/* func_L14_004229A0 is defined in L14_003F4F98-ribbon-g8.c. */

extern void func_423000();
extern void func_423240();
extern void func_423358();
extern void func_423B30();
extern void func_423BD8();

/* Sets the actor up on its first frame, then updates it and its animations every frame. */
void space_l14_tourist_update(Moby *self)
{
    if (self->state == 0) {
        func_423000(self);
    } else {
        func_423240(self);
        func_423358(self);
        func_423B30(self);
        func_423BD8(self);
    }
}

/* func_L14_00423000 is defined in L14_00423000-qcopy.c (it needs the quadword-copy profile). */

/* func_L14_00423358 lives in L14_00423358-g8.c (small-data accesses). */

extern int moby_step_at_own_position_factor(char *object, float factor);

extern int moby_step_at_own_position(char *object);

extern int moby_step_controller(char *object, char *bone, float factor);

extern int moby_turn_toward_target_and_step(char *object, char *bone, float factor);

/* The level's own jump table (the label of the data blob at 0x002AA360). */
extern void *jtbl_002AA360[];

/* Dispatches on the owner's animation step and plays the matching bone animation. */
void actor_play_bone_anim(Moby *object)
{
    static void * volatile tab[] = { &&cA, &&cC };
    AranosActorPlayVars *state;
    unsigned int sel;

    sel = object->seq - 1;
    state = object->pvars;
    if (sel < 19) {
        goto *jtbl_002AA360[sel];
    }
    goto end;
cA:
    if (state->unk_776 != 0) {
        moby_step_at_own_position_factor(object, state->unk_744);
    } else {
        moby_step_at_own_position(object);
    }
    goto out;
cC:
    if (state->unk_77A != 0) {
        moby_step_controller(object, (char *)state + 0x700, state->unk_768);
    } else {
        moby_turn_toward_target_and_step(object, (char *)state + 0x700, state->unk_740);
    }
out:
end:
    return;
}

extern char g_tether_l14_origin_vec[];

extern void func_80326928(char *a0, void *a1);

extern void func_8032AA20(char *a0, void *a1, int a2, float a3, float a4);

extern float func_802F5DF8(char *a0, void *a1);

extern void func_803240F8(char *a0);

/* Restarts the owner's animation: two timed fades, the counter, then the panic state. */
void actor_restart_anim(Moby *self)
{
    AranosActorRestartVars *vars;
    float fade_limit;
    float fade_speed;

    vars = self->pvars;
    fade_speed = 0.03f;
    fade_limit = 0.3f;
    func_80326928(self, (char *)vars + 0x50);
    func_8032AA20(self, (char *)vars + 0x680, 1, fade_speed, fade_limit);
    func_8032AA20(self, (char *)vars + 0x600, 0, fade_speed, fade_limit);
    if (self->state_time <= 0xFFFE)
        self->state_time = self->state_time + 1;
    vars->unk_776 = 0;
    vars->unk_778 = 0;
    vars->unk_77A = 0;
    if (self->in_view != 0) {
        if (func_802F5DF8(self->position, g_tether_l14_origin_vec) < 24.0f) {
            func_803240F8(self);
            self->shadow_range = 0x16;
        }
    }
}

extern void func_318ED0();
extern void func_2F5C68();
extern float func_2F62F0(float a, float b);
extern float func_2F5DB0(float *p);

/* Turns the actor to face a target point and works out how far to tilt its head. */
void actor_aim_at_target(Moby *self, int target_pos)
{
    float to_target[4];
    AranosActorAimVars *vars;
    float angle;

    vars = self->pvars;
    vars->unk_776 = 1;
    func_318ED0(self, 2, to_target);
    func_2F5C68(to_target, target_pos, to_target);
    angle = func_2F62F0(to_target[0], to_target[1]);
    vars->angle_744 = angle;
    angle = func_2F5DB0(to_target);
    angle = -func_2F62F0(angle, to_target[2]) * 0.5f;
    vars->angle_6E4 = angle;
    vars->angle_664 = angle;
}

/* func_L14_00423E50 is defined in L14_00423E50-gu.c (it needs -frac2-gcse-unsplit-edges). */


typedef struct {
    char pad00[0x18];
    int exitTrigger;            /* 0x18 */
    int enterTrigger;           /* 0x1C */
    char pad20[0x10];
    int gateCamera;             /* 0x30 */
    int doorCamera;             /* 0x34 */
    int pad38;
    int lift;                   /* 0x3C: entity index */
    int panel;                  /* 0x40: entity index */
    int beam;                   /* 0x44: entity index */
    int guard;                  /* 0x48: entity index */
    int switchEntity;           /* 0x4C: entity index */
    int door;                   /* 0x50: entity index */
    int text54, text58, text5C; /* 0x54..0x5C */
    int zone60;                 /* 0x60 */
    int text64;                 /* 0x64 */
    float volume;               /* 0x68 */
    int fadeTimer;              /* 0x6C */
    int nextState;              /* 0x70 */
    int waitTimer;              /* 0x74 */
    int fadeLength;             /* 0x78 */
    int music7C, music80, music84, music88; /* 0x7C..0x88 */
    int frames;                 /* 0x8C */
} PrisonLiftState;

/* The 0x100-byte entity record (PrisonEntity, declared further down), with only the
   fields this function uses. */
typedef struct {
    char pad00[0x24];
    char *info;                 /* 0x24 */
    char pad28[0xC];
    unsigned short flags;       /* 0x34 */
    char pad36[0x62];
    int target;                 /* 0x98 */
} PrisonLiftEntity;

extern char *g_platform_projection_table __attribute__((sda));
extern int g_lift_l14_scene_flag;
extern char g_lift_module_handler_arg[];
extern u8 g_moby_group_flags[];
extern char g_hero_position[];
extern u8 g_hero[];
extern int g_current_map_index __attribute__((sda));
extern int g_player_stats __attribute__((sda));
extern int g_hero_mode_state __attribute__((sda));
extern int g_lift_scene_mode __attribute__((sda));
extern int g_lift_scene_count __attribute__((sda));
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern unsigned char g_help_unlocked_flags[] __attribute__((sda));
extern short g_current_music_id[];
extern int g_pad_held_flags;
extern u8 g_lift_scene_flag;

extern int IsPointInCuboid(void *, int);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern void moby_activate_group_entities(void *);
extern void moby_set_flag_bit(void *, int);
extern int level_l00_call_module_handler_with_arg_10(int, int);
extern int flag_set_first_pending(void *);
extern void SetHeroMode(int, int, void *);
extern void script_queue_keyed_request(int, int);
extern void part_update_slot_triggered_record(void *);
extern int guard_is_defeated(void *);
extern void moby_mark_table_entry_flagged(int);
extern void level_capture_checkpoint_state(void *, void *);
extern void hero_reset_carried_objects(int); /* the parameter is unused */
extern int lift_is_moving(void *);
extern void lift_request_start(void *);
extern void DeleteMoby(void *);
extern void lift_set_moving_state(void *);
extern void moby_set_state(void *, int, int);
extern s32 hero_l00_set_move_state(int, int);
extern int fast_dec_word_timer(void *);
extern float FastSin(float);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void snd_queue_level_jingle(Moby *);

/* Runs the prison lift scene: waits for the player, rides the lift, shows the guard and panel text, switches the music and opens the door. */
void lift_scene_update(Moby *moby) {
    PrisonLiftState *state = moby->pvars;
    unsigned char *lift = g_moby_l14_pool + state->lift * 256;
    unsigned char *panel = g_moby_l14_pool + state->panel * 256;
    unsigned char *guard = g_moby_l14_pool + state->guard * 256;
    PrisonQword pos;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        state->fadeLength = 0x7D;
        if (g_moby_group_flags[state->text5C + g_current_map_index * 16] & 0x80) {
            if (IsPointInCuboid(g_hero_position, state->enterTrigger)) {
                hero_reset_position_and_direction(g_platform_projection_table + state->doorCamera * 128 + 0x30,
                                  g_platform_projection_table + state->doorCamera * 128 + 0x70, 0, 1);
                *(short *)(g_hero_position + 0x247C) = 0;
                g_item_owned_flags[2] = 1;
                g_help_unlocked_flags[2] = 1;
                g_item_owned_flags[3] = 1;
                g_help_unlocked_flags[3] = 1;
            }
            if (g_moby_group_flags[state->zone60 + g_current_map_index * 16] & 0x80) {
                moby_activate_group_entities(moby);
                moby_set_flag_bit(g_moby_l14_pool + state->door * 256, 1);
            }
            moby_set_state(moby, 7, -1);
        } else {
            *(short *)(g_hero_position + 0x247C) = 1;
            g_item_owned_flags[2] = 0;
            g_help_unlocked_flags[2] = 0;
            g_item_owned_flags[3] = 0;
            g_help_unlocked_flags[3] = 0;
            if (g_moby_group_flags[state->text58 + g_current_map_index * 16] & 0x80) {
                moby_activate_group_entities(moby);
                moby_set_state(moby, 5, -1);
            } else if (g_moby_group_flags[state->text64 + g_current_map_index * 16] & 0x80) {
                moby_activate_group_entities(moby);
                moby_set_state(moby, 4, -1);
            } else if (g_moby_group_flags[state->text54 + g_current_map_index * 16] & 0x80) {
                moby_set_state(moby, 3, -1);
            } else if (g_lift_l14_scene_flag != 0) {
                moby_set_state(moby, 1, -1);
            } else {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 1:
        if (IsPointInCuboid(g_hero_position, state->enterTrigger)) {
            level_l00_call_module_handler_with_arg_10((int)g_lift_module_handler_arg, 1);
            g_lift_scene_mode = 2;
            g_lift_scene_count = 8;
            if (g_pad_held_flags & 0x10)
                moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            unsigned char *liftNow = g_moby_l14_pool + state->lift * 256;
            hero_reset_position_and_direction(liftNow + 0x10, liftNow + 0xF0, 0x6F, 1);
            SetHeroMode(1, 0x3F, liftNow);
            if (g_current_music_id[0] != state->music7C)
                script_queue_keyed_request(state->music7C, state->music88);
        }
        part_update_slot_triggered_record(moby);
        if (guard_is_defeated(guard)) {
            g_lift_scene_flag = 1;
            moby_mark_table_entry_flagged(state->text54);
            level_capture_checkpoint_state(moby->rot, moby->rot);
            state->nextState = 3;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            hero_reset_carried_objects(0);
            hero_reset_position_and_direction(moby->position, moby->rot, 0, 1);
            moby_activate_group_entities(moby);
            *(int *)(g_hero + 0x24CC) = g_player_stats;
            if (g_current_music_id[0] != state->music80)
                script_queue_keyed_request(state->music80, state->music88);
        }
        if (lift_is_moving(g_moby_l14_pool + state->panel * 256)) {
            moby_mark_table_entry_flagged(state->text64);
            level_capture_checkpoint_state(guard + 0x10, guard + 0xF0);
            state->nextState = 4;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            PrisonLiftEntity *beam;
            lift_request_start(panel);
            if (guard != 0 && guard[0x20] != 0xFE && guard[0x20] != 0xFD)
                DeleteMoby(guard);
            beam = (PrisonLiftEntity *)(g_moby_l14_pool + state->beam * 256);
            beam->target = 0;
            beam->flags = (beam->flags | 0x41) & ~0x1000;
            hero_reset_position_and_direction(guard + 0x10, guard + 0xF0, 0x6F, 1);
            SetHeroMode(1, 0x3F, lift);
            if (g_current_music_id[0] != state->music7C)
                script_queue_keyed_request(state->music7C, state->music88);
        }
        part_update_slot_triggered_record(moby);
        if (IsPointInCuboid(g_hero_position, state->exitTrigger)) {
            moby_mark_table_entry_flagged(state->text58);
            level_capture_checkpoint_state(&pos, panel + 0xF0);
            state->nextState = 5;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby)) {
            PrisonLiftEntity *beam;
            DeleteMoby(lift);
            beam = (PrisonLiftEntity *)(g_moby_l14_pool + state->beam * 256);
            beam->flags = (beam->flags & ~0x41) | 0x1000;
            beam->target = *(int *)(beam->info + 0x10);
            qcopy(&pos, g_platform_projection_table + state->gateCamera * 128 + 0x30);
            if (g_hero[0x22B4] == 1)
                hero_reset_carried_objects(0);
            hero_reset_position_and_direction(&pos, g_platform_projection_table + state->gateCamera * 128 + 0x70, 0, 1);
            lift_set_moving_state(panel);
            *(int *)(g_hero + 0x24CC) = g_player_stats;
            if (g_current_music_id[0] != state->music80)
                script_queue_keyed_request(state->music80, state->music88);
        }
        if (g_hero_mode_state != 2 && g_moby_l14_pool[state->switchEntity * 256 + 0x20] > 0x80) {
            moby_mark_table_entry_flagged(state->text5C);
            level_capture_checkpoint_state(g_platform_projection_table + state->doorCamera * 128 + 0x30,
                          g_platform_projection_table + state->doorCamera * 128 + 0x70);
            g_item_owned_flags[2] = 1;
            g_help_unlocked_flags[2] = 1;
            g_item_owned_flags[3] = 1;
            g_help_unlocked_flags[3] = 1;
            *(short *)(g_hero_position + 0x247C) = 0;
            moby_set_state(moby, 7, -1);
        }
        break;
    case 6:
        if (flag_set_first_pending(moby)) {
            state->waitTimer = state->fadeLength;
            state->fadeTimer = state->fadeLength * 2;
            hero_l00_set_move_state(HERO_STATE_STAND_STILL, 1);
        }
        if (fast_dec_word_timer(&state->waitTimer))
            moby_set_state(moby, state->nextState, -1);
        break;
    case 7:
        if (flag_set_first_pending(moby))
            state->frames = 0;
        if (g_hero_mode_state != 2 && state->frames >= 6 && g_current_music_id[0] != state->music84)
            script_queue_keyed_request(state->music84, state->music88);
        state->frames++;
        break;
    default:
        break;
    }
    if (state->fadeTimer != 0) {
        fast_dec_word_timer(&state->fadeTimer);
        state->volume = FastSin((float)state->fadeTimer * 1.5707964f / (float)state->fadeLength);
        gfx_add_draw_callback_third((void (*)(void *))snd_queue_level_jingle, moby);
    }
}

/* func_L14_00426D18 lives in the -g8 sibling file (it reads a count through $gp). */

extern short g_screen_adjust_offsets[];

extern void func_385CB8(unsigned int reg, unsigned long value);

extern void func_2EF6D8(int, int, int, int, int);

/* Queues the level jingle for the owner with the volume its state block asks for. */
void snd_queue_level_jingle(Moby *self)
{
    SndVars *vars;
    int fade_color;

    vars = self->pvars;
    fade_color = ((int)((1.0f - vars->unk_68) * 128.0f)) << 24;
    func_385CB8(0x42, 9);
    func_2EF6D8(0, g_screen_adjust_offsets[0xA9], 0, g_screen_adjust_offsets[0xA8], fade_color);
}


/* func_L14_00426F28 is defined in L14_003F4F98-g8.c (it reaches data through $gp). */


/* func_L14_00427250 lives in the -g8 sibling file (it reaches a global through $gp). */


/* func_L14_004281D0 is defined in L14_004281D0-g8.c (it reaches data through $gp and needs the quadword-copy profile). */

extern unsigned char *g_group_entity_lists[];

/* The same global as D_L14_001B259C, under a second name: this access is
   $gp-relative, that one absolute. */
extern unsigned char *D_L14_001B259C_1 __attribute__((sda));

/* Walks the moby id list of this moby's group (the last entry has the top bit set) and sets the
   u16 at pvars +0x316 on every live member of class 4395, probably to alert those guards. */
void group_marker_alert_guards(Moby *self)
{
    unsigned char *moby_pool;
    unsigned char *list_bytes;
    unsigned short *id_cursor;
    Moby *member;

    if (self->group == 0xFF)
        return;
    list_bytes = g_group_entity_lists[self->group];
    if (list_bytes == 0)
        return;
    id_cursor = (unsigned short *)list_bytes;
    moby_pool = D_L14_001B259C_1;
    for (;;) {
        member = (char *)(moby_pool + ((*id_cursor & 0x7FFF) << 8));
        if ((signed char)(s8)member->state >= 0) {
            if (*(signed short *)&member->oclass == 0x112B /* moby class 4395 */) {
                *(unsigned short *)((unsigned int)member->pvars + 0x316) = 1;
            }
        }
        if ((signed short)*id_cursor < 0)
            break;
        id_cursor++;
    }
}

/* func_L14_00428A08 lives in the -g8 sibling file (it reads a count through $gp). */

/* func_L14_00428BA0 lives in the -g8 sibling file (it reads two globals through $gp). */

/* func_L14_00428E68 is defined in L14_00428E68-g8.c. */

/* func_L14_004295D0 is defined in L14_004295D0-g8.c (it reaches data through $gp). */

/* Keeps the actor's walking animation in step with how far it moved this frame. */
void actor_update_walk_motion(Moby *self) {
    AranosActorVars *state = self->pvars;
    float delta[4] __attribute__((aligned(16)));
    fast_dec_word_timer((unsigned char *)state + 0x30c);
    fast_dec_word_timer((unsigned char *)state + 0x310);
    if (self->state_time < 65535)
        ++self->state_time;
    group_sync_counter(self, (unsigned char *)state + 0x308);
    FastVecSub(delta, self->position, state->unk_2D0);
    qcopy(state->unk_2D0, self->position);
    if (self->behavior == 1) {
        state->unk_2FC = FastAddRotations(state->unk_2FC, 0.2094395459f);
        enemy_attach_turn_child_parts(self, (unsigned char *)state + 0x300, 1, delta, state->unk_2FC);
    } else {
        state->unk_2FC = FastAddRotations(state->unk_2FC, 0.01163553074002266f);
        enemy_attach_turn_child_parts(self, (unsigned char *)state + 0x300, 0, delta, state->unk_2FC);
    }
    value_set_and_smooth(self, (unsigned char *)state + 0x230, 7, 1, 2.0f);
}


extern void *func_801234F0(float scale);

extern long long func_80131430(long long value);

extern long long func_80122B00(long long a, long long b);

extern void *func_80122DA8(void *a, long long b);

extern float func_80123298(long long a);

extern void func_80321F58(char *a0, int a1, int a2);

/* Fills the owner's screen slot with the width the display state reports. */
void hud_init_display_width_value(Moby *self)
{
    AranosHudInitVars *vars;
    void *operand;
    long long result;

    vars = self->pvars;
    if (self->state != 0)
        return;
    operand = func_801234F0(self->bsphere[3]);
    result = func_80131430(0x4000000000000000LL);
    result = func_80122B00(result, 0x4090000000000000LL);
    result = func_80122DA8(operand, result);
    vars->unk_10 = func_80123298(result);
    func_80321F58(self, 1, -1);
}

/* func_L14_0042FB10 is defined in L14_0042FB10-effect-g8.c. */

/* Per-object state of the sliding gate (func_L14_0042FDA8). */
typedef struct {
    int linked[4];
    int f10;
    int f14;
    int f18;
    int group;
} PrisonGateState;

/* A 0x100-byte entity record. */
typedef struct {
    char pad00[0x10];
    float pos[4];
    u8 mode;
    char pad21[3];
    int *next;
    char pad28[0xC];
    u16 flags;
    char pad36[0xD];
    u8 anim;
    char pad44[0x1C];
    u8 animFlags;
    char pad61[7];
    PrisonGateState *state;
    char pad6C[0xC];
    int f78;
    char pad7C[0x19];
    u8 f95;
    char pad96[2];
    int f98;
    char pad9C[0x5C];
    float angle;
    char padFC[4];
} PrisonEntity;

/* Gate logic: opens when the player nears, is hit open by linked objects, and
   hands off to the next object when it slides clear. */
void sliding_l14_gate_update(PrisonEntity *self)
{
    float work_vec[4] __attribute__((aligned(16)));
    float front[4] __attribute__((aligned(16)));
    float left[4] __attribute__((aligned(16)));
    float right[4] __attribute__((aligned(16)));
    /* Passed unwritten to the left/right additions below, as retail does; the matching code needs that. */
    float left_offset[4] __attribute__((aligned(16)));
    float right_offset[4] __attribute__((aligned(16)));
    PrisonGateState *state = self->state;
    int i;
    int entry;
    int group;
    PrisonEntity *other;
    char *base;

    if (self->mode == 0) {
        /* Mark the group's members busy. */
        if (g_group_entity_lists[group = state->group] && moby_count_group_not_in_state(group, -1) >= 2) {
            unsigned short *list;

            list = (unsigned short *)g_group_entity_lists[state->group];
            base = D_L14_001B259C_direct;
            do {
                entry = *list;
                other = (PrisonEntity *)(base + ((entry & 0x7FFF) << 8));
                other->flags |= 0x43;
            } while ((group = (short)*list++) >= 0);
        }

        if (vec_distance_xy(&self->pos, g_hero_position) < 6.0f && flag_is_third_pending_set(self) &&
            !IsPointInCuboid(g_hero_position, state->f14) &&
            !IsPointInCuboid(g_hero_position, state->f18)) {
            self->mode = 1;
            self->f78 = 0x24C102;
            if (self->anim != 1)
                anim_start_blended(self, 1, 0, 0);
            self->f98 = 0;

            /* Release the group's members. */
            if (g_group_entity_lists[group = state->group] && moby_count_group_not_in_state(group, -1) >= 2) {
                unsigned short *list;

                list = (unsigned short *)g_group_entity_lists[state->group];
                base = D_L14_001B259C_direct;
                do {
                    entry = *list;
                    other = (PrisonEntity *)(base + ((entry & 0x7FFF) << 8));
                    other->flags &= 0xFFBC;
                } while ((group = (short)*list++) >= 0);
            }
        } else if (IsPointInCuboid(g_hero_position, state->f14)) {
            self->mode = 5;
        }

        for (i = 0; i < 4; i++) {
            int id = state->linked[i];

            if (id != -1) {
                other = (PrisonEntity *)(D_L14_001B259C_gp + (id << 8));
                if (other->f95 || (s8)other->mode < 0) {
                    if (state->f10) {
                        self->mode = 2;
                        qcopy(work_vec, self->pos);
                        work_vec[2] += 1.0f;
                        prisonStartSound(2, 0, self);
                        SpawnExplosionEffects(self, g_identity_l14_matrix, work_vec, 0.0f, 0.0f, 10, 3, 16,
                            4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 0, 9, -1, 0, 0x810001);
                        return;
                    }
                    self->mode = 1;
                    if (self->anim != 1)
                        anim_start_blended(self, 1, 0, 0);
                    self->f98 = 0;
                }
            }
        }
    }

    if (self->mode == 1 && (self->animFlags & 2)) {
        self->mode = 3;
        self->f78 = 0x224C1;
        if (self->anim != 2)
            anim_start_blended(self, 2, 0, 0);
    }

    if (self->mode == 2) {
        work_vec[0] = FastCos(self->angle - 1.57079649f) * 0.3f;
        work_vec[1] = FastSin(self->angle - 1.57079649f) * 0.3f;
        work_vec[2] = 0;
        FastVecAdd(self->pos, self->pos, work_vec);
        qcopy(front, self->pos);
        qcopy(left, self->pos);
        qcopy(right, self->pos);
        front[2] += 0.75f;
        left[2] += 0.75f;
        right[2] += 0.75f;
        work_vec[0] = FastCos(self->angle) * 0.8f;
        work_vec[1] = FastSin(self->angle) * 0.8f;
        work_vec[2] = 0;
        work_vec[0] = FastCos(self->angle + 3.14159298f) * 0.8f;
        work_vec[1] = FastSin(self->angle + 3.14159298f) * 0.8f;
        work_vec[2] = 0;
        FastVecAdd(left, left, left_offset);
        FastVecAdd(right, right, right_offset);
        if (coll_test_point(front, 0.6f, 0, self) || coll_test_point(left, 0.68f, 0, self) || coll_test_point(right, 0.68f, 0, self)) {
            prisonStartSound(2, 0, self);
            SpawnExplosionEffects(self, g_identity_l14_matrix, front, 0.0f, 0.0f, 10, 3, 16,
                4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 0, 9, -1, 0, 0x810001);
            DeleteMoby(self);
            return;
        }
    }

    if (self->mode == 3 && IsPointInCuboid(g_hero_position, state->f14)) {
        self->mode = 4;
        if (self->anim != 3)
            anim_start_blended(self, 3, 0, 0);
    }

    if (self->mode == 4 && (self->animFlags & 2)) {
        self->mode = 5;
        self->f98 = self->next[4];
        if (self->anim)
            anim_start_blended(self, 0, 0, 0);
    }
}


/* func_L14_00430410 is defined in L14_00430410-g8.c. */

extern float func_2F6DA0(float x);

/* Wraps an angle into the range of one full turn. */
float math_wrap_angle_full_turn(float x)
{
    return func_2F6DA0(x * 0.15915494f) * 6.2831855f;
}

/* Builds a camera-facing quad and rotates its texture coordinates about their center. */
void gfx_draw_rotated_billboard(void *position, int texture, int color, int mode,
                     float scale, float distance, float angle)
{
    PrisonQuad quad;
    float centered_uv[2];
    float forward[4], right[4], up[4], center[4], offset[4];
    PrisonMatrix matrix;
    float cos_angle, sin_angle;
    int i, j;
    char *u_cursor, *v_cursor;
    float (*corner)[4], (*matrix_row)[4];

    gfx_init_quad_packet_state(&quad, texture, mode, 128);
    quad.mode = 5;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;
    quad.uv[0][0] = 0; quad.uv[0][1] = 0;
    quad.uv[1][0] = 0; quad.uv[1][1] = 1;
    quad.uv[2][0] = 1; quad.uv[2][1] = 0;
    quad.uv[3][0] = 1; quad.uv[3][1] = 1;
    cos_angle = FastCos(angle);
    sin_angle = FastSin(angle);
    /* Walk the whole packet so the final cursors remain within its storage. */
    v_cursor = (char *)&quad + 0x54;
    u_cursor = (char *)&quad + 0x50;
    for (i = 3; i >= 0; i--) {
        centered_uv[0] = *(float *)u_cursor - 0.5f;
        centered_uv[1] = *(float *)v_cursor - 0.5f;
        *(float *)u_cursor = centered_uv[0] * cos_angle - centered_uv[1] * sin_angle;
        *(float *)v_cursor = centered_uv[0] * sin_angle + centered_uv[1] * cos_angle;
        *(float *)u_cursor += 0.5f;
        u_cursor += 8;
        *(float *)v_cursor += 0.5f;
        v_cursor += 8;
    }
    qcopy(center, position);
    FastVecSub(forward, g_tether_l14_origin_vec, center);
    vec_scale_to_length(forward, forward, 1.0f);
    FastVecCross(right, forward, g_hero_state_block);
    vec_scale_to_length(right, right, 1.0f);
    FastVecCross(up, right, forward);
    FastVecScale(offset, forward, distance);
    FastVecAdd(center, center, offset);
    matrix.v[0] = g_billboard_matrix.v[0];
    matrix.v[1] = g_billboard_matrix.v[1];
    matrix.v[2] = g_billboard_matrix.v[2];
    matrix.v[3] = g_billboard_matrix.v[3];
    corner = quad.pos;
    matrix_row = (float (*)[4])&matrix;
    for (j = 3; j >= 0; j--, corner++) {
        FastVecScale(*corner, *matrix_row, scale);
        matrix_row++;
        transform_vector(*corner, *corner, forward);
    }
    VU1_addGSregister(0x47, 0x53001);
    draw_world_quad(&quad, 0, 0);
    VU1_addGSregister(0x47, 0x5360B);
}

/* func_L14_00430B70 is defined in L14_00430B70-visual.c. */

/* func_L14_00430E08 is defined in L14_00430B70-visual.c. */

/* Distinct no-op entries: the first is called directly, the second by the moby table. */
/* Does nothing. Used where a handler is required but no update is needed. */
void level_noop_handler_a(void *object)
{
}

/* Does nothing. A second empty handler, used by the moby table. */
void level_noop_handler_b(void *object)
{
}

extern void moby_set_state(void *, int, int);
extern int math_random_int_range(int, int);
extern int flag_set_first_pending(void *);
extern void snd_stop_voice(int);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern char g_sound_state[];
extern void gfx_draw_scrolling_surface_quad(void *);

/* Plays a looping ambient sound with random pauses and draws the moby's surface every frame. */
void ambient_sound_surface_update(Moby *object)
{
    int *vars = object->pvars;
    switch ((unsigned char)(s8)object->state) {
    case 0:
        vars[10] += 63;
        vars[11] += 63;
        vars[12] += 63;
        vars[13] += 63;
        vars[14] += 63;
        vars[15] = 10;
        vars[16] = -1;
        moby_set_state(object, 1, -1);
        break;
    case 1:
        moby_set_state(object, math_random_int_range(2, 3), -1);
        break;
    case 2:
        if (flag_set_first_pending(object)) {
            if (vars[16] != -1 && ((PrisonSoundAnchor *)(g_sound_state + vars[16] * 112))->owner == object && ((PrisonSoundAnchor *)(g_sound_state + vars[16] * 112))->active)
                snd_stop_voice(vars[16]);
            vars[16] = -1;
            vars[3] = math_random_int_range(vars[0], vars[1]);
        }
        if (((PrisonSoundAnchor *)(g_sound_state + vars[16] * 112))->owner != object || !((PrisonSoundAnchor *)(g_sound_state + vars[16] * 112))->active)
            vars[16] = prisonStartSound(0, 4, object);
        if (fast_dec_word_timer(vars + 3))
            moby_set_state(object, 1, -1);
        break;
    case 3:
        if (flag_set_first_pending(object)) {
            if (vars[16] != -1 && ((PrisonSoundAnchor *)(g_sound_state + vars[16] * 112))->owner == object && ((PrisonSoundAnchor *)(g_sound_state + vars[16] * 112))->active)
                snd_stop_voice(vars[16]);
            vars[16] = -1;
            vars[3] = math_random_int_range(vars[0], vars[1]);
        }
        if (((PrisonSoundAnchor *)(g_sound_state + vars[16] * 112))->owner != object || !((PrisonSoundAnchor *)(g_sound_state + vars[16] * 112))->active)
            vars[16] = prisonStartSound(1, 4, object);
        if (fast_dec_word_timer(vars + 3))
            moby_set_state(object, 1, -1);
        break;
    }
    gfx_add_draw_callback_third(gfx_draw_scrolling_surface_quad, object);
}
