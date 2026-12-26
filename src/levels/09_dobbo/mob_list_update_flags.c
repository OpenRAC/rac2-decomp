#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} DobboDebrisVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SubObjectVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 pad_29[0x6];
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x58];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x14];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ u8 pad_A8[0x270];
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 pad_31C[0x8];
    /* 0x324 */ s32 save;
    /* 0x328 */ u8 pad_328[0x2];
    /* 0x32A */ s16 wrap;
    /* 0x32C */ u8 pad_32C[0x5C];
    /* 0x388 */ f32 unk_388;
    /* 0x38C */ u8 pad_38C[0x60];
    /* 0x3EC */ f32 keep;
} SubObjectVars;

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateBeamLinkEmitterVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0x18];
    /* 0x80 */ f32 max_distance;
    /* 0x84 */ u8 pad_84[0x8];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x2];
    /* 0x92 */ s16 timer;
    /* 0x94 */ f32 radius;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u16 unk_9C;
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ s16 unk_A0;
    /* 0xA2 */ s16 unk_A2;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
} UpdateBeamLinkEmitterVars;

/* The private data of the object, as far as this file uses it. */
typedef struct CounterVars {
    /* 0x00 */ u8 pad_00[0x154];
    /* 0x154 */ s32 unk_154;
} CounterVars;

extern int g_beam_slot_angle_x[] MACRO_ADDR;
extern int g_beam_slot_angle_y[] MACRO_ADDR;
extern int g_beam_slot_angle_z[] MACRO_ADDR;
extern int g_beam_slot_light_handle[] MACRO_ADDR;
extern int g_beam_slot_light_handle_alt[] MACRO_ADDR;
extern int g_beam_slot_third_value[] MACRO_ADDR;
extern int g_beam_slot_flag[] MACRO_ADDR;

