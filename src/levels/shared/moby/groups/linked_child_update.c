#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/ranged_enemy.h"

/* linked_child_update is a unit of its own: it reads $gp data (-G8) and reaches
 * g_frame_l02_counter through an unsplit lui/lw pair (MACRO_ADDR), which conflicts with the
 * main file's sda declaration of that word. The two constant-store runs keep retail's
 * order only in the source order below (sched1 issues a shared constant's REG_DEAD
 * store at its own position and the other one last). */
extern char g_camera_l02_position[];
extern int g_frame_l02_counter MACRO_ADDR;
extern int g_linked_child_frame_counter __attribute__((sda));
extern int ref_L02_003CC7B0_01(float);
extern char *ref_L02_003CC7B0_02(int);
extern void ref_L02_003CC7B0_03(void *,void *);
extern float ref_L02_003CC7B0_04(void);
extern int ref_L02_003CC7B0_05(int);
extern void ref_L02_003CC7B0_06(void *,int,int);
extern float ref_L02_003CC7B0_07(void *,void *);
extern void ref_L02_003CC7B0_08(void *);
extern void ref_L02_003CC7B0_09(void *,int,void *);
extern void ref_L02_003CC7B0_10(void *,void *);
extern char *ref_L02_003CC7B0_11(void *,int,int);
extern int ref_L02_003CC7B0_12(void *,void *,int);
extern void ref_L02_003CC7B0_13(void *);
extern void ref_L02_003CC7B0_14(void *);
extern int ref_L02_003CC7B0_15(int,int);
extern void ref_L02_003CC7B0_16(void *,int,int,int,float,float);
extern float ref_L02_003CC7B0_17(float,float);
extern float ref_L02_003CC7B0_18(float,float);
typedef struct CC7Data {
    char pad0[0x28];
    unsigned char kind;
    unsigned char init;
    char pad2a[0x4];
    unsigned char mode;
    char pad2f[0x1];
    float f30;
    char pad34[0x14];
    unsigned char b48;
    char pad49[0x1];
    unsigned char b4a;
    char pad4b[0x15];
    unsigned char b60;
    char pad61[0x4];
    unsigned char b65;
    char pad66[0x3];
    unsigned char b69;
    char pad6a[0x16];
    float f80;
    float f84;
    char pad88[0x4];
    float f8c;
    float f90;
    char pad94[0x4];
    int w98;
    char pad9c[0x30];
    int wcc;
    char padd0[0x30];
    float f100;
    float f104;
    float f108;
    float f10c;
    float f110;
    char pad114[0x1c];
    float f130;
    float f134;
    char pad138[0x4];
    int w13c;
    char pad140[0xc];
    char * p14c;
    char pad150[0xb0];
    int w200;
    int w204;
    char pad208[0x108];
    short h310;
    short h312;
    int w314;
    int w318;
    int w31c;
    int w320;
    int w324;
    int w328;
    char pad32c[0x4];
    int w330;
    char pad334[0x8];
    int w33c;
    char pad340[0x30];
    char *other;
    char pad374[0x6];
    short h37a;
    char pad37c[0xa];
    short h386;
    float f388;
    float f38c;
} CC7Data;
/* Update for a moby that owns a linked child object. It sets itself up on the first frame, keeps the child on its matrix, and checks hits, timers and when the player may use it. */
int linked_child_update(Moby *obj) {
    RangedEnemyVars *data=obj->pvars;
    unsigned char *hit;
    char *child;
    float mat[16] __attribute__((aligned(16)));
    int value, allowed;
    if (!(unsigned char)obj->state) {
        data->info.look_range=ref_L02_003CC7B0_01(15.0f);
        data->info.look_height=ref_L02_003CC7B0_01(19.2f);
        data->info.unk_09=1;
        if (data->path==-1 || data->unk_31C==-1) return 1;
        {
            qcopy(data->target,obj->position); qcopy(&data->goal_x,obj->position);
            data->reaction.state=16; data->reaction.behavior=3; data->reaction.radius=0.5f;
            data->reaction.height=0.5f; data->reaction.burn_particles=0xfe; data->reaction.bounce=0.4f;
            data->reaction.min_height=obj->position[2]-6.0f; data->reaction.area_path=data->unk_330;
            data->reaction.air_anim=19; data->info.weight=3; data->info.aim_height=1.25f;
            if (!data->unk_310) data->attached_moby=ref_L02_003CC7B0_02(0xa20 /* moby class 2592 */);
            else data->attached_moby=ref_L02_003CC7B0_02(0xa21 /* moby class 2593 */);
            child=data->attached_moby;
            if (!child) return 1;
            ref_L02_003CC7B0_03(child,obj);
            *(unsigned short *)((u8 *)data->attached_moby + 0x32)=(unsigned short)obj->draw_dist;
            *(unsigned short *)((u8 *)data->attached_moby + 0x34)|=0x100;
            data->glow_phase=ref_L02_003CC7B0_04();
            data->phase=ref_L02_003CC7B0_04();
            data->move.arrive_distance=0.05f; data->move.clearance=0.2f; data->move.radius=0.825f; data->move.max_step_up=0.4f;
            data->move.max_step_down=0.4f; data->move.max_slope=1.5707964897155762f; data->move.walk_angle=0.523598849773407f;
            data->move.area_path=data->path; data->move.body_turns[1]=&data->joint1_turn;
            data->info.morph=1;
            if (ref_L02_003CC7B0_05(2)) obj->flags|=0x8000; else obj->flags&=0x7fff;
            if (data->unk_312) {
                ref_L02_003CC7B0_06(obj,23,4);
                obj->collision=0; obj->flags=(obj->flags|0x41)&0xefff;
                *(unsigned short *)((u8 *)data->attached_moby + 0x34)|=0x41;
                *(unsigned short *)((u8 *)data->attached_moby + 0x34)&=0xefff; *(int *)((u8 *)data->attached_moby + 0x98)=0;
            } else if (data->path_2!=-1 && data->cuboid_index_324!=-1) ref_L02_003CC7B0_06(obj,17,4);
            else if (data->group!=-1) ref_L02_003CC7B0_06(obj,19,4);
            else ref_L02_003CC7B0_06(obj,1,0);
        }
    }
    if (obj->in_view && ref_L02_003CC7B0_07(obj->position,g_camera_l02_position)<24.0f) {
        ref_L02_003CC7B0_08(obj); obj->shadow_range=22;
    }
    ref_L02_003CC7B0_09(obj,0,mat);
    ref_L02_003CC7B0_10(data->attached_moby+0xc0,mat);
    qcopy(data->attached_moby+0x10,mat+12);
    hit=ref_L02_003CC7B0_11(obj,0x10000,0);
    if (hit && *(char **)((u8 *)hit + 0x20) && *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa)==0xb5a /* moby class 2906 */) obj->hit_slot=MOBY_NO_HIT;
    if (ref_L02_003CC7B0_12(obj,&data->reaction,0)) ref_L02_003CC7B0_13(obj);
    if ((unsigned char)data->info.morph==2) ref_L02_003CC7B0_14(obj);
    if (data->unk_314!=-1 && (g_linked_child_frame_counter&15)==(((int)obj>>8)&15)) {
        value=ref_L02_003CC7B0_15(data->unk_314,-1);
        if (value<data->unk_37A) data->timer_386=300;
        data->unk_37A=value;
    }
    if (((unsigned char)obj->behavior!=3 && (unsigned char)obj->state!=23) || !(g_frame_l02_counter&15))
        ref_L02_003CC7B0_16(obj,data->unk_31C,0,0,16.0f,0.0f);
    if (data->aim.found==1) {
        if (data->was_called) {
            allowed=0;
            if (g_hero.coll_hit_moby==obj || g_hero.moby_ahead==obj || (g_hero.grounded_frames && !(int)g_hero.ground_moby)) allowed=1;
            else if (ref_L02_003CC7B0_18(obj->rot[2],ref_L02_003CC7B0_17(data->aim.position[0]-obj->position[0],data->aim.position[1]-obj->position[1]))<1.5707964897155762f) allowed=1;
            if (!allowed) data->aim.found=0; else data->timer_386=300;
        } else data->timer_386=300;
    } else if (data->timer_386) {
        data->aim.moby=(int)g_hero.moby; qcopy(&data->aim,g_hero.motion.near_ground_point); data->aim.found=1;
    }
    return 0;
}
