#include "common.h"
#include "pvars/charge_boots_pickup.h"
#include "pvars/trigger_linked_records.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "structs/particle.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/render.h"

extern struct Particle *part_spawn_cloud(struct Moby *position, void *velocity, int life, int alpha, int rgb,
    int spin_speed, float size, float size_step, float velocity_scale, float up_speed, float carry);
extern void DeleteMoby(void *object);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

/* The private data of the object, as far as this file uses it. */
typedef struct ThiefWeaponVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
} ThiefWeaponVars;


/* Measured partial layouts; original type and game roles are unknown. */
typedef struct AnalysisOwner {
    unsigned char prefix_00[0x68];
    void *context_68;
} AnalysisOwner;

typedef struct AnalysisConditionalContext {
    unsigned char prefix_00[0x10];
    float vector_10[4];
    unsigned int field_20;
    unsigned int active_24;
} AnalysisConditionalContext;

extern void part_draw_spinning_billboard_pair(float scale, AnalysisConditionalContext *context,
                                    float *vector, int mode);


extern void part_emit_colored_burst(void);

/* Update step for an effect object: it keeps ticking a timer, registers its draw routine, and finishes the object when the timer runs out. */
void thief_weapon_update(Moby *self)
{
    ThiefWeaponVars *vars = self->pvars;

    if (self->state == 1) {
        ApproachValue(vars, 1.0f, vars->unk_04);
        gfx_add_draw_callback_first((void *)part_emit_colored_burst, self);
        if (fast_dec_word_timer((char *)vars + 8) != 0) {
            moby_set_state(self, 0, -1);
        }
    }
}


/* Does nothing (an empty handler). */
void moby_l00_update_empty_4(void)
{
}


extern char g_camera_l00_position[];


/* Fifteen times over: take the angle of the constant vector at g_camera_l00_position and the point,
   build a direction from a random step and a random magnitude, jitter the point by a random
   small amount on each axis and hand the result to the spawn helper with 210000.0f, 500.0f,
   1.0f, 0.0f and 0.0f; the original game role is unknown. */
