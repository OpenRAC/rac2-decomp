#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "pvars/blitz_gun.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/camera.h"
#include "structs/rumble.h"
#include "game/particles.h"
#include "game/render.h"

extern RumbleWave g_blitz_gun_rumble_waves[];
extern float g_blitz_gun_euler_angles[4] __attribute__((sda));
extern unsigned int g_blitz_startup_ticks __attribute__((sda));
extern unsigned int g_blitz_delay_ticks_a __attribute__((sda));
extern unsigned int g_blitz_delay_ticks_b __attribute__((sda));
extern unsigned int g_blitz_cooldown_ticks_a __attribute__((sda));
extern unsigned int g_blitz_cooldown_ticks_b __attribute__((sda));
extern int g_blitz_ticks __attribute__((sda));
extern PadState g_pad_state NOT_SDA;
extern CameraSystem g_camera_l00 NOT_SDA;
extern Moby *g_nearby_mobys_l00[];
extern void hud_add_moby_marker(void *,unsigned int,void *,int,int,int,float,float,float);
/* The binder: gfx_add_draw_callback_third in 23 programs, its twin gfx_queue_draw_callback in levels 08, 09,
   19 and 30, so the call carries a name without an address. */
extern int coll_process_hit(float,void *,int,void *,int);

static inline void SetCameraPulse(CameraSystem *camera, float amount, int ticks)
{
    camera->shake[0].amplitude = amount;
    camera->shake[0].frames = ticks;
    camera->shake[1].amplitude = amount;
    camera->shake[1].frames = ticks;
    camera->shake[0].frames_max = 0;
}

/* The blast's scratch matrix runs straight into the ray origin and bias and the list of objects hit. */
typedef struct { float rows[2][4]; float origin[4]; float bias[4]; char *hits[20]; } RayTail;
typedef struct { float rows[2][4]; RayTail tail; } RayBlock;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 *moby;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ f32 power;
    /* 0x20 */ s32 unk_20;
} BlitzGunUpdateDamage;

