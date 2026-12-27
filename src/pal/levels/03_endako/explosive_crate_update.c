#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/audio.h"
#include "vector_math.h"
#include "structs/camera.h"
#include "globals/linked_effect_entry.h"

extern CheckpointState g_level_checkpoint_l03;

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/impact.h"
extern s32 g_current_map_index MACRO_ADDR;
extern unsigned char g_moby_nibble_table[];
extern LinkedEffectEntry *g_cuboids_l03 MACRO_ADDR;
extern s32 g_level_frame_count_l03 MACRO_ADDR;
extern CameraSystem g_camera_l03;
extern void moby_init_effect_track(char *);
extern int coll_sweep_from_object(char *,char *,s32,s32,s32,s32,f32,f32,f32);
extern char *part_spawn_blast_effect_moby_pal(char *,char *,char *,f32);
typedef struct {
    char pad[0x5C]; s32 flags, effect, index; char pad68[8];
    f32 home[4], velocity[4], displacement[4];
    s32 node, unknownA4; f32 ground, damping; s32 pending, drawFlags;
    s16 delay, respawnDelay; s32 effectTimer;
} Private7E20;

/* Every state, and an out-of-range one, ends at the private block's effect timer, which keeps
   the private pointer live across the whole switch.
   &p->displacement and &p->velocity are written out each time: gcse keeps the first computation
   in a saved register. */