extern void VU1_addGSregister(int, unsigned long long);
extern void gfx_append_vectors_to_packet(int, int, unsigned long, int, unsigned long);
extern void scale_vector_xyz_in_place(void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern int fast_bsphere_check(void *, float);
extern int level_is_resident_flag_clear(void);
extern float g_beam_slot_uv_scroll[16] MACRO_ADDR;
extern char g_beam_strip_buffers[][0x60];
extern int g_beam_slot_state_2[16] MACRO_ADDR;
extern unsigned char *g_sound_slot_ptrs[16][2];
extern float IntToFloat(int);
extern void gfx_queue_draw_callback(void *, void *);


extern void DrawDobboPairedGlowQuads(void *, int, int);
extern void DrawBeamLinkStrip(int, int, void *, int, int, int, int, int);


extern unsigned char g_bouncing_weapon_index;
extern void FastVecScale(void *, void *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern void part_l00_spawn_impact_burst(void *, void *, void *);
extern void part_spawn_random_bubble(void *);

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
typedef struct { char pad[0x70]; float material; char tail[0x6C]; } Material;
extern unsigned char g_item_slot_to_record[];
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_l09_model_ptr __attribute__((sda));
extern int g_ripple_surface_handle __attribute__((sda)), g_ripple_surface_param __attribute__((sda));
extern Collision g_collision_l09_result;
extern Material g_item_l09_record_table[];
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern void part_emit_sparkle(void *);
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int GetCollHitMaterial(void);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern void vec_clear_128(void *);
extern char *moby_spawn_scaled_effect(void *, float);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void *part_spawn_water_drop(void *, void *, int, int);
extern void reflect_vector(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int fast_dec_word_timer(char *);
extern void table_clear_entry_flag(int);
extern void part_spawn_big_explosion(void *, void *, void *);

extern void FastVecAdd(char *, char *, char *);


/* Resident (boot) bodies that are placed in every level program: their addresses differ
   from level to level, so they are named by their boot catalogue name. */
extern int FastDecTimer(unsigned short *);
extern int fast_dec_byte_timer(unsigned short *);

/* same resident body, called here with three arguments */
extern void func_002A7750_3(unsigned char *, int, int);

extern void anim_start_blended(unsigned char *, int, int, int);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern float FastAddRotations(float, float);
extern void math_update_wrapped_angle_offset(unsigned char *, unsigned char *, unsigned char *, float, float, float);
extern void moby_scale_owner_words_by_angles(unsigned char *, unsigned char *, unsigned char *, float, float, float);
extern float math_spring_float_to_goal(unsigned char *, unsigned char *, float, float, float, float);

/* Shared level-runtime bodies this file reaches: the eight-argument record
   starter and the two-argument record stepper. */
extern void BuildObjectAttachmentTransforms();
extern void moby_update_attached_transforms(unsigned char *, unsigned char *);
/* the sixteen-float record starter, called here for its live-record flag */
extern int Spline_AdvanceByDistance(char *, char *, char *, char *, int, float);

extern unsigned int g_path_l09_table[];

/* Level 09 table of track pointers, indexed by a record byte. */
extern short *g_track_entry_table[];

extern float math_random_angle(void);
extern void beam_slot_clear_by_index(int);
extern void UpdateBeamLinkStrips(void *, int);
extern void DrawBeamLinks(Moby *);

/* func_L09_002F8BA0 is defined in L09_002F8BA0-draw-g8.c. */

typedef struct {
    unsigned char pad00[0x34];
    unsigned short flags;
    unsigned char pad36[0x68 - 0x36];
    unsigned int p68;
    unsigned char pad6C[0xAA - 0x6C];
    short type;
} Mob;

typedef struct {
    unsigned char pad00[0x30];
    int mode;
    unsigned char pad34[0x44 - 0x34];
    short count;
    unsigned char pad46[0x18C - 0x46];
    Mob *mobs[1];
} MobList;

extern MobList ref_L09_002F8FD8_00;
extern int g_current_map_index __attribute__((sda));
extern void anim_start_startup_animations(void);
extern void UpdateEquipmentPieces(void *);
extern void math_store_angle_update_result(void *, void *, int, int, float);
extern void gfx_add_draw_callback_first(void *, void *);
extern void gfx_draw_state_nine_pulsing_quad(void *);

/* Walks the level's list of mobs like func_L02_00300CE8; when the game state is 9 and the
   list's word at +0x30 is 1 it queues a callback. */
void mob_list_update_flags(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < ref_L09_002F8FD8_00.count; i++) {
        Mob *mob = ref_L09_002F8FD8_00.mobs[i];

        if (mob != 0 && mob->type == 0xE29)
            mob->flags |= 0x800;
        if (mob->type == 0xD54)
            UpdateEquipmentPieces(mob);
        if (mob != 0 && mob->type == 0xFA0 && mob->p68 != 0)
            math_store_angle_update_result(mob, (unsigned char *)mob->p68 + 0xC, 0x80AAAAD2, 0x80396464, 0.0610865355f);
    }
    if (g_current_map_index == 9 && ref_L09_002F8FD8_00.mode == 1)
        gfx_add_draw_callback_first(gfx_draw_state_nine_pulsing_quad, *(void **)((char *)&ref_L09_002F8FD8_00 + 0x194));
}




/* Moves a falling debris piece, bounces it off the world and, when it lands hard, bursts it into sparks. */
void debris_update_falling(Moby *obj) {
    struct {
        Vec old, velocity, normal;
        struct {
            Vec vector;
            char *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
        Vec position, spread;
    } frame;
    DobboDebrisVars *ctx = obj->pvars;
    char *position = obj->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, ctx, position);
    part_steer_effect_direction(ctx->unk_1C, ctx, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(ctx, ctx);
    vec_add_object_direction_scaled(position, ctx, 0.0030555557f);
    part_emit_sparkle(obj);
    frame.packet.moby = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material =
        ((Material *)((u32)g_item_l09_record_table + g_item_slot_to_record[12] * sizeof(Material)))->material;
    qcopy(&frame.packet.vector, ctx);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.kind = 2;
    frame.packet.class_id = (u16)obj->oclass;
    frame.packet.active = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && ctx->unk_08 < 0.0f) {
            char *effect;
            Vec *spread;
            RippleDisturb(g_ripple_surface_handle, g_ripple_surface_param, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->unk_14 = 1;
            vec_clear_128(ctx);
            ctx->unk_08 = -0.025000002f;
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_l09_result.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, 0.050000004f);
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(0.050000004f, 0.10833334f);
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the collision record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Collision *collision = &g_collision_l09_result;
            char *hit, *model;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == 0xC0) && ctx->timer > 0x121)
                    goto finish;
                reread = &g_collision_l09_result;
                model = reread->hit;
                if (*(int *)(model + 0x64) == g_debris_l09_model_ptr && *(short *)(model + 0xAA) != 0x336)
                    goto finish;
                obj->unk_BC = 1;
                qcopy(obj->position, &reread->point);
                reflect_vector(&frame.velocity, ctx, &reread->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
            } else {
                if (collision->count < 1)
                    goto finish;
                obj->unk_BC = 1;
                qcopy(obj->position, &collision->point);
                reflect_vector(&frame.velocity, ctx, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->unk_BC = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
finish:
    if (obj->unk_BC) {
        table_clear_entry_flag(ctx->unk_1C);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* Moves a drifting debris piece along the ground surface and bounces it off whatever it hits. */
void debris_update_ground(Moby *obj) {
    struct {
        Vec velocity, normal, old, surface;
        struct {
            Vec vector;
            char *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
    } frame;
    DobboDebrisVars *ctx = obj->pvars;
    char *position = obj->position;
    char *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.moby = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material = (g_bouncing_weapon_index + g_item_l09_record_table)->material;
    qcopy(&frame.packet.vector, ctx);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.kind = 2;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.class_id = (u16)obj->oclass;
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.active = 1;
    (ctx->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        collision = &g_collision_l09_result;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == 0xC0) && ctx->timer >= 0x122)
                goto finish;
            reread = &g_collision_l09_result;
            model = reread->hit;
            if (*(int *)(model + 0x64) == g_debris_l09_model_ptr && *(short *)(model + 0xAA) != 0x336)
                goto finish;
            obj->unk_BC = 1;
            {
                void *source = &reread->point;
                void *dest = obj->position;
                qcopy(dest, source);
            }
            reflect_vector(&frame.velocity, ctx, &reread->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
        } else {
            collision = &g_collision_l09_result;
            if (collision->count <= 0)
                goto finish;
            obj->unk_BC = 1;
            qcopy(position, &collision->point);
            reflect_vector(&frame.velocity, ctx, &collision->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->unk_BC = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
finish:
    if (obj->unk_BC) {
        table_clear_entry_flag(ctx->unk_1C);
        if (ctx->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(obj, &frame.velocity, &frame.normal);
    }
}



/* func_L09_0039BA18 is defined in L09_002F8BA0-light.c (-g for the pre-division nop pair). */

/* func_L09_003C0DF8 is defined in L09_002F8BA0-mover.c (its own MACRO_ADDR declarations). */

/* Two-state gate on the record's byte 0x20. In state 0, as long as the live
   word the sub-object opens with is not -1, the record is stamped 0xFF, the
   shared eight-argument starter is run on the sub-object's track block and the
   record flips to state 1. In state 1 the sub-object's first float is scaled by
   2*pi/21600 (a per-frame 1/100 s turn rate) and folded into the record's own
   angle before its track block is stepped again. */
void turn_record_update(unsigned char *moby) {
    Moby *self = moby;
    unsigned char *vars = self->pvars;
    switch (self->state) {
    case 0:
        if (*(long long *)vars == -1) {
            break;
        }
        {
            unsigned char stamp = 0xFF;
            self->update_dist = stamp;
        }
        BuildObjectAttachmentTransforms(self, vars + 0x30, 0x64, *(int *)(vars + 4), *(int *)vars,
                          -1, 7, 0);
        vars[0xC5A] = 1;
        self->state = 1;
        break;
    case 1:
        self->rot[0] = FastAddRotations(
            self->rot[0], *(float *)(vars + 8) * 0.000290888245f);
        moby_update_attached_transforms(self, vars + 0x30);
        break;
    }
}


/* Two-state step of a scripted record: while the state byte is clear a random
   duration in 150..200 is drawn and the record is marked active; in the active
   state the stored duration becomes a signed angle (0.000290888245f is
   2*pi/21600) which the resident step body folds into the record's angle. */
void random_l09_offset_anim_start(Moby *moby) {
    int type_data;
    unsigned char *type_stats;
    if (moby->state != 0)
        return;
    type_data = (int)moby->pclass;
    type_stats = *(unsigned char **)(type_data + 0x48);
    anim_start_blended(moby, 0,
                  (int)((float)type_stats[0x10] * ((float)((int)moby % 3) * 0.333f)), 1);
    func_002A7750_3(moby, 1, -1);
}

/* Same measured body as func_L09_003DDAA0, at its own place in the level. */
void random_l09_offset_anim_start_2(Moby *moby) {
    int type_data;
    unsigned char *type_stats;
    if (moby->state != 0)
        return;
    type_data = (int)moby->pclass;
    type_stats = *(unsigned char **)(type_data + 0x48);
    anim_start_blended(moby, 0,
                  (int)((float)type_stats[0x10] * ((float)((int)moby % 3) * 0.333f)), 1);
    func_002A7750_3(moby, 1, -1);
}

/* The record's state byte is a small switch, not an if/else chain: the retail
   compares it against 0 and 1 in turn and falls straight out for anything else.
   State 0 draws a random duration in 150..200 and marks the record active;
   state 1 converts the drawn duration to a signed angle and folds it into the
   record's angle through the resident step body. */
void random_turn_update(Moby *moby) {
    switch (moby->state) {
    case 0:
        moby->unk_BC = math_random_int_range(0x96, 0xC8);
        if (math_random_int_below(2) != 0) {
            moby->behavior = 1;
        }
        moby->state = 1;
        break;
    case 1:
        if (moby->behavior != 0) {
            moby->rot[1] = FastAddRotations(
                moby->rot[1], -((float)moby->unk_BC * 0.000290888245f));
        } else {
            moby->rot[1] = FastAddRotations(
                moby->rot[1], (float)moby->unk_BC * 0.000290888245f);
        }
        break;
    }
}

/* Arms the sub-object: the halfword 10 at 0x24, the angle 10.0f, the word
   at 0xA4 copied to 0x8C, the byte 3, the scale 1.0f and the live byte 0x2F,
   then the resident four-argument starter on the record. */
void sub_object_arm_defaults(Moby *moby) {
    SubObjectVars *state = moby->pvars;

    state->unk_20 = 10.0f;
    state->unk_24 = 10;
    state->unk_28 = 3;
    state->unk_30 = 1.0f;
    state->unk_2F = 1;
    state->unk_8C = state->unk_A4;
    func_002A7750_3(moby, 0, 1);
}


/* Advances the object's saturation counter while it is below 0xFFFF and runs
   the resident two-call teardown on the sub-object; the counter's guard is an
   unsigned `x < 0xFFFFu`, which cc1 prints as `0xFFFE < x`. */
void counter_tick_release_sounds(Moby *moby) {
    UpdateBeamLinkEmitterVars *vars = moby->pvars;
    if (moby->state_time < 0xFFFFu) {
        moby->state_time = moby->state_time + 1;
    }
    FastDecTimer((unsigned short *)&vars->timer);
    fast_dec_byte_timer((unsigned short *)((unsigned char *)vars + 0x90));
}


/* Region limits of the level: while `mode` is set, an object on the wrong side of `low` (or,
   in mode 2, of `high`) is not updated. */
typedef struct {
    int side;
    char pad04[8];
    int mode;
    char pad10[0x18];
    float low;
    char pad2C[0xC];
    float high;
} DobboLimits;
extern DobboLimits g_dobbo_limits;
extern void dobbo_handle_damage(unsigned char *);
extern int PlayMobySound(int, int, void *);
extern void DeleteMoby(void *);
extern void SetDeathBits(void *, int, int);
extern void FastVecSub(void *, void *, void *);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float,
                          float, int, float, int, int, int, int, int);
struct DobboMoby;
extern struct DobboMoby *SpawnBeamLink(void *, void *, struct DobboMoby *, struct DobboMoby *,
                                           int, float, float, float);
extern int ReserveDobboPairSlot(unsigned char *, unsigned char *, int, int);


/* Updates the beam-link emitter; outside the region limits it does nothing. The mode byte at
   +0x95 can move it to state 1 or 0, then the state at +0x20 runs the cycle: 1 waits for the
   timer at +0x92, then moves to 2; 2 waits for the animation flag, reloads the timer, plays
   sound 2 and spawns three pairs of beam links (class 0xD09) at joints i and i + 1, keeping a
   pair only when both links spawned, then moves to 3; 3 waits for the timer and moves to 4; 4
   moves back to 1 once the animation flag is set; 5 does the same to 4; and 6 destroys the
   emitter in an explosion. Every state but 6 then steps the emitter's counter and timers. */
void UpdateBeamLinkEmitter(Moby *object)
{
    UpdateBeamLinkEmitterVars *state;
    Moby *first;
    unsigned char *second;
    Vec point, direction;
    int i;

    if (g_dobbo_limits.mode) {
        if (object->position[2] < g_dobbo_limits.low && g_dobbo_limits.side == 1)
            return;
        if (g_dobbo_limits.low < object->position[2] && g_dobbo_limits.side == 0)
            return;
        if (g_dobbo_limits.mode == 2) {
            if (g_dobbo_limits.high < object->position[2] && g_dobbo_limits.side == 1)
                return;
            if (object->position[2] < g_dobbo_limits.high && g_dobbo_limits.side == 2)
                return;
        }
    }
    state = object->pvars;
    dobbo_handle_damage(object);
    /* the jump table has entries 0 to 4; 0, 3 and 4 do nothing */
    switch (object->behavior) {
    case 0:
    case 3:
    case 4:
        break;
    case 1:
        if (state->unk_64 == 1) {
            state->unk_8C = state->unk_A4;
            func_002A7750_3(object, 1, 2);
        }
        break;
    case 2:
        if (state->unk_64 != 1 && object->state == 1) {
            state->unk_8C = state->unk_A8;
            if (object->next_seq)
                anim_start_blended(object, 0, 0, 3);
            func_002A7750_3(object, 0, 1);
        }
        break;
    }
    /* the jump table starts at state 0, which only steps the timers */
    switch (object->state) {
    case 0:
        break;
    case 1:
        if (!state->timer) {
            if (object->next_seq != 1)
                anim_start_blended(object, 1, 0, 3);
            func_002A7750_3(object, 2, -1);
        }
        break;
    case 2:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            state->timer = state->unk_9C;
            if (object->next_seq != 2)
                anim_start_blended(object, 2, 0, 3);
            PlayMobySound(2, 0, object);
            for (i = 0; i < 6; i += 2) {
                vec_scale_to_length(&direction, object->rot_rows, state->unk_98 * (1.0f / 60.0f));
                moby_transform_joint_to_world(object, i, &point);
                first = (unsigned char *)SpawnBeamLink(&point, &direction,
                    (struct DobboMoby *)object, 0, (i / 2) * state->unk_A0 + state->unk_A2,
                    state->radius, (float)((unsigned char *)state)[0x34], state->max_distance);
                if (first && first->oclass == 0xD09 && first->state != MOBY_FREE && first->state != MOBY_DELETED) {
                    moby_transform_joint_to_world(object, i + 1, &point);
                    second = (unsigned char *)SpawnBeamLink(&point, &direction,
                        (struct DobboMoby *)object, (struct DobboMoby *)first,
                        (i / 2) * state->unk_A0 + state->unk_A2,
                        state->radius, (float)((unsigned char *)state)[0x34], state->max_distance);
                    /* the first link's partner */
                    *(unsigned char **)(((unsigned char *)first->pvars) + 0x24) = second;
                    if (second && *(short *)(second + 0xAA) == 0xD09 && second[0x20] != 254 &&
                        second[0x20] != 253)
                        ReserveDobboPairSlot(first, second, 1, 0);
                    else
                        DeleteMoby(first);
                }
            }
            func_002A7750_3(object, 3, -1);
        }
        break;
    case 3:
        if (!state->timer) {
            state->timer = state->unk_9E;
            if (object->next_seq != 3)
                anim_start_blended(object, 3, 0, 3);
            func_002A7750_3(object, 4, -1);
        }
        break;
    case 4:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (object->next_seq)
                anim_start_blended(object, 0, 0, 3);
            func_002A7750_3(object, 1, -1);
        }
        break;
    case 5:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            state->unk_8C = state->unk_A4;
            state->timer = state->unk_9E;
            if (object->next_seq != 3)
                anim_start_blended(object, 3, 0, 1);
            func_002A7750_3(object, 4, -1);
        }
        break;
    case 6:
        SetDeathBits(object, 0, 3);
        moby_transform_joint_to_world(object, 6, &direction);
        FastVecSub(&point, &direction, object->position);
        SpawnExplosionEffects(object, &point, &direction, 0, 0, 10, 3, 16, 4, 2, 9, 1, -1, 15, 1, 1, -1, 0,
                      0x810001);
        PlayMobySound(3, 0, object);
        DeleteMoby(object);
        return;
    }
    counter_tick_release_sounds(object);
}


typedef struct DobboMoby DobboMoby;

/* State block of a beam link (class 0xD09), at its +0x68. */
typedef struct {
    float direction[4];
    float velocity[4];
    DobboMoby *owner;
    DobboMoby *partner;
    float radius;
    float f2c;
    int timer;
    float max_distance;
    float duration_f;
    int hit_timer;
} DobboLinkState;

typedef struct {
    char pad00[0x24];
    float scale;
} DobboMobyClass;

/* Fields shared by the beam link and its owner. */
struct DobboMoby {
    char pad00[0x10];
    float position[4];
    unsigned char state;
    char pad21[2];
    unsigned char alpha;
    DobboMobyClass *cls;
    char pad28[4];
    float scale;
    unsigned char f30;
    unsigned char f31;
    unsigned short f32;
    unsigned short flags;
    char pad36[0x43 - 0x36];
    unsigned char f43;
    char pad44[4];
    float f48;
    char pad4C[0x60 - 0x4C];
    unsigned char f60;
    char pad61[0x68 - 0x61];
    DobboLinkState *data;
    char pad6C[0xAA - 0x6C];
    short type;
    char padAC[0xBC - 0xAC];
    unsigned char f_bc;
    char padBD[0xF0 - 0xBD];
    float rotation[3];
};

/* Spawns a beam-link moby (class 0xD09) at the given position with a random rotation, the
   class scale and the given direction, owner, partner link, radius, range and duration. A spawn
   without a partner also sets byte 0xBC. Returns the moby, or NULL if none was available. */
DobboMoby *SpawnBeamLink(void *position, void *direction, DobboMoby *owner, DobboMoby *partner,
                             int duration, float radius, float f2c, float max_distance)
{
    DobboMoby *moby = (DobboMoby *)CreateMoby(0xD09);
    DobboLinkState *state;

    if (moby) {
        moby->f30 = 255;
        moby->f32 = 255;
        moby->f31 = 1;
        state = moby->data;
        moby->rotation[2] = math_random_angle();
        moby->rotation[1] = math_random_angle();
        moby->rotation[0] = math_random_angle();
        moby->scale = moby->cls->scale;
        state->owner = owner;
        moby->flags |= 0x2200;
        qcopy(moby->position, position);
        qcopy(state->direction, direction);
        qzero(state->velocity);
        state->radius = radius;
        state->f2c = f2c;
        state->partner = partner;
        state->timer = duration;
        state->duration_f = IntToFloat(duration);
        state->max_distance = max_distance;
        moby->alpha = 0;
        /* stored as !partner: a plain 1 here is not what retail emits */
        if (!partner)
            moby->f_bc = !partner;
        if (moby->f43)
            anim_start_blended((unsigned char *)moby, 0, 0, 1);
        moby->f31 = 0;
        moby->f48 = 0.5f;
        moby->flags |= 1;
        func_002A7750_3((unsigned char *)moby, 0, -1);
    }
    return moby;
}

/* func_L09_003F69A0 is defined in L09_002F8BA0-g8.c (it reads a global through $gp). */

/* func_L09_003F6AB8 lives in the -g8.c brother: it loads a global through $gp. */

/* func_L09_003F6B28 is defined in L09_002F8BA0-beam-g8.c. */

/* Steps the beam-link slot table once per frame. State 0 clears all sixteen slots. State 1 walks
   them: a slot whose first moby has been destroyed is released, a slot in state 4 is handed to
   func_L09_003FB860, and any other live slot is handed to func_L09_003FB9F8 and moves to state 4.
   If any slot was handed over, func_L09_003FBF98 is queued on the moby to draw the links. */
void UpdateBeamLinkSlots(DobboMoby *moby)
{
    int i, count;
    int clearIndex;

    switch (moby->state) {
    case 0:
        for (clearIndex = 0; clearIndex < 16; clearIndex++) {
            g_beam_slot_state_2[clearIndex] = 0;
            g_sound_slot_ptrs[clearIndex][0] = 0;
            g_sound_slot_ptrs[clearIndex][1] = 0;
        }
        moby->state = 1;
        moby->f30 = 255;
        break;
    case 1:
        count = 0;
        for (i = 0; i < 16; i++) {
            if (g_beam_slot_state_2[i] == 1) {
                if ((signed char)g_sound_slot_ptrs[i][0][0x20] < 0) {
                    g_sound_slot_ptrs[i][0] = 0;
                    g_beam_slot_state_2[i] = 0;
                    g_sound_slot_ptrs[i][1] = 0;
                }
            } else if (g_beam_slot_state_2[i] == 4) {
                beam_slot_clear_by_index(i);
            } else if (g_beam_slot_state_2[i]) {
                count++;
                UpdateBeamLinkStrips(g_sound_slot_ptrs[i][0], i);
                g_beam_slot_state_2[i] = 4;
            }
        }
        if (count)
            gfx_queue_draw_callback(DrawBeamLinks, moby);
        break;
    }
}


/* Starts a record slot: the first pass returns 1 when the id is already live
   in either half of a slot, the second takes the first free slot, fills its
   parallel tables and returns 1; 0 when every slot is taken. */
int ReserveDobboPairSlot(unsigned char *object, unsigned char *partner, int third, int fourth)
{
    int i;
    int j;

    for (i = 0; i < 16; i++) {
        if (g_sound_slot_ptrs[i][0] == object)
            return 1;
        if (g_sound_slot_ptrs[i][1] == object)
            return 1;
    }
    for (j = 0; j < 16; j++) {
        if (g_sound_slot_ptrs[j][0] == 0) {
            g_sound_slot_ptrs[j][0] = object;
            g_sound_slot_ptrs[j][1] = partner;
            g_beam_slot_angle_x[j] = 0;
            g_beam_slot_angle_y[j] = 0;
            g_beam_slot_angle_z[j] = 0;
            g_beam_slot_light_handle[j] = -1;
            g_beam_slot_light_handle_alt[j] = -1;
            g_beam_slot_third_value[j] = third;
            g_beam_slot_flag[j] = fourth;
            g_beam_slot_uv_scroll[j] = 0;
            g_beam_slot_state_2[j] = 1;
            return 1;
        }
    }
    return 0;
}



/* Releases the first slot holding the id in either half: both halves and the
   slot's live word are cleared, and the two handles at 0x1B36E0 and 0x1B3720
   are given back to the shared release body. 1 when a slot was found. */



/* Same release at its own place in the level, on the id byte of a slot rather
   than a live id: both halves and the slot's live word are cleared and the two
   handles are given back. */


extern Quad g_sound_slot_matrices[][4];
extern Quad g_sound_slot_positions[];
extern void FastMemCopy(void *, void *, int);

/* Stores a new record for the link that holds object, copies both end positions and moves its
   state on (1 to 2, 4 to 3). Returns 1, or 0 when no link holds object. */
int UpdateBeamLinkRecord(unsigned char *object, void *src)
{
    Quad (*blocks)[4] = g_sound_slot_matrices;
    int i;

    for (i = 0; i < 16; i++) {
        if (g_sound_slot_ptrs[i][0] == object || g_sound_slot_ptrs[i][1] == object) {
            unsigned char **row;
            Quad *position;
            if (g_beam_slot_state_2[i] == 1)
                g_beam_slot_state_2[i] = 2;
            else if (g_beam_slot_state_2[i] == 4)
                g_beam_slot_state_2[i] = 3;
            FastMemCopy(blocks[i], src, 0x40);
            position = &blocks[i][3];
            row = g_sound_slot_ptrs[i];
            qcopy(position, row[0] + 0x10);
            qcopy(&g_sound_slot_positions[i], row[1] + 0x10);
            return 1;
        }
    }
    return 0;
}


typedef struct {
    int x;
    int y;
} DobboLinkScreen;

/* Draws every active beam link whose bounding sphere is visible: a large and a small textured
   quad per link, with a per-link scroll offset that advances while func_L02_002F1658() is true. */
void DrawBeamLinks(Moby *moby)
{
    Vec sphere, midpoint;
    int i, fade, x, y, big, small;
    char *small_tex;
    DobboLinkScreen *screen = moby->pvars;

    VU1_addGSregister(0x47, 0x51001);
    for (i = 0; i < 16; i++) {
        if (!g_sound_slot_ptrs[i][0] || !g_sound_slot_ptrs[i][1] || g_beam_slot_state_2[i] < 2)
            continue;

        FastVecAdd((char *)&midpoint, g_sound_slot_ptrs[i][0] + 0x10, g_sound_slot_ptrs[i][1] + 0x10);
        sphere.q = midpoint.q;
        scale_vector_xyz_in_place(&midpoint, &sphere, 0.5f);
        sphere.f[3] = fast_vec_dist(g_sound_slot_ptrs[i][0] + 0x10, g_sound_slot_ptrs[i][1] + 0x10) * 0.5263158f;
        if (fast_bsphere_check(&sphere, 64.0f) == -1)
            continue;

        big = i * 2;
        small = big + 1;
        fade = g_sound_slot_ptrs[i][0][0x23];
        if (level_is_resident_flag_clear()) {
            g_beam_slot_uv_scroll[i] -= 0.2f;
            if (g_beam_slot_uv_scroll[i] <= -8.0f)
                g_beam_slot_uv_scroll[i] += 8.0f;
        }
        small_tex = g_beam_strip_buffers[small];
        DrawDobboPairedGlowQuads(g_sound_slot_ptrs[i][0], i, fade);
        y = screen->y + 63;
        x = screen->x + 63;
        DrawBeamLinkStrip(y, x, g_beam_strip_buffers[big], 128, 64, fade, i, -1);
        DrawBeamLinkStrip(y, x, small_tex, 48, 16, fade, i, math_random_int_range(1, 6));
    }
    gfx_append_vectors_to_packet(2, 0x47, 0x5340BUL, 0x42, 0x8000000044UL);
}

/* func_L09_003FC1E8 is defined in L09_003FC1E8-g64.c. */

/* func_L09_003FCA58 is defined in L09_003FCA58-g64.c. */

/* func_L09_003FCF68 is defined in L09_002F8BA0-beam-g64.c. */

/* func_L09_003FD128 is in L09_003FD128-g8.c. */

/* func_L09_003FD128 is defined in L09_003FD128-g8.c. */

/* func_L09_003FD460 is defined in L09_002F8BA0-beam-g64.c (a 64-byte table read through $gp). */

/* func_L09_003FD7D0 lives in L09_003FD7D0-overlay.c. */


/* Samples the sub-object through the shared record starter and ramps the
   three floats it wrote into the object's 0x390/0x394/0x398 channels at 0.02
   per frame. When the sub-object's halfword 0x32A is clear and the starter
   reported no live record, the saved 0x324 word and 0x3EC float are put back
   and the 0x388 angle is negated. */
void sub_object_ramp_channels(Moby *moby) {
    SubObjectVars *vars = moby->pvars;
    float buf[4];
    float step = 0.02f;
    float keep = vars->keep;
    int save = vars->save;
    int live = Spline_AdvanceByDistance(
        (char *)g_path_l09_table[vars->unk_318], (char *)buf,
        &vars->save, &vars->keep, vars->wrap,
        vars->unk_388);
    math_spring_float_to_goal((char *)((unsigned char *)vars + 0x390), (char *)((unsigned char *)vars + 0x3A0), buf[0], step, 0.2f,
                  0.0f);
    math_spring_float_to_goal((char *)((unsigned char *)vars + 0x394), (char *)((unsigned char *)vars + 0x3A4), buf[1], step, 0.2f,
                  0.0f);
    math_spring_float_to_goal((char *)((unsigned char *)vars + 0x398), (char *)((unsigned char *)vars + 0x3A8), buf[2], step, 0.2f,
                  0.0f);
    if (vars->wrap == 0 && live != 0) {
        vars->keep = keep;
        vars->save = save;
        vars->unk_388 = -vars->unk_388;
    }
}

/* Sums the floats of a sixteen-byte-strided sample block, scales the total by
   the object's 0x38C and 0x3B0, and hands it to the shared record starter
   together with a zero pair it fills in; the three floats it wrote then ramp
   the object's 0x10/0x14/0x18 channels at 0.02 per frame. */


/* Feeds the sub-object two measured channel ramps, then, only in state 1 and
   only while the sub-object's halfword 0x3D4 is live, stamps it 0x104 and
   folds a 2.0943954 radian turn into its 0xF8 angle -- sign drawn from the
   resident two-way draw -- before the shared four-float ramp body runs on the
   block at 0x3D8. */
void sub_object_update_turn_ramps(unsigned char *moby) {
    Moby *self = moby;
    unsigned char *vars = self->pvars;
    math_update_wrapped_angle_offset(moby, vars + 0x3C0, vars + 0x3C4, 0.25f, 0.06f, -1.0f);
    moby_scale_owner_words_by_angles(self, vars + 0x3C8, vars + 0x3CC, 0.15f, 0.05f, 0.025f);
    if (self->state != 1)
        return;
    if (FastDecTimer((unsigned short *)(vars + 0x3D4)) != 0) {
        float t = 2.0943954f;
        *(short *)(vars + 0x3D4) = 0x104;
        if (math_random_int_below(2) != 0)
            t = -t;
        *(float *)(vars + 0x3D0) = FastAddRotations(self->rot[2], t);
    }
    math_spring_float_to_goal(&self->rot[2], vars + 0x3D8, *(float *)(vars + 0x3D0), 0.003f, 0.2f,
                  0.02f);
}

/* func_L09_003FDFF0 is defined in L09_003FDFF0-helpers.c. */

/* func_L09_003FE0C0 is defined in L09_003FE0C0.c. */


/* func_L09_003FE3B0 is defined in L09_002F8BA0-scan.c. */

/* func_L09_003FE4D0 is defined in L09_003FE4D0.c. */

/* Number of leading non-negative halfwords of the track the record's byte 0x21
   selects, counting the first negative one. The pointer has to walk itself
   (`v = *q; q++;`) inside a do/while: the indexed spelling rotates the two
   body instructions the other way and grows an induction-variable copy. */
int track_count_entries(Moby *moby) {
    short *q = g_track_entry_table[moby->group];
    int i = 0;
    int v;
    if (q == 0)
        return 0;
    do {
        v = *q;
        q++;
        i++;
    } while (v >= 0);
    return i;
}

/* func_L09_003FE670 is defined in L09_003FE670-g8.c. */

/* Same counter step as func_L09_003F0330, followed by the sub-object's own
   two-track restart: track 0x412 only when its live word at 0x154 is clear,
   then tracks 0x428 and 0x426 unconditionally. */
void counter_tick_restart_tracks(Moby *moby) {
    CounterVars *vars = moby->pvars;
    if (moby->state_time < 0xFFFFu) {
        moby->state_time = moby->state_time + 1;
    }
    if (vars->unk_154 == 0) {
        FastDecTimer((unsigned short *)((unsigned char *)vars + 0x412));
    }
    fast_dec_byte_timer((unsigned short *)((unsigned char *)vars + 0x428));
    FastDecTimer((unsigned short *)((unsigned char *)vars + 0x426));
}

/* func_L09_003FE978 is defined in L09_002F8BA0-g8.c (it reads the group count through $gp). */
