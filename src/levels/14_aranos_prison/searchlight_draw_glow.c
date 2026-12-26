#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPartVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *unk_14;
} AranosPartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosGfxDraw2Vars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x8];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ f32 core_width;
    /* 0x44 */ f32 halo_width;
} AranosGfxDraw2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPrisonPulsingTintVars {
    /* 0x00 */ s32 moby_index;
    /* 0x04 */ f32 phase;
} AranosPrisonPulsingTintVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AranosMobyActivateVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} AranosMobyActivateVars;

extern int g_searchlight_glow_color_a __attribute__((sda));
extern int g_searchlight_glow_color_b;
extern int g_vram_zbuffer_address;

extern int FastTweenColor(int a, int b, float c);
extern void func_385CB8(unsigned int reg, unsigned long value);
extern void func_3030C0(int, int, int, int, int, int);

/* Draws a screen-wide additive color wash, blended between two glow colors by the beam level in
   the moby's pvars. */
void searchlight_draw_glow(Moby *self)
{
    char *vars;
    int color;

    vars = self->pvars;
    color = FastTweenColor(g_searchlight_glow_color_a, g_searchlight_glow_color_b, *(float *)vars);
    func_385CB8(0x42, 0x8000000044UL);
    func_3030C0(0, 0, 600, 500, color, 0);
    func_385CB8(0x4E, 0x1000000UL | (g_vram_zbuffer_address >> 13));
}

extern float g_searchlight_effect_x __attribute__((sda));
extern float g_searchlight_effect_y __attribute__((sda));


extern void *cam_alloc_override_slot(int size);

extern void cam_end_override(void *block);

extern int IsPointInCuboid(void *, int);

typedef struct {
    float x;
    float y;
} EffectPair;

/* While the hero is inside one of the four cuboids listed in the pvars, holds a camera override
   slot and writes the two effect settings into it; otherwise releases the slot. */
void part_update_slot_triggered_record(Moby *self)
{
    AranosPartVars *vars = self->pvars;
    int *cuboid_id = (int *)((char *)vars + 0x20);
    int i;

    for (i = 0; i < 4; i++, cuboid_id++) {
        if (*cuboid_id != -1 && IsPointInCuboid(&g_hero.motion, *cuboid_id) != 0) {
            if (vars->unk_14 == 0) {
                vars->unk_14 = cam_alloc_override_slot(5);
            }
            (((EffectPair *)vars->unk_14))->x = g_searchlight_effect_x;
            (((EffectPair *)vars->unk_14))->y = g_searchlight_effect_y;
            return;
        }
    }

    if (vars->unk_14 != 0) {
        cam_end_override(vars->unk_14);
        vars->unk_14 = 0;
    }
}

/* The light object: state byte, an update flag, the visibility flags, its state block,
   a frame counter and a word cleared when it shuts down. */
typedef struct PrisonLight {
    u8 pad00[0x20];
    u8 state;            /* 0x20 */
    u8 pad21[0x10];
    u8 update;           /* 0x31 */
    u8 pad32[2];
    u16 flags;           /* 0x34 */
    u8 pad36[0x32];
    struct PrisonLightState *vars; /* 0x68 */
    u8 pad6C[0x2A];
    u16 frames;          /* 0x96 */
    u32 pending;         /* 0x98 */
} PrisonLight;

/* Its state block: the beam level, the done flag and the sound slot. */
typedef struct PrisonLightState {
    float level;         /* 0x0 */
    int done;            /* 0x4 */
    int sound;           /* 0x8 */
} PrisonLightState;

/* A sound slot as seen from D_00188660 plus 0x70 per slot number. */
typedef struct { char pad[0x74]; unsigned char active; char gap[0x13]; void *owner; } PrisonSoundAnchor;
extern char g_sound_state[];
extern char g_searchlight_handler_data_a[], g_searchlight_handler_data_b[];
extern int g_frame_tick_counter;
extern int g_searchlight_period SDATA(D_L14_001B17C0);
extern float g_searchlight_level_scale SDATA(D_L14_001B17C4);
extern float g_searchlight_level_offset SDATA(D_L14_001B17C8);
extern float g_searchlight_approach_rate SDATA(D_L14_001B17D0);
extern float g_searchlight_decay_rate MACRO_ADDR;

extern void moby_set_state(void *self, int state, int mode);
extern void *moby_get_hit(void *a0, int a1, int a2);
extern int flag_is_third_pending_set(void *);
extern int PlayMobySound(int a, int b, void *self);
extern void snd_stop_voice(int);
extern float IntToFloat(int);
extern float FastSin(float);
extern float ApproachValue(float *, float, float);
extern void DeleteMoby(void *a0);
extern void level_l00_call_module_handler_with_arg_9(int, int);
extern void gfx_add_draw_callback_first(void *, void *);
extern void part_spawn_spark_side(void *);