/* Sprays fifteen small sparks outward from a point. */
void part_l00_spawn_spark_spray_2(float *pos)
{
    float v[4];
    float dir[4];
    float out[4];
    float ang;
    float angle;
    float scale;
    float mag;
    float speed;
    int id;
    int i;

    FastVecSub((char *)v, g_camera_l00_position, (char *)pos);
    ang = fast_arc_tan(v[0], v[1]);

    for (i = 14; i >= 0; i--) {
        scale = math_random_float_range(0.5f, 1.0f);
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        math_random_float_range(0.05f, 0.2f);
        speed = 210000.0f;
        mag = math_random_float_range(0.0f, 1.396263599395752f);
        angle = FastAddRotations(ang, math_random_signed_float_range(0.0f, 1.396263599395752f));
        vec_build_spherical_offset(dir, scale * 0.01666666753590107f, angle, mag);
        out[0] = pos[0] + math_random_signed_float_range(0.0f, 0.1f);
        out[1] = pos[1] + math_random_signed_float_range(0.0f, 0.1f);
        out[2] = pos[2] + math_random_signed_float_range(0.0f, 0.1f);
        part_spawn_cloud(out, dir, 30, 127, 0x007F7F7F, id,
                      math_random_float_range(0.05f, 0.2f) * speed, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}


extern void func_2E6EF8(void *, void *);
extern void spark_trail_draw_ribbon_wide(void);

/* Update step: when the timer runs out the object finishes, otherwise it registers its draw routine. */
void timed_draw_object_update(Moby *self)
{
    if (fast_dec_word_timer(self->pvars) != 0) {
        DeleteMoby(self);
    } else {
        func_2E6EF8((void *)spark_trail_draw_ribbon_wide, self);
    }
}


/* The table of id lists (halfwords whose low 15 bits index the 32-byte records at the second
   pointer, the last one with its sign bit set) and the base of those records; both are read
   bare (`lui`/`lw`), the table's first read of each list in a branch delay slot, where the
   assembler gives it the $gp form. */
extern unsigned short **g_level_reloc_record __attribute__((sda));
extern unsigned char *g_tie_table __attribute__((sda));

/* Applies OP to the flag byte at +0x1E of every record of the 14 id lists named by the first 14
   words of the object's state (-1: no list). */
#define MARK_LISTS(op)                                                                  \
    for (i = 0; i < 14; i++) {                                                          \
        id = *(int *)(priv + (i << 2));                                                 \
        if (id != -1) {                                                                 \
            for (p = g_level_reloc_record[id];                                                \
                 p != 0 && ((short)p[-1] >= 0 || p == g_level_reloc_record[id]); p++) {       \
                e = g_tie_table + ((*p & 0x7FFF) << 5);                              \
                if (e == 0)                                                             \
                    break;                                                              \
                e[0x1E] op;                                                             \
            }                                                                           \
        }                                                                               \
    }

/* A three-state switch on the object's state byte (+0x20) over its private state (+0x68), whose
   words at +0x38 and +0x3C are two optional trigger ids (-1: none) tested against the resident
   g_camera_l00_position by IsPointInCuboid and coll_point_inside_region. State 0: with no trigger at all it
   hands the object to DeleteMoby and returns; otherwise it stamps +0x30 with 0xFF and moves to
   state 1. State 1: once a trigger holds it sets bit 2 of the flag byte of every listed record
   (MARK_LISTS) and moves to state 2. State 2: while a trigger holds the bit is set again; when
   none does it is cleared and the object goes back to state 1. Then the halfword counter at
   +0x96 counts up. The state-2 test is written as "no trigger holds": that is retail's block
   order (clearing loop first, setting loop last), which also keeps the two `sb` of the state from
   being cross-jumped into one. */
/* Turns a group of linked records on and off depending on whether one of two triggers is active. */
void trigger_linked_records_update(Moby *self)
{
    unsigned char *priv = self->pvars;
    unsigned short *p;
    unsigned char *e;
    int id;
    int i;

    switch (self->state) {
    case 0:
        if (((TriggerLinkedRecordsVars *)priv)->cuboid_index == -1 && ((TriggerLinkedRecordsVars *)priv)->cuboid == -1) {
            DeleteMoby(self);
            return;
        }
        self->update_dist = 0xFF;
        self->state = 1;
        break;
    case 1:
        if ((((TriggerLinkedRecordsVars *)priv)->cuboid_index != -1 && IsPointInCuboid(g_camera_l00_position, ((TriggerLinkedRecordsVars *)priv)->cuboid_index)) ||
            (((TriggerLinkedRecordsVars *)priv)->cuboid != -1 && coll_point_inside_region(g_camera_l00_position, ((TriggerLinkedRecordsVars *)priv)->cuboid))) {
            MARK_LISTS(|= 4)
            self->state = 2;
        }
        break;
    case 2:
        if ((((TriggerLinkedRecordsVars *)priv)->cuboid_index == -1 || IsPointInCuboid(g_camera_l00_position, ((TriggerLinkedRecordsVars *)priv)->cuboid_index) == 0) &&
            (((TriggerLinkedRecordsVars *)priv)->cuboid == -1 || coll_point_inside_region(g_camera_l00_position, ((TriggerLinkedRecordsVars *)priv)->cuboid) == 0)) {
            MARK_LISTS(&= 0xFB)
            self->state = 1;
        } else {
            MARK_LISTS(|= 4)
        }
        break;
    }
    self->state_time += 1;
}


extern void *bouncer_spawn_debris_object(int, int, int);

/* Spawns a piece of debris and remembers which object launched it. */
int bouncer_spawn_debris(Moby *owner, int position, int velocity)
{
    int debris = bouncer_spawn_debris_object(position, velocity, owner->oclass == MOBY_CLASS_HEAVY_BOUNCER);

    if (debris != 0) {
        *(int *)(debris + 0xB8) = owner;
    }
    return debris;
}

extern char *SpawnSpinningSparkParticle(char *, float, float, float, int, char *, float, unsigned int, int);
extern char *moby_spawn_template_effect(void *, void *, void *, void *);
extern char g_muzzle_spark_burst_template[];

/* Twenty rounds that spawn a particle at the second argument: each round draws a radius
   (70000..150000) and a byte (10..127), builds a three-float direction on the stack and
   fills the new record's short and byte fields; the level's own data address is then
   handed to the vector routine with the third argument and a scale of 1.5, and to the
   level-object starter with the second argument. */
/* Throws out twenty glowing sparks from a point as a muzzle burst. */
void part_spawn_muzzle_spark_burst(void *shooter, void *position, void *direction)
{
    char local[16];
    float radius;
    int i;
    unsigned int shade;
    unsigned int shadeMid;
    unsigned int shadeHigh;
    Particle *particle;

    for (i = 19; i >= 0; i--) {
        math_random_int_below(2);
        math_random_int_below(2);
        radius = math_random_float_range(70000.0f, 150000.0f);
        shade = math_random_int_range(10, 127);
        shadeMid = (shade << 8) | 0x7f000000U;
        shadeHigh = (shade << 16) | shadeMid;
        shade = shadeHigh | shade;
        vec_random_direction(local, 1.6666668670950457453728e-05f,
                6.6666672937572002410889e-03f);
        particle = SpawnSpinningSparkParticle(position, 0.3f, 1.0f, 1.01f, 0, local, radius, shade, 1);
        if (particle != 0) {
            char *extra = particle->data;

            particle->timer = 120;
            *(int *)(extra + 4) = 2;
            *(char *)(extra + 0xA) = 127;
            *(char *)(extra + 0xB) = *(unsigned char *)(&particle->timer);
        }
    }
    vec_scale_to_length(g_muzzle_spark_burst_template, direction, 1.5f);
    moby_spawn_template_effect(g_muzzle_spark_burst_template, position, 0, 0);
}

/* When the context flag at offset 0x24 is nonzero, pass scale 1.0, the context, its vector at offset 0x10 and mode zero to the bound helper; original game role is unknown. */
/* Draws the object's attached effect when its flag is set. */
void moby_draw_attached_effect(AnalysisOwner *owner)
{
    AnalysisConditionalContext *context = owner->context_68;
    if (context->active_24 != 0) {
        part_draw_spinning_billboard_pair(1.0f, context, context->vector_10, 0);
    }
}


/* takes the float array at +104 and writes four values returned by a call with argument 255, then four float constants (-1.0, -2.25, 1.25, 2.5) at +16..+28, a descending count 255/191/127/63 into the ints at +44..+32 and 2.5/3.0 pairs at +48..+60 */
/* Sets the starting values of a glowing effect: four random phases, fixed sizes and fading brightness steps. */
void glow_effect_init_vars(Moby *self)
{
    ChargeBootsPickupVars *vars = self->pvars;
    float *writePtr = vars;
    int *intPtr;
    int value;
    int i;
    int j;

    for (i = 3; i >= 0; i--)
    {
        *writePtr = (float)math_random_int_below(255);
        writePtr++;
    }

    vars->rate[0] = -1.0000000000000000000000e+00f;
    vars->rate[1] = -2.2500000000000000000000e+00f;
    vars->rate[2] = 1.2500000000000000000000e+00f;
    vars->rate[3] = 2.5000000000000000000000e+00f;

    j = 3;
    intPtr = (int *)(&vars->fade_timer);
    value = 255;
    for (; j >= 0; j--)
    {
        *intPtr = value;
        intPtr--;
        value -= 64;
    }

    vars->size[0] = 2.5000000000000000000000e+00f;
    vars->size[1] = 3.0000000000000000000000e+00f;
    vars->size[3] = 2.5000000000000000000000e+00f;
    vars->size[2] = 3.0000000000000000000000e+00f;
}
