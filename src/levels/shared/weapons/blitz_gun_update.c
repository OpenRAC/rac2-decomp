#include "common.h"
#include "pvars/blitz_gun.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "enums/item_id.h"
typedef struct RumbleWave { u8 b0,b1,b2,b3; u16 s4,s6,s8,s10,s12; u8 e,f; } RumbleWave;
extern RumbleWave g_blitz_gun_rumble_waves[];
extern u8 g_item_slot_to_record[];
extern float g_blitz_gun_euler_angles[4] __attribute__((sda));
extern unsigned int g_blitz_startup_ticks __attribute__((sda));
extern unsigned int g_blitz_delay_ticks_a __attribute__((sda));
extern unsigned int g_blitz_delay_ticks_b __attribute__((sda));
extern unsigned int g_blitz_cooldown_ticks_a __attribute__((sda));
extern unsigned int g_blitz_cooldown_ticks_b __attribute__((sda));
extern int g_blitz_ticks __attribute__((sda));
extern PadState g_pad_state NOT_SDA;
extern CameraSystem g_camera_l00_state NOT_SDA;
typedef struct { char p0[0x28]; unsigned int animation; char p1[0x28]; float rate; char p2[0x18]; float power; char tail[0x6C]; } WeaponEntry;
extern WeaponRow g_weapon_l00_table[];
extern char *g_area_hit_targets[];
extern int FastDecTimer(void *),fast_dec_word_timer(void *),fast_dec_float_timer(void *);
extern int PlayMobySound(int,int,char *);
extern void anim_start_blended_with_flags(void *,int,int,int,int),anim_start_blended(void *,int,int,int);
extern int hero_l00_set_move_state(int,int);
extern int get_ammo(int),weapon_spend_ammo(int,int);
extern void hud_add_moby_marker(void *,unsigned int,void *,int,int,int,float,float,float);
extern void start_equipped_item_animation(void);
extern void actuator_end_looping_waves(int);
extern int actuator_play_waves(RumbleWave *);
extern float math_random_angle(void),IntToFloat(int),math_random_float_range(float,float),FastAddRotations(float,float);
extern void beam_draw_ring_and_core(void *);
/* The binder: func_L00_002E6EF8 in 23 programs, its twin func_L08_002F2D10 in levels 08, 09,
   19 and 30, so the call carries a name without an address. */
extern void ref_L00_003A53E8_00(void (*)(void *),void *);
extern void vec_compute_object_to_target(char *,char *,void *,float);
extern void FastVecScale(void *,void *,float),FastVecAdd(void *,void *,void *);
extern int coll_process_hit(float,void *,int,void *,int);
extern void QueueMobyImpact(void *,void *);
extern int StartAttachedEffect(void *,int,void *);
extern void euler_to_matrix(void *,void *),copy_matrix3x4(void *,void *),multiply_matrix3x3(void *,void *,void *);
extern void math_build_axis_angle_quat(void *,int,float),vec_rotate_by_quaternion(void *,void *,void *);
extern char *beam_trace_and_apply_damage(void *,void *,void *,void *);

/* Starts a camera pulse of the given strength that lasts the given number of frames. */
static inline void SetCameraPulse(CameraSystem *camera, float amount, int ticks)
{
    camera->shake[0].amplitude = amount;
    camera->shake[0].frames = ticks;
    camera->shake[1].amplitude = amount;
    camera->shake[1].frames = ticks;
    camera->shake[0].frames_max = 0;
}