/* A prison searchlight: waits for the alarm, sweeps while it lasts, then fades out. */
/* Updates the prison searchlight: waits for the alarm, sweeps its beam, then fades out. */
void searchlight_update(PrisonLight *object)
{
    PrisonLightState *state = object->vars;
    float angle, denominator;
    int period, ticks;
    unsigned int counter, previous;
    unsigned short flags;

    switch (object->state) {
    case 0:
        moby_set_state(object, 1, -1);
        state->sound = -1;
        break;
    case 1:
        if (g_hero.vehicle_mode != HERO_AS_CLANK)
            break;
        if (object->update)
            part_spawn_spark_side(object);
        if (moby_get_hit(object, 0x10000, 0) || flag_is_third_pending_set(object)) {
            level_l00_call_module_handler_with_arg_9((int)g_searchlight_handler_data_a, 240);
            moby_set_state(object, 2, -1);
        }
        if (((PrisonSoundAnchor *)(g_sound_state + state->sound * 112))->owner != object || !((PrisonSoundAnchor *)(g_sound_state + state->sound * 112))->active)
            state->sound = PlayMobySound(0, 4, object);
        break;
    case 2:
        ticks = g_frame_tick_counter;
        period = g_searchlight_period;
        angle = IntToFloat(ticks % period);
        denominator = IntToFloat(period);
        angle *= 6.2831855f;
        angle /= denominator;
        angle = FastSin(angle - 3.1415927f);
        ApproachValue(&state->level, g_searchlight_level_scale * angle + g_searchlight_level_offset, g_searchlight_approach_rate * 0.016666668f);
        gfx_add_draw_callback_first((void *)searchlight_draw_glow, object);
        counter = object->frames;
        previous = counter++;
        object->frames = counter;
        if (previous >= 181)
            state->done = 1;
        if (state->sound != -1 && ((PrisonSoundAnchor *)(g_sound_state + state->sound * 112))->owner == object && ((PrisonSoundAnchor *)(g_sound_state + state->sound * 112))->active)
            snd_stop_voice(state->sound);
        state->sound = -1;
        if (!g_hero.vehicle_mode) {
            level_l00_call_module_handler_with_arg_9((int)g_searchlight_handler_data_b, 240);
            flags = object->flags;
            object->pending = 0;
            flags |= 0x41;
            flags &= 0xefff;
            object->flags = flags;
            moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        gfx_add_draw_callback_first((void *)searchlight_draw_glow, object);
        ApproachValue(&state->level, 0.0f, g_searchlight_decay_rate * 0.016666668f);
        if (state->level == 0.0f)
            DeleteMoby(object);
        break;
    }
}

extern float g_protopet_distance_threshold __attribute__((sda));
extern int moby_apply_damage_to_object(char *a0, char *a1, int a2);
extern void part_spawn_explosion_with_sparks(char *a0, char *a1, float f12, float f13, int a2);
extern void SetDeathBits(char *a0, int a1, int a2);

/* Resets the moby's scale when its model says so, then lets it fall or die. */
/* Updates a falling object that dies when it runs out of health or drops too low, and fixes the size of its Protopet child. */
void protopet_holder_update(char *moby)
{
    Moby *self = moby;
    char *vars;
    char *child_model;
    char *child;

    vars = self->pvars;
    child = (char *)moby_get_hit(moby, 0x10000, 1);
    if (child != 0) {
        child_model = *(char **)(child + 0x20);
        if (child_model != 0 && *(short *)(child_model + 0xAA) == MOBY_CLASS_PROTOPET) {
            if (self->in_view == 0)
                *(float *)(child + 0x2C) = 0.0f;
            else
                *(float *)(child + 0x2C) = 1.0f;
        }
    }
    moby_apply_damage_to_object(self, vars + 0x60, 0);
    if (*(float *)(vars + 0x20) <= 0.0f) {
        part_spawn_explosion_with_sparks(self, self->position, 1.0f, 13.0f, -1);
        SetDeathBits(self, 0, 3);
        DeleteMoby(self);
    } else if (self->position[2] < g_protopet_distance_threshold) {
        SetDeathBits(self, 0, 3);
        DeleteMoby(self);
    }
}

extern float g_ribbon_l14_uv_scroll __attribute__((sda));
extern float g_ribbon_scroll_speed __attribute__((sda));
extern int g_ribbon_l14_draw_param_a __attribute__((sda));
extern int g_ribbon_l14_draw_param_b __attribute__((sda));
extern int g_ribbon_pair_color_a __attribute__((sda));
extern int g_ribbon_pair_color_b __attribute__((sda));
extern float g_ribbon_fade_start __attribute__((sda));
extern float g_ribbon_fade_end __attribute__((sda));
extern float g_ribbon_end_scale __attribute__((sda));
extern float g_ribbon_fade_rate __attribute__((sda));
extern char g_ribbon_buffers[][0x280];
extern void DrawPrisonScrollingRibbonWithHalo(char *, char *, int, int, int, float, float, float);

/* Draws the two glowing ribbons of the moby, scrolling the texture a little each frame. */
void gfx_draw_ribbon_pair(Moby *object) {
    AranosGfxDraw2Vars *state = object->pvars;

    g_ribbon_l14_uv_scroll -= g_ribbon_scroll_speed;
    if (g_ribbon_l14_uv_scroll <= -8.0f)
        g_ribbon_l14_uv_scroll += 8.0f;
    DrawPrisonScrollingRibbonWithHalo(object, g_ribbon_buffers[state->unk_38],
        g_ribbon_l14_draw_param_a, g_ribbon_l14_draw_param_b, state->unk_2C - 2,
        state->core_width, state->halo_width, g_ribbon_end_scale);
    DrawPrisonScrollingRibbonWithHalo(object, g_ribbon_buffers[state->unk_38] + 0x140,
        g_ribbon_pair_color_a, g_ribbon_pair_color_b, state->unk_2C,
        g_ribbon_fade_start, g_ribbon_fade_end, g_ribbon_fade_rate);
}

extern int g_moby_l14_pool __attribute__((sda));

extern int hero_is_current_selected_id(char *self);
extern void moby_set_flag_bit(int table, int mode);
extern int flag_set_first_pending(char *self);
extern float FastAddRotations(float a, float b);
extern float FastSin(float a);
extern int FastTweenColor(int a, int b, float c);

/* Pulses the moby's tint, gray while idle and amber once triggered. When the hero is on it in
   state 0 (probably standing on it), it sets a flag on the linked moby, if any, and switches to
   state 1. */
void pulsing_tint_update(Moby *self)
{
    AranosPrisonPulsingTintVars *vars = self->pvars;
    int color_a = 0x808C8C8C;
    int color_b = 0x80282828;
    int moby_index;
    float phase;
    int target_color;

    switch (self->state) {
    case 0:
        if (hero_is_current_selected_id(self) != 0) {
            moby_index = vars->moby_index;
            if (moby_index != -1) {
                moby_set_flag_bit(g_moby_l14_pool + (moby_index << 8), 1);
            }
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        if (flag_set_first_pending(self) != 0) {
            PlayMobySound(0, 0, self);
        }
        color_a = 0x80468CDC;
        color_b = 0x801E78AA;
        break;
    }
    phase = FastAddRotations(vars->phase, 0.10762865f);
    vars->phase = phase;
    target_color = FastTweenColor(color_a, color_b, FastSin(phase) * 0.5f + 0.5f);
    self->glow_color = FastTweenColor(self->glow_color, target_color, 0.15f);
}

/* The id-list walks below (func_L14_00426D18, func_L14_00428A08, func_L14_00428BA0) read
   D_L14_001B259C as a bare symbol, while the `sda` int above reaches the same word through $gp.
   The assembler takes the last `.extern` size it has seen: the second name's 12 bytes (bare
   `lui`/`lw`) must come after the 4 bytes of the int's, so these functions follow
   func_L14_00409B20. D_L14_001B25B8 is a plain int: its `.extern` comes last in the file, which
   leaves a load in a branch delay slot on $gp and every other load on `lui`/`lw`. */
extern unsigned short *g_group_entity_lists[];
extern int g_group_link_limit;
extern unsigned char *D_L14_001B259C_base[3] __asm__("D_L14_001B259C") __attribute__((sda));

/* Sets the flag bit (+0xBE, 4) of every entity in the id list the state's group word names,
   unless the word is -1. */
void moby_activate_group_entities(Moby *self)
{
    AranosMobyActivateVars *vars = self->pvars;
    unsigned short *id_entry;
    unsigned char *entity;

    if (vars != 0 && vars->unk_38 != -1) {
        for (id_entry = g_group_entity_lists[vars->unk_38];
             (vars->unk_38 & 0xFF) != 0xFF && vars->unk_38 <= g_group_link_limit &&
             id_entry != 0 && ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[vars->unk_38]);
             id_entry++) {
            entity = D_L14_001B259C_base[0] + ((*id_entry & 0x7FFF) << 8);
            if (entity == 0)
                break;
            moby_set_flag_bit((int)entity, 1);
        }
    }
}

/* Overlays for an owner (L14Obj) and the state block it points to (L14Cfg); only the fields the
   next two functions touch are named. Typed member accesses are what give retail's order of the
   compare's two loads (the scalar global first): with `*(int *)(p + off)` casts the field load
   is scheduled ahead of it. */
typedef struct {
    char pad0[0x220];
    float joint_position[4];
    char pad1[0x324 - 0x230];
    float scale;
    float angle;
    float blend;
    int joint_frame;
} L14Cfg;

typedef struct {
    char pad0[0x20];
    unsigned char kind;
    unsigned char group;
    char pad1[0x31 - 0x22];
    unsigned char live;
    char pad2[0x68 - 0x32];
    L14Cfg *cfg;
    char pad3[0x78 - 0x6C];
    int tint;
    char pad4[0xAA - 0x7C];
    short cls;
} L14Obj;

typedef struct {
    int a;
    int b;
} L14ColorPair;

extern void group_marker_draw(L14Obj *);
extern L14ColorPair g_group_marker_colors[];
extern void moby_transform_joint_point(void *moby, int joint, void *out);

/* Advances the owner's pulse (the angle, then the blend it gives), tints the owner with the
   first colour pair and, when its stamp is not the current one, refreshes every live class-0x112B
   entity of its group (joint 0 position into +0x220, then the stamp) and queues
   func_L14_00428BA0 for the owner. */
void group_marker_update_pulse(L14Obj *self)
{
    L14Cfg *vars = self->cfg;
    L14ColorPair colors = g_group_marker_colors[0];
    unsigned short *id_entry;
    L14Obj *member;
    L14Cfg *member_vars;
    float angle;
    float blend;

    angle = FastAddRotations(vars->angle, 0.20943954f);
    vars->angle = angle;
    blend = FastSin(angle) * 0.5f + 0.5f;
    vars->blend = blend;
    self->tint = FastTweenColor(colors.a, colors.b, blend);
    if (vars->joint_frame != g_frame_tick_counter) {
        for (id_entry = g_group_entity_lists[self->group];
             self->group != 0xFF && self->group <= g_group_link_limit && id_entry != 0 &&
             ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[self->group]);
             id_entry++) {
            member = (L14Obj *)(D_L14_001B259C_base[0] + ((*id_entry & 0x7FFF) << 8));
            if (member == 0)
                break;
            if (member->live != 0) {
                if (member->cls == 0x112B /* moby class 4395 */) {
                    /* two tests, as retail has them: `!= 0xFE && != 0xFD` is folded into one */
                    if (member->kind != 0xFE) {
                        if (member->kind != 0xFD) {
                            member_vars = member->cfg;
                            moby_transform_joint_point(member, 0, &member_vars->joint_position);
                            member_vars->joint_frame = g_frame_tick_counter;
                        }
                    }
                }
            }
        }
        gfx_add_draw_callback_first((void *)group_marker_draw, self);
    }
}

