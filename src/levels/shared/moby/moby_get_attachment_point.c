#include "common.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "structs/world_quad.h"
#include "enums/game_mode.h"
#include "structs/particle.h"
#include "pvars/collectible_pickup.h"
#include "pvars/object_group.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/camera.h"
#include "structs/throw_target.h"
#include "game/particles.h"
#include "game/moby.h"

extern int g_current_game_mode_l00 __attribute__((sda));
extern char g_moby_classes_l00[];
extern char g_moby_class_slots_l00[];
char *kilonoid_spawn(char *a, char *b);
char *SpawnCB2Moby(char *a, char *b);
int AllocateSoundVoice(char *a, int b, int c, char *d, int e);

extern int g_synthenoid_slots[] __attribute__((sda));

extern void STUB_printf(void *, ...);

extern unsigned char g_saved_mission_flags[];

extern int g_current_map_index __attribute__((sda));

extern int g_missed_experience __attribute__((sda));

extern int g_missed_bolts __attribute__((sda));

extern int g_collectible_value_table[][3];

extern int g_collectible_bonus_table[][3];

extern char g_str_collectible_debug[];

/* scales a float field by 1/1024, passes a caller word and two 16/48-byte scratch buffers to a four-argument helper, then forwards the second buffer with the scaled float to one helper and two sub-objects of the same parameter to three more helpers */
/* Finds where a point on a moving part of an object is in the world. */
void moby_get_attachment_point(Moby *moby, int jointIndex, char *outPoint, char *localPoint)
{
    char jointMatrices[48];
    char tempBuffer[16];
    int lookup;
    float scale;

    scale = moby->scale * 0.0009765625f;
    lookup = jointIndex;
    get_moby_joint_matrices(moby, 1, &lookup, jointMatrices);
    FastVecScale(outPoint, tempBuffer, scale);
    FastVecAdd(outPoint, outPoint, localPoint);
    matrix_mul_vec3(outPoint, outPoint, moby->rot_rows);
    FastVecAdd(outPoint, outPoint, moby->position);
}

/* Slides an object back and forth along one axis and shrinks it near both ends. */
void sweeping_scale_update(Moby *moby)
{
    float posY;
    float absPosY;
    float distFromEnd;
    float nearEnd;
    float sizeFactor;
    MobyClass *modelInfo;

    if (moby->state == 0) {
        moby->draw_dist = 0xAF0;
        moby->update_dist = 0xFF;
        moby->state = 1;
        gfx_set_clamped_view_distance(3000.0f);
    }
    if (moby->state != 1)
        return;
    if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE)
        return;

    posY = moby->position[1];
    posY = posY - PER_SEC(100);
    moby->position[1] = posY;
    absPosY = math_fabs(posY);

    distFromEnd = 3000.0f - absPosY;
    nearEnd = 750.0f - distFromEnd;
    sizeFactor = 1.0f - nearEnd * (1.0f / 750.0f);
    if (sizeFactor > 3.0f)
        sizeFactor = 3.0f;
    if (sizeFactor < 0.0f)
        sizeFactor = 0.0f;

    modelInfo = moby->pclass;
    moby->scale = modelInfo->scale * sizeFactor;
    if (moby->position[1] <= -3000.0f)
        moby->position[1] = 3000.0f;
}

/* shared native body of family 5a97ab89858c */
/* Sets a flat picture packet to its starting values. */
void gfx_init_quad_packet(WorldQuad *quadPacket)
{
    quadPacket->clamp = 0;
    quadPacket->corners[0][2] = -1.0f;
    quadPacket->corners[1][2] = 1.0f;
    quadPacket->corners[2][2] = -1.0f;
    quadPacket->corners[3][2] = 1.0f;
    quadPacket->corners[0][1] = -1.0f;
    quadPacket->corners[2][1] = 1.0f;
    quadPacket->corners[3][1] = 1.0f;
    quadPacket->corners[0][0] = 0.0f;
    quadPacket->corners[1][0] = 0.0f;
    quadPacket->corners[2][0] = 0.0f;
    quadPacket->corners[3][0] = 0.0f;
    quadPacket->corners[0][3] = 1.0f;
    quadPacket->corners[1][3] = 1.0f;
    quadPacket->corners[2][3] = 1.0f;
    quadPacket->tex1 = GS_TEX1_SMOOTH;
    quadPacket->corners[1][1] = -1.0f;
    quadPacket->corners[3][3] = 1.0f;
}