/* Control the two-stage blast and trace its individual fan rays. */
void blitz_gun_update_pal(Moby *moby)
{
    BlitzGunVars *state = moby->pvars;
    char damage[0x30];
    float probe[4], side[4], forward[4], up[4], bias[4];
    float frame[3][4], orientation[3][4];
    RayBlock block;
    int masks[20];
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
        hero_set_move_state_l00(HERO_STATE_LOOK_WITH_WEAPON,1);
    fast_dec_float_timer(state);
    {
    BlitzGunVars *holder = state;
    BlitzGunVars *vars;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        unsigned int color;
        if (state->cooldown_left > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else
            color = 0x600FFF0F;
        hud_add_moby_marker(moby,color,0,0x21,-1,4,1.3f,0.0f,90.0f);
    }
    {
        Moby *owner = moby;
        Moby *self;
        if ((int)g_hero.lock_target)
            g_hero.aim_target = (char *)(int)g_hero.lock_target;
        ready = 1;
        if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
            if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown))
                ready = 0;
        } else
            g_hero.weapon_cooldown = PAL_FRAMES(40);
        if (moby->state == 1 && !g_hero.item_use_locked && state->cooldown_left == 0.0f &&
            g_hero.items[0].ready_frames >= PAL_FRAMES(23) && ready) {
            if ((g_pad_state.held & g_hero.items[0].button_mask) && weapon_spend_ammo(-1,1)) {
                WeaponRow *weapon = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_BLITZ_GUN]].is_weapon;
                if (g_hero.moby->next_seq == weapon->fire_anim ||
                    g_hero.state.control_mode || g_hero.item_near_wall) {
                    { short v = PAL_FRAMES(g_blitz_startup_ticks); state->startup = v; }
                    { short v = PAL_FRAMES(g_blitz_delay_ticks_b); state->delay = v; }
                    { short v = PAL_FRAMES(g_blitz_cooldown_ticks_b); state->cooldown = v; }
                    state->is_firing = 1;
                } else {
                    unsigned short delay = g_blitz_delay_ticks_a;
                    unsigned short cooldown = g_blitz_cooldown_ticks_a;
                    state->startup = 2;
                    { short v = PAL_FRAMES(g_blitz_delay_ticks_a); state->delay = v; }
                    { short v = PAL_FRAMES(g_blitz_cooldown_ticks_a); state->cooldown = v; }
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
                state->phase = math_random_angle();
                {
                    int t = PAL_FRAMES(g_blitz_ticks);
                    state->ticks = t;
                    state->flash_step = 1.0f / IntToFloat(t);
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
                gfx_register_overlay_draw_callback(beam_draw_ring_and_core,moby);
        }
        if ((unsigned int)(moby->state - 2) >= 2 || !FastDecTimer(&state->startup))
            return;
        self = owner;
        vars = holder;
        {
        RayTail *tail = &block.tail;
        if (g_hero.aim_target) {
            vec_compute_object_to_target(g_hero.aim_target,state->muzzle_position,g_hero.facing,1.0f);
            qcopy(g_hero.basis, g_hero.facing);
        }
        if (moby->state == 2) {
            moby->state = 3;
            moby_transform_joint_to_world(moby,0,state->muzzle_position);
            SpawnLayeredParticleBurst(moby,state->muzzle_position);
            qcopy(state->aim_direction, g_hero.facing);
            gfx_register_overlay_draw_callback(beam_draw_ring_and_core,moby);
            PlayMobySound(0,0,moby);
            if (state->is_firing)
                SetCameraPulse(&g_camera_l00, 0.12f, PAL_FRAMES(30));
            else
                SetCameraPulse(&g_camera_l00, 0.06f, PAL_FRAMES(30));
            return;
        }
        moby->state = 6;
        state->flash_frames = PAL_FRAMES(28);
        {
        unsigned short id = (u16)moby->oclass;
        WeaponRow *weapon = &g_weapon_table_l00[g_item_slot_to_record[ITEM_BLITZ_GUN]].is_weapon;
        float power = weapon->damage;
        ((BlitzGunUpdateDamage *)damage)->unk_14 = 0x10000;
        ((BlitzGunUpdateDamage *)damage)->unk_20 = 1;
        ((BlitzGunUpdateDamage *)damage)->unk_18 = 3;
        ((BlitzGunUpdateDamage *)damage)->unk_19 = 2;
        ((BlitzGunUpdateDamage *)damage)->unk_1A = id;
        ((BlitzGunUpdateDamage *)damage)->power = power;
        ((BlitzGunUpdateDamage *)damage)->moby = moby;
        FastVecScale(probe,moby->rot_rows[1],-1.35f);
        FastVecAdd(probe,probe,moby->position);
        FastVecScale(side,self->rot_rows,0.275f);
        FastVecAdd(probe,probe,side);
        count = coll_process_hit(1.5f,probe,1,g_hero.moby,0);
        for (i = 0; i < count; i++) {
            if (g_nearby_mobys_l00[i] != g_hero.moby) {
                FastVecScale(damage,moby->rot_rows[1],-1.5f);
                ((BlitzGunUpdateDamage *)damage)->unk_0C = HIT_PUSH_MARK;
                QueueMobyImpact(g_nearby_mobys_l00[i],damage);
                StartAttachedEffect(g_nearby_mobys_l00[i],26,moby);
            }
        }
        euler_to_matrix(&block,g_blitz_gun_euler_angles);
        copy_matrix3x4(orientation,&block);
        moby_transform_joint_to_world(moby,0,block.tail.origin);
        if (g_hero.item_near_wall == 1) {
            FastVecScale(forward,moby->rot_rows[1],-1.0f);
            FastVecScale(up,self->rot_rows,-1.0f);
            FastVecScale(bias,moby->rot_rows[2],0.1f);
            multiply_matrix3x3(frame,self->rot_rows,orientation);
        } else {
            qcopy(forward, g_hero.basis);
            qcopy(up, g_hero.basis[1]);
            FastVecScale(bias,g_hero.basis[2],-0.1f);
            multiply_matrix3x3(frame,g_hero.basis,orientation);
        }
        qcopy(vars->aim_direction, forward);
        {
        int rayCount, rayIndex, clearIndex, restoreIndex;
        
        
        step = DEG(60);
        angle = 0.0f;
        rayCount = 0;
        {
            char **list = tail->hits;
            for (clearIndex = 0; clearIndex < 20; clearIndex++) { list[clearIndex] = 0; masks[clearIndex] = 0; }
        }
        {
            for (rayIndex = 19; rayIndex >= 0; rayIndex--) {
                Moby *hit;
                float spread = math_random_float_range(0.01f,0.32724926f);
                math_build_axis_angle_quat(rotation,up,spread);
                vec_rotate_by_quaternion(ray,forward,rotation);
                vec_rotate_by_quaternion(block.tail.bias,bias,rotation);
                angle = FastAddRotations(math_random_float_range(step * 0.5f,step * 1.5f),angle);
                math_build_axis_angle_quat(rotation,forward,angle);
                vec_rotate_by_quaternion(ray,ray,rotation);
                vec_rotate_by_quaternion(block.tail.bias,block.tail.bias,rotation);
                FastVecScale(ray,ray,32.0f);
                FastVecAdd(start,block.tail.origin,block.tail.bias);
                FastVecAdd(end,start,ray);
                hit = beam_trace_and_apply_damage(moby,start,end,&damage);
                if (hit) {
                    masks[rayCount] = hit->collision;
                    {
                        char **list = tail->hits;
                        list[rayCount++] = hit;
                    }
                    hit->collision = 0;
                }
            }
        }
        {
            char **list = tail->hits;
            for (restoreIndex = 0; restoreIndex < rayCount; restoreIndex++)
                *(int *)(list[restoreIndex] + 0x98) = masks[restoreIndex];
        }
        }
        {
            WeaponRow *weapon = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_BLITZ_GUN]].is_weapon;
            state->cooldown_left = 1.0f / weapon->shots_per_second;
        }
        }
        }
    }
    }
}