/* D_L14_001B18D0 is only used for its address, taken through $gp. D_L14_001B18E0 is one 8-byte
   object: its first word is loaded in a branch delay slot (so on $gp), its second as a bare
   symbol, which is how retail loads the two colours. */
extern int g_group_marker_scale_vec __attribute__((sda));
extern int g_group_marker_tween_colors[2];
extern void FastVecScale(void *out, void *in, float scale);
extern void transform_vector(void *a, void *b, void *c);
extern void gfx_l00_draw_billboard_quad(void *buf, int color, float f12, float f13);

/* For every live class-0x112B entity in the owner's group, builds the marker's vector from the
   entity's size and stored position and hands it to func_L00_00325AE8 with the second colour
   pair blended by the entity's pulse. */
void group_marker_draw(L14Obj *self)
{
    unsigned short *id_entry;
    unsigned short *list;
    L14Obj *member;
    L14Cfg *member_vars;
    float position[4];

    if (self->group == 0xFF)
        return;
    list = g_group_entity_lists[self->group];
    if (list == 0)
        return;
    for (id_entry = list; self->group != 0xFF && self->group <= g_group_link_limit && id_entry != 0 &&
                ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_group_entity_lists[self->group]);
         id_entry++) {
        member = (L14Obj *)(D_L14_001B259C_base[0] + ((*id_entry & 0x7FFF) << 8));
        if (member == 0)
            break;
        if (member->live != 0) {
            if (member->cls == 0x112B /* moby class 4395 */) {
                if (member->kind != 0xFE) {
                    if (member->kind != 0xFD) {
                        member_vars = member->cfg;
                        FastVecScale(position, &g_group_marker_scale_vec, member_vars->scale);
                        transform_vector(position, position, &member_vars->joint_position);
                        gfx_l00_draw_billboard_quad(position,
                                          FastTweenColor(g_group_marker_tween_colors[0], g_group_marker_tween_colors[1],
                                                        member_vars->blend),
                                          member_vars->scale * 0.2f, 0.08f);
                    }
                }
            }
        }
    }
}