/* Control the two-stage blast and trace its individual fan rays. */
/* Per-frame update for the Blitz Gun moby: charges the blast, fires it in a fan of rays and damages what the rays hit. */
void blitz_gun_update(Moby *moby)
{
    BlitzGunVars *state = moby->pvars;
    char damage[0x30];
    float probe[4], side[4], forward[4], up[4], bias[4];
    float frame[3][4], orientation[3][4], matrix[4][4];
    float origin[4], rotatedBias[4];
    char *hits[20]; int masks[20];
    float rotation[4], ray[4], start[4], end[4];
    int ready, count, i;
    float step, angle;
    if (moby->state == 0) {
        moby->state = 1;
        state->rumble = -1;
        state->delay = 0;
        state->cooldown = 0;
    }
    if (moby->state == 6 && FastDecTimer(&state->flash_frames)) {
        PlayMobySound(2,0,moby);
        moby->state = 1;
    }
    if (moby->seq == moby->next_seq) {
        int flags = moby->anim_flags;
        if (flags & 2)
            anim_start_blended_with_flags(moby,1,0,2,0);
    }
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_l00_set_move_state(HERO_STATE_LOOK_WITH_WEAPON,1);
    fast_dec_float_timer(state);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        unsigned int color;
        if (state->cooldown_left > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else
            color = 0x600FFF0F;
        hud_add_moby_marker(moby,color,0,0x21,-1,4,1.3f,0.0f,90.0f);
    }
    {
        char *owner = moby;
        Moby *self;
        if ((int)g_hero.lock_target)
            g_hero.aim_target = (char *)(int)g_hero.lock_target;
        ready = 1;
        if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
            if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown))
                ready = 0;
        } else
            g_hero.weapon_cooldown = 40;
        if (moby->state == 1 && !g_hero.item_use_locked && state->cooldown_left == 0.0f &&
            g_hero.items[0].ready_frames >= 23 && ready) {
            if ((g_pad_state.held & g_hero.items[0].button_mask) && weapon_spend_ammo(-1,1)) {
                WeaponEntry *weapon = (WeaponEntry *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_BLITZ_GUN]].is_weapon;
                if (g_hero.moby->next_seq == weapon->animation ||
                    g_hero.state.control_mode || g_hero.item_near_wall) {
                    unsigned short startup = g_blitz_startup_ticks;
                    unsigned short delay = g_blitz_delay_ticks_b;
                    unsigned short cooldown = g_blitz_cooldown_ticks_b;
                    state->startup = startup;
                    state->delay = delay;
                    state->cooldown = cooldown;
                    state->is_firing = 1;
                } else {
                    unsigned short delay = g_blitz_delay_ticks_a;
                    unsigned short cooldown = g_blitz_cooldown_ticks_a;
                    state->startup = 2;
                    state->delay = delay;
                    state->cooldown = cooldown;
                    state->is_firing = 0;
                }
                start_equipped_item_animation();
                state->rumble = actuator_play_waves(g_blitz_gun_rumble_waves);
                moby->state = 2;
                state->spin = math_random_angle();
                anim_start_blended(moby,2,0,0);
                state->delay_step = 1.0f / IntToFloat(state->delay);
                state->cooldown_step = 1.0f / IntToFloat(state->cooldown);
                state->spin_2 = math_random_angle();
                {
                    float phase = math_random_angle();
                    int ticks = g_blitz_ticks;
                    state->phase = phase;
                    state->ticks = ticks;
                    state->flash_step = 1.0f / IntToFloat(ticks);
                }
            } else if (g_pad_state.pressed & g_hero.items[0].button_mask) {
                PlayMobySound(4,0,moby);
            }
            if (!((g_pad_state.held & g_hero.items[0].button_mask) && get_ammo(-1) && g_hero.item_anim_active) &&
                state->rumble >= 0) {
                actuator_end_looping_waves(state->rumble);
                state->rumble = -1;
            }
        }
        if (state->startup == 0) {
            FastDecTimer(&state->cooldown);
            FastDecTimer(&state->delay);
            fast_dec_word_timer(&state->ticks);
            if (*(unsigned long *)&state->delay & 0xFFFFFFFF)
                ref_L00_003A53E8_00(beam_draw_ring_and_core,moby);
        }
        if ((unsigned int)(moby->state - 2) >= 2 || !FastDecTimer(&state->startup))
            return;
        self = owner;
        if (g_hero.aim_target) {
            vec_compute_object_to_target(g_hero.aim_target,state->muzzle_position,(g_hero.facing),1.0f);
            qcopy((g_hero.basis), (g_hero.facing));
        }
        if (moby->state == 2) {
            moby->state = 3;
            moby_transform_joint_to_world(moby,0,state->muzzle_position);
            SpawnLayeredParticleBurst(moby,state->muzzle_position);
            qcopy(state->aim_direction, (g_hero.facing));
            ref_L00_003A53E8_00(beam_draw_ring_and_core,moby);
            PlayMobySound(0,0,moby);
            if (state->is_firing)
                SetCameraPulse(&g_camera_l00_state, 0.12f, 30);
            else
                SetCameraPulse(&g_camera_l00_state, 0.06f, 30);
            return;
        }
        moby->state = 6;
        state->flash_frames = 28;
        {
        unsigned short id = (u16)moby->oclass;
        WeaponEntry *weapon = (WeaponEntry *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_BLITZ_GUN]].is_weapon;
        float power = weapon->power;
        *(int *)(damage + 0x14) = 0x10000;
        *(int *)(damage + 0x20) = 1;
        *(u8 *)(damage + 0x18) = 3;
        *(u8 *)(damage + 0x19) = 2;
        *(short *)(damage + 0x1A) = id;
        *(float *)(damage + 0x1C) = power;
        *(char **)(damage + 0x10) = moby;
        }
        FastVecScale(probe,moby->rot_rows[1],-1.35f);
        FastVecAdd(probe,probe,moby->position);
        FastVecScale(side,self->rot_rows,0.275f);
        FastVecAdd(probe,probe,side);
        count = coll_process_hit(1.5f,probe,1,g_hero.moby,0);
        for (i = 0; i < count; i++) {
            if (g_area_hit_targets[i] != g_hero.moby) {
                FastVecScale(damage,moby->rot_rows[1],-1.5f);
                *(float *)(damage + 0xC) = HIT_PUSH_MARK;
                QueueMobyImpact(g_area_hit_targets[i],damage);
                StartAttachedEffect(g_area_hit_targets[i],26,moby);
            }
        }
        euler_to_matrix(matrix,g_blitz_gun_euler_angles);
        copy_matrix3x4(orientation,matrix);
        moby_transform_joint_to_world(moby,0,(char *)origin);
        if (g_hero.item_near_wall == 1) {
            FastVecScale(forward,moby->rot_rows[1],-1.0f);
            FastVecScale(up,self->rot_rows,-1.0f);
            FastVecScale(bias,moby->rot_rows[2],0.1f);
            multiply_matrix3x3(frame,self->rot_rows,orientation);
        } else {
            qcopy(forward, (g_hero.basis));
            qcopy(up, (g_hero.basis[1]));
            FastVecScale(bias,(g_hero.basis[2]),-0.1f);
            multiply_matrix3x3(frame,(g_hero.basis),orientation);
        }
        qcopy(state->aim_direction, forward);
        {
        int rayCount, rayIndex, clearIndex, restoreIndex;
        
        
        step = 1.0471977f;
        angle = 0.0f;
        rayCount = 0;
        for (clearIndex = 0; clearIndex < 20; clearIndex++) { hits[clearIndex] = 0; masks[clearIndex] = 0; }
        {
            for (rayIndex = 19; rayIndex >= 0; rayIndex--) {
                char *hit;
                float spread = math_random_float_range(0.01f,0.3272492588f);
                math_build_axis_angle_quat(rotation,(int)up,spread);
                vec_rotate_by_quaternion(ray,forward,rotation);
                vec_rotate_by_quaternion(rotatedBias,bias,rotation);
                angle = FastAddRotations(math_random_float_range(step * 0.5f,step * 1.5f),angle);
                math_build_axis_angle_quat(rotation,(int)forward,angle);
                vec_rotate_by_quaternion(ray,ray,rotation);
                vec_rotate_by_quaternion(rotatedBias,rotatedBias,rotation);
                FastVecScale(ray,ray,32.0f);
                FastVecAdd(start,origin,rotatedBias);
                FastVecAdd(end,start,ray);
                hit = beam_trace_and_apply_damage(moby,start,end,damage);
                if (hit) {
                    masks[rayCount] = *(int *)(hit + 0x98);
                    hits[rayCount++] = hit;
                    *(int *)(hit + 0x98) = 0;
                }
            }
        }
        for (restoreIndex = 0; restoreIndex < rayCount; restoreIndex++)
            *(int *)(hits[restoreIndex] + 0x98) = masks[restoreIndex];
        }
        {
            WeaponEntry *weapon = (WeaponEntry *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_BLITZ_GUN]].is_weapon;
            state->cooldown_left = 1.0f / weapon->rate;
        }
    }
}