extern CameraSystem g_camera_l00;
extern void func_3EA860(char *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad_5C[0x8];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0x58];
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ f32 unk_C4;
    /* 0xC8 */ f32 unk_C8;
    /* 0xCC */ f32 unk_CC;
    /* 0xD0 */ f32 unk_D0;
    /* 0xD4 */ f32 unk_D4;
    /* 0xD8 */ f32 unk_D8;
    /* 0xDC */ s32 unk_DC;
} GfxDrawAimedGlowSpriteWork;

/* Builds one aim/render packet: resets the work record, fills the colour and the blend words,
   takes the two aim angles from the level's aim vector, turns them into the packet's orientation
   and scales the packet's four basis vectors by the caller's alpha. */
void gfx_draw_aimed_glow_sprite(char *unused, float *position, int color, float alpha)
{
    unsigned char work[0xE0];
    float yaw;
    float pitch;

    func_3EA860(work);
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_50 = 0;
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_54 = 0;
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_58 = 0;
    ((WorldQuad *)work)->uv[1][1] = 1.0f;
    ((WorldQuad *)work)->uv[2][0] = 1.0f;
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_64 = 0;
    ((WorldQuad *)work)->uv[3][0] = 1.0f;
    ((WorldQuad *)work)->uv[3][1] = 1.0f;
    ((WorldQuad *)work)->tex0 = GetEffectTextureDescriptor(0x2C);
    ((WorldQuad *)work)->tex1 = GS_TEX1_SMOOTH;
    ((WorldQuad *)work)->alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    ((WorldQuad *)work)->colors[3] = color;
    ((WorldQuad *)work)->colors[2] = color;
    ((WorldQuad *)work)->colors[1] = color;
    ((WorldQuad *)work)->colors[0] = color;
    ((WorldQuad *)work)->clamp = 0;
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_DC = 0;

    yaw = fast_arc_tan(g_camera_l00.pos[0] - position[0],
                        g_camera_l00.pos[1] - position[1]);
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_D8 = yaw;

    pitch = fast_arc_tan(vec_distance_xy(position, g_camera_l00.pos),
                         g_camera_l00.pos[2] - position[2]);
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_D4 = -pitch;
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_D0 = math_random_angle();
    euler_to_matrix((char *)work + 0x90, (char *)work + 0xD0);

    ((GfxDrawAimedGlowSpriteWork *)work)->unk_C0 = position[0];
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_C4 = position[1];
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_C8 = position[2];
    ((GfxDrawAimedGlowSpriteWork *)work)->unk_CC = 1.0f;
    FastVecScale(work, work, alpha);
    FastVecScale((char *)work + 0x10, (char *)work + 0x10, alpha);
    FastVecScale((char *)work + 0x20, (char *)work + 0x20, alpha);
    FastVecScale((char *)work + 0x30, (char *)work + 0x30, alpha);
    draw_world_quad(work, (char *)work + 0x90, 0);
}

/* Draws the effect for the Miniturret Glove when its flag is on. */
void miniturret_glove_draw(Moby *owner)
{
    ThrowTarget *target = owner->pvars;
    if (target->will_hit) {
        part_draw_spinning_billboard_pair(1.0f, target, target->normal, 0);
    }
}

/* Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. */
void collectible_pickup_update(Moby *object) {
    CollectiblePickupVars *state = object->pvars;
    int result, index, shift;
    unsigned char *entry;

    if (!IsPointInCuboid(g_hero.motion.pos, state->cuboid_index))
        return;
    g_hero.last_area_mission = object->mission;
    if (state->is_taken)
        return;
    if ((g_saved_mission_flags[object->mission + g_current_map_index * 16] >>
         (object->bolt_source * 2)) & 3)
        return;
    state->is_taken = 1;
    result = level_get_difficulty_scaled(object->mission);
    index = (object->mission & 15) + g_current_map_index * 16;
    shift = (object->bolt_source & 3) * 2;
    entry = g_saved_mission_flags + index;
    if (!((*entry >> shift) & 3)) {
        *entry = (*entry & ~(3 << shift)) | (result << shift);
        g_missed_experience += g_collectible_value_table[object->mission & 15]
                                   [object->bolt_source & 3];
        g_missed_bolts += g_collectible_bonus_table[object->mission & 15]
                                   [object->bolt_source & 3];
    }
    STUB_printf(g_str_collectible_debug,
        g_collectible_value_table[object->mission][object->bolt_source],
        g_collectible_bonus_table[object->mission][object->bolt_source]);
}