/* Updates an explosive crate: rests, falls when it loses its ground, flashes, blows up and respawns later. (PAL: 50 Hz timings) */
void explosive_crate_update_pal(Moby *moby)
{
    char temp_pos[0x10] __attribute__((aligned(16)));
    char direction[0x10] __attribute__((aligned(16)));
    char hit[0x10] __attribute__((aligned(16)));
    Moby *actor=(Moby *)moby;
    Private7E20 *vars = actor->pvars;
    switch (actor->state) {
    case 0: {
        u16 id;
        vars->drawFlags=actor->glow_color;
        vars->ground=actor->position[2];
        qcopy((char *)&vars->home,actor->position);
        vars->flags|=1;
        if (actor->oclass==MOBY_CLASS_EXPLOSIVE_CRATE_3) {
            id=(u16)actor->uid;
            if (g_level_checkpoint_l03.mobys.gone[(s16)id] ||
                ((g_moby_nibble_table[((s16)id>>1)+(g_current_map_index<<10)] >> ((id&1)?4:0))&7)) {
                qcopy(actor->position,g_cuboids_l03[vars->index].position);
            }
        }
        moby_set_state(moby,1,-1);
        break;
    }
    case 1: {
        u16 id;
        if (!(g_level_frame_count_l03&7)) {
            if (coll_probe_ground_height_below(actor->position,0,0.5f)+0.05f<=actor->position[2])
                moby_set_state(moby,3,-1);
        }
        if (actor->oclass==MOBY_CLASS_EXPLOSIVE_CRATE_4) {
            Impact *hit_moby=moby_get_hit(moby,0x10001,0);
            if (hit_moby) {
                moby_set_state(moby,4,-1);
                if (*(char **)(&hit_moby->source) && *(s16 *)(*(char **)(&hit_moby->source)+0xAA)==0xB85)
                    vars->delay=1;
                else vars->delay=8;
            }
            if (g_hero.coll_hit_moby==moby || g_hero.ground_moby==moby ||
                g_hero.moby_ahead==moby || g_hero.ledge_moby==moby)
                moby_set_state(moby,4,-1);
        } else if (vars->pending && g_hero.state.current!=HERO_STATE_RIDE) {
            vars->pending=0;
            if (IsPointInCuboid(actor->position,vars->index)) {
                qcopy(actor->position,g_cuboids_l03[vars->index].position);
                id=(u16)actor->uid;
                if (id&1) {
                    u8 *packed_byte=&g_moby_nibble_table[((s16)id>>1)+(g_current_map_index<<10)];
                    if (((*packed_byte>>4)&7)!=7) *packed_byte+=16;
                } else {
                    u8 *packed_byte=&g_moby_nibble_table[((s16)id>>1)+(g_current_map_index<<10)];
                    if ((*packed_byte&7)!=7) *packed_byte+=1;
                }
            } else path_push_point_away(vars->effect,actor->position,actor->position,2.5f);
        }
        break;
    }
    case 2: {
        f32 pull_length;
        f32 offset=2.3f;
        vars->displacement[2]+=offset;
        pull_length=FastVecLength((char *)&vars->displacement);
        if (pull_length!=0.0f) {
            math_approach_target_with_braking(&vars->damping,pull_length,PAL_ACCEL(PER_SEC_SQ(1)),PAL_ACCEL(PER_SEC_SQ(1)),PAL_SPEED(PER_SEC(1)));
            pull_length-=vars->damping;
            if (pull_length<0.0f) pull_length=0.0f;
            vec_scale_to_length((char *)&vars->displacement,(char *)&vars->displacement,pull_length);
        }
        vars->displacement[2]-=offset;
        moby_transform_joint_to_world(vars->node,2,temp_pos);
        FastVecAdd(actor->position,temp_pos,(char *)&vars->displacement);
        break;
    }
    case 3: {
        vars->velocity[2]-=0.012f;
        FastVecAdd(actor->position,actor->position,(char *)&vars->velocity);
        path_push_point_away(vars->effect,actor->position,actor->position,1.25f);
        vars->ground=coll_probe_ground_height_below(actor->position,0,0.5f);
        if (actor->position[2]<=vars->ground) {
            if (actor->oclass==MOBY_CLASS_EXPLOSIVE_CRATE_4) {
                if (GetCollHitMaterial()==1) moby_set_state(moby,5,-1);
                else moby_set_state(moby,4,-1);
            } else moby_set_state(moby,1,-1);
            snd_play_from_class_bank(3,0,moby,0x94A);
            vars->effectTimer=2;
            vec_clear_128((char *)&vars->velocity);
            actor->position[2]=vars->ground;
            vars->pending=1;
        }
        moby_init_effect_track(moby);
        break;
    }
    case 4:
        if (flag_set_first_pending(moby) && !vars->delay) vars->delay=108;
        if (FastDecTimer((char *)&vars->delay)) moby_set_state(moby,5,-1);
        if (vars->delay%50<8) {
            snd_play_from_class_bank(0,0,moby,0xCFC);
            actor->glow_color=0x800000C0;
        } else actor->glow_color=vars->drawFlags;
        break;
    case 5: {
        char *position=(char *)actor->position;
        qcopy(temp_pos,position);
        *(f32 *)(temp_pos+8)+=1.0f;
        snd_play_from_class_bank(1,0,moby,0xCFC);
        FastVecSub(direction,(char *)g_camera_l03.pos,temp_pos);
        vec_scale_to_length(direction,direction,1.0f);
        *(VecQuad *)(hit)=0;
        *(f32 *)(hit+8)=1.0f;
        FastVecAdd(hit,hit,position);
        coll_sweep_from_object(moby,hit,0x10001,0,1,0,4.0f,4.0f,1.0f);
        part_spawn_blast_effect_moby_pal(moby,temp_pos,direction,0.0f);
        actor->collision=0;
        actor->flags=(actor->flags|0x41)&~0x1000;
        moby_set_state(moby,6,-1);
        break;
    }
    case 6:
        if (flag_set_first_pending(moby)) vars->respawnDelay=50;
        if (FastDecTimer((char *)&vars->respawnDelay)) {
            qcopy(actor->position,(char *)&vars->home);
            qcopy(temp_pos,actor->position);
            *(f32 *)(temp_pos+8)+=1.3f;
            if (!coll_test_point(temp_pos,0,moby,1.2f) &&
                (*(f32 *)(temp_pos+8)+=1.0f,!coll_test_point(temp_pos,0,moby,1.2f))) {
                moby_set_state(moby,1,-1);
                actor->glow_color=vars->drawFlags;
                actor->flags=(actor->flags&~0x41)|0x1000;
                actor->collision=moby->pclass->collision;
                moby_fuse_linked_objects(moby,(char *)&vars->home,actor->rot,0,0);
                actor->hit_slot=255;
            } else vars->respawnDelay=25;
        }
        break;
    }
    if (fast_dec_word_timer((char *)&vars->effectTimer)==2) {
        g_camera_l03.shake[2].amplitude=0.1f;
        g_camera_l03.shake[2].frames=50;
        g_camera_l03.shake[0].amplitude=0.1f;
        g_camera_l03.shake[0].frames=25;
        g_camera_l03.shake[0].frames_max=0;
    }
}
