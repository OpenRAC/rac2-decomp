#include "include_asm.h"



#include "common.h"
#include "structs/moby.h"
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern s32 snd_is_voice_playing_for_owner(void *, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void *moby_get_hit(void *, s32, s32);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void moby_set_state(void *, int, int);
extern int FloatToInt(float);
extern int flag_set_first_pending(void *);
extern void snd_stop_voice(int);
extern void DeleteMoby(void *);
extern void cam_mode_noop(void *);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, int);
extern void SetDeathBits_pal(void *, int, int);
extern char g_sound_state[], g_hero_position[];
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern char g_sound_state[];
extern int snd_is_voice_playing_for_owner(void *,int),PlayMobySound(int,int,void *);
extern void snd_stop_voice(int);
extern s32 snd_is_voice_playing_for_owner(void *, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void *moby_get_hit(void *, s32, s32);
extern float moby_update_aim_target_strength_pal(void *, void *);
typedef struct { char pad[0x74]; unsigned char active; char gap[0x13]; void *owner; } DamoselSoundAnchor;
extern char g_sound_state[];
extern char g_hero_position[];
extern int flag_set_first_pending(void *);
extern void snd_stop_voice(int);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void vec_transform_and_set_height(void *, void *, void *, void *, float);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, int);
extern void SetDeathBits_pal(void *, int, int), DeleteMoby(void *);
extern void cam_mode_noop(void *);

/* Destructible object: takes damage from hits and explodes when its health runs out (PAL: 50 Hz speeds). */
void destructible_object_update_pal(Moby *object)
{
    char *state = object->pvars;
    char *hit;
    Moby *owner;
    int excluded;
    float zero, damage;
    float direction[4];
    switch (object->state) {
    case 0:
        *(int *)(state + 0x100) = -1;
        object->flags |= 0x1000;
        state[0x48] = FloatToInt(15.0f);
        state[0x4a] = FloatToInt(6.0f);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(object)) {
            if (*(int *)(state + 0x100) != -1 && ((DamoselSoundAnchor *)(g_sound_state + *(int *)(state + 0x100) * 112))->owner == object && ((DamoselSoundAnchor *)(g_sound_state + *(int *)(state + 0x100) * 112))->active)
                snd_stop_voice(*(int *)(state + 0x100));
            *(int *)(state + 0x100) = -1;
        }
        hit = moby_get_hit(object, 0x10000, 0);
        if (!hit) goto intact;
        owner = *(char **)(hit + 0x20);
        excluded = 0;
        if (owner && (owner->oclass == MOBY_CLASS_PROTOPET || owner->oclass == 0xf9e)) excluded = 1;
        if (excluded) break;
        zero = 0.0f;
        damage = moby_update_aim_target_strength_pal(object, hit);
        object->hit_slot = 255;
        *(float *)(state + 0x20) -= damage;
        if (*(float *)(state + 0x20) <= zero) {
            SpawnExplosionEffects_pal(object, object->position, 0, zero, zero, 10, 3, 9,
                         4.0f, 2.0f, 9.0f, zero, -1, 15.0f, 1, 1, -1, 0, 0x810001);
            PlayMobySound(0, 0, object);
            FastVecSub(direction, object->position, (float *)g_hero_position);
            vec_transform_and_set_height(object, direction, direction, 0, zero);
            vec_scale_to_length((char *)direction, (char *)direction, 0.120000005f);
            part_spawn_masked_debris_pal(object, 0x1fff, direction, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            SetDeathBits_pal(object, 0, 3);
            DeleteMoby(object);
        }
        break;
intact:
        cam_mode_noop(object);
        break;
    }
}