extern LevelChunks g_level_chunks_l00;

typedef struct {
    long long id;
    int flags;
    int level;
    float angles[3];
    int mode;
    float firstAngle;
    float firstVelocity;
    float secondAngle;
    float secondVelocity;
    float firstSpeed;
    float firstStep;
    float secondSpeed;
    float secondStep;
    char entries[0x4A];
    unsigned char present;
    char pad_8B[2];
    unsigned char update;
} RotatingPartsState;

/* Updates an object made of several parts that spin, and keeps its parts turning. */
void rotating_parts_update(Moby *self)
{
    float angles[4];
    char rotation[48];
    RotatingPartsState *st = self->pvars;
    int i;
    int isLast;

    switch (self->state) {
    case 0:
        if (st->id == -1)
            break;
        {
            /* An int, not a byte constant: reload would otherwise reuse the -1 still in $v0. */
            int alpha = 255;
            self->update_dist = alpha;
        }
        BuildObjectAttachmentTransforms(self, st->entries, 0x50, *((int *)&st->id + 1), st->id, st->flags, 7, 0);
        if (!st->present) {
            DeleteMoby(self);
            break;
        }
        if (!st->mode) {
            st->update = 1;
            self->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
            euler_rotation_basis(self->rot_rows, self->rot);
        }
        if (st->firstAngle != 0.0f)
            st->firstAngle *= DEG(1);
        st->firstVelocity = FastSin(st->firstAngle) * st->firstSpeed;
        self->state = 1;
        break;
    case 1:
        if (g_level_chunks_l00.current != st->level)
            break;
        if (st->firstStep > 0.0f)
            moby_bob(self, &st->firstAngle, &st->firstVelocity, st->firstSpeed,
                          st->firstStep * DEG_PER_SEC(1), -1.0f);
        if (st->secondStep > 0.0f) {
            moby_wobble(self, &st->secondAngle, &st->secondVelocity, st->secondSpeed * DEG(1), st->secondStep * DEG_PER_SEC(1), PER_SEC(DEG(20)));
            if (st->update)
                euler_rotation_basis(self->rot_rows, self->rot);
        }
        if (!st->mode) {
            angles[0] = st->angles[0] * DEG_PER_SEC(1);
            angles[1] = st->angles[1] * DEG_PER_SEC(1);
            angles[2] = st->angles[2] * DEG_PER_SEC(1);
            euler_rotation_basis(rotation, angles);
            multiply_matrix3x3(self->rot_rows, self->rot_rows, rotation);
            if (st->secondStep > 0.0f)
                mat_get_euler_angles(self->rot_rows, self->rot);
        } else {
            i = 0;
            do {
                angles[0] = st->angles[0] * DEG_PER_SEC(1);
                angles[1] = st->angles[1] * DEG_PER_SEC(1);
                angles[2] = st->angles[2] * DEG_PER_SEC(1);
                euler_rotation_basis(rotation, angles);
                multiply_matrix3x3(st->entries + i * 0x50, st->entries + i * 0x50, rotation);
                isLast = *(unsigned char *)(st->entries + i * 0x50 + 0x4A);
                i++;
            } while (isLast != 1);
        }
        moby_update_attached_transforms(self, st->entries);
        break;
    }
}

extern Moby *g_moby_pool_start_l00 __attribute__((sda));

extern int g_moby_group_lists_l00[];

extern int g_str_object_group_toggle_a[];

extern int g_str_object_group_toggle_b[];

/* Four-id switch: wait for the resident check, flip bit 0x43 of every record the first
   list of each of the four ids names and arm g_str_object_group_toggle_a; wait again, clear those bits
   and arm g_str_object_group_toggle_b. */
/* Switches a group of objects on and off in two steps, waiting for the level data each time. */
void object_group_toggle_update(Moby *self)
{
    int i;
    ObjectGroupVars *state = self->pvars;

    if (self->state == 0) {
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index))
            self->state = 1;
    }
    if (self->state == 1) {
        int i;
        for (i = 0; i < 4; i++) {
            int groupId;
            unsigned short *idList;
            char *entry;
            Moby *records;
            char *row;

            row = (char *)state + i * 4;
            groupId = *(int *)row;
            if (g_moby_group_lists_l00[groupId] == 0)
                continue;
            if (moby_count_group_not_in_state(groupId, -1) < 2)
                continue;
            records = g_moby_pool_start_l00;
            idList = (unsigned short *)g_moby_group_lists_l00[*(int *)((char *)state + i * 4)];
            do {
                entry = (char *)&records->bsphere[((*idList & 0x7FFF)) * 64];
                *(unsigned short *)(entry + 0x34) |= 0x43;
            } while ((short)*idList++ >= 0);
        }
        STUB_printf(g_str_object_group_toggle_a);
        self->state = 2;
    }
    if (self->state == 2) {
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) == 0)
            self->state = 3;
    }
    if (self->state == 3) {
        int i;
        for (i = 0; i < 4; i++) {
            int groupId;
            unsigned short *idList;
            char *entry;
            Moby *records;
            char *row;

            row = (char *)state + i * 4;
            groupId = *(int *)row;
            if (g_moby_group_lists_l00[groupId] == 0)
                continue;
            if (moby_count_group_not_in_state(groupId, -1) < 2)
                continue;
            records = g_moby_pool_start_l00;
            idList = (unsigned short *)g_moby_group_lists_l00[*(int *)((char *)state + i * 4)];
            do {
                entry = (char *)&records->bsphere[((*idList & 0x7FFF)) * 64];
                *(unsigned short *)(entry + 0x34) &= 0xFFBC;
            } while ((short)*idList++ >= 0);
        }
        STUB_printf(g_str_object_group_toggle_b);
        self->state = 0;
    }
}

/* Clears the four Synthenoid slots. */
void synthenoid_clear_slots(void)
{
    int i;

    for (i = 3; i >= 0; i--)
        g_synthenoid_slots[i] = 0;
}

/* Calls the four table-driven float helpers over a 16-byte scratch record and a
   second record at +0x10, then when the probe result is not zero computes
   pi/2 - fn(angle / probe) and hands obj+0xF8, the third parameter and the
   three incoming floats to the renderer helper; original game role is unknown. */
/* Works out the angle toward a target and turns a part of the object to it. */
void moby_aim_part_at_target(char *obj, void *rec, char *mob, float fa, float fb, float fc)
{

    char delta[0x10];
    char upPart[0x10];
    float angle;
    float length;
    float upDot;

    FastVecSub(delta, rec, obj + 0x10);

    upDot = FastVecDot(delta, g_hero.moby->rot_rows[2]);
    FastVecScale(upPart, g_hero.moby->rot_rows[2], upDot);
    FastVecSub(delta, delta, upPart);

    angle = FastVecDot(delta, g_hero.moby->rot_rows);
    length = FastVecLength(delta);
    if (length == 0.0f)
        return;
    angle = (PI / 2) - FastArcSin(angle / length);
    if (FastVecDot(delta, g_hero.moby->rot_rows[1]) < 0.0f)
        angle = -angle;

    math_approach_with_velocity(obj + 0xF8, angle, mob, fa, fb, fc, 0);
}

/* Tries to create a Kilonoid or Synthenoid at a place, and starts a fallback effect if it cannot. */
void synthenoid_spawn_or_kilonoid(char *spawnPos, int classId)
{
    int spawned = 0;
    int i;
    char *pos;
    int cls;

    i = 0;
    pos = spawnPos;
    cls = classId;
    do {
        if (cls == MOBY_CLASS_KILONOID) {
            if (kilonoid_spawn(g_hero.moby, pos) != 0)
                spawned = 1;
        } else {
            if (SpawnCB2Moby(g_hero.moby, pos) != 0)
                spawned = 1;
        }
    } while (++i < 4);
    if (spawned != 0)
        return;
    AllocateSoundVoice((char *)(*(int *)(*(int *)(g_moby_classes_l00 + *(unsigned char *)(g_moby_class_slots_l00 + cls) * 4) + 0x28) + 0xC0),
                      0, 0, g_hero.motion.pos, 0x400);
}

extern Particle *SpawnSpinningSparkParticle(char *p, float fa, float fb, float fc, int v, char *local, float fd, unsigned int color, int flag);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ f32 unk_1C;
} PartSpawnImpactSparkBurstExtra;

/* Twenty times over: take the angle of the constant vector at g_camera_eye_l00 and the point,
   scale the hero facing direction by a random small amount, spawn a particle at the point
   jittered by a random amount on each axis and fill the new record's fields, then spawn a
   second particle along a random direction with a random magnitude; the original game role
   is unknown. */
/* Throws out a burst of sparks and puffs from a point. */
void part_spawn_impact_spark_burst_l00(float *origin)
{
    float toCamera[4];
    float direction[4];
    float spawnPos[4];
    float ang;
    float scale;
    float mag;
    float angle;
    float randomValue;
    int id;
    int i;
    Particle *particle;
    PartSpawnImpactSparkBurstExtra *extra;

    FastVecSub(toCamera, g_camera_l00.pos, origin);
    ang = fast_arc_tan(toCamera[0], toCamera[1]);

    for (i = 19; i >= 0; i--) {
        randomValue = math_random_float_range(0.2f, 3.0f);
        FastVecScale(direction, g_hero.gravity_dir, -(randomValue * PER_SEC(1)));
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        randomValue = math_random_float_range(0.3f, 0.75f) * 210000.0f;
        spawnPos[0] = origin[0] + math_random_signed_float_range(0.0f, 0.2f);
        spawnPos[1] = origin[1] + math_random_signed_float_range(0.0f, 0.2f);
        spawnPos[2] = origin[2] + math_random_signed_float_range(0.0f, 0.2f);
        particle = SpawnSpinningSparkParticle((char *)spawnPos, 0.0f, 1.0f, 1.01f, id, (char *)direction, randomValue, 0x7F202020, 1);
        if (particle != 0) {
            extra = particle->data;
            particle->blend = 0x44;
            particle->timer = 0x5A;
            particle->draw_range = FloatToInt(4.0f) + 0x40;
            extra->unk_1C = IntToFloat(5);
            extra->unk_04 = 3;
            extra->unk_0A = 0x30;
            extra->unk_0B = *(unsigned char *)(&particle->timer);
        }
        scale = math_random_float_range(1.0f, 2.0f);
        mag = math_random_float_range(0.0f, DEG(80));
        angle = FastAddRotations(ang, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(direction, scale * PER_SEC(1), angle, mag);
        spawnPos[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        spawnPos[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        spawnPos[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        part_spawn_cloud(spawnPos, direction, 30, 127, 0x007F7F7F, id,
                      math_random_float_range(0.1f, 0.5f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}

/* Twenty rounds: take the angle of the constant vector at g_camera_eye_l00 and the point,
   build a direction from a random step and a random magnitude, jitter the point by a
   random small amount on each axis and hand the result to the spawn helper with
   210000.0f, 500.0f, 1.0f, 0.0f and 1.0f; the original game role is unknown. */
/* Throws out a burst of small sparks from a point. */
void part_spawn_small_spark_burst(float *origin)
{
    float toCamera[4];
    float direction[4];
    float spawnPos[4];
    float ang;
    float angle;
    float scale;
    float mag;
    float speed;
    int id;
    int i;

    FastVecSub(toCamera, g_camera_l00.pos, origin);
    ang = fast_arc_tan(toCamera[0], toCamera[1]);

    for (i = 19; i >= 0; i--) {
        scale = math_random_float_range(0.5f, 1.0f);
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        math_random_float_range(0.05f, 0.2f);
        speed = 210000.0f;
        mag = math_random_float_range(0.0f, DEG(80));
        angle = FastAddRotations(ang, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(direction, scale * PER_SEC(1), angle, mag);
        spawnPos[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        spawnPos[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        spawnPos[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        part_spawn_cloud(spawnPos, direction, 30, 127, 0x007F7F7F, id,
                      math_random_float_range(0.05f, 0.2f) * speed, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
