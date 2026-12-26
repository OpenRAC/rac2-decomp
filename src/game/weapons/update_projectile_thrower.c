#include "common.h"
#include "units.h"
#include "enums/hero_state.h"
#include "pvars/projectile_thrower.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "structs/hero.h"
extern Hero g_hero;


typedef struct {
    char pad0[0x80]; float launchOrigin[4];
    char pad90[0x148]; int action; char pad1DC[0x554]; char aimMatrix[48];
    float aimX, aimY;
    char pad768[0xAC8]; int fireMask;
    char pad1234[0x105C]; unsigned char *moby; int mode;
    char pad2298[0x20]; unsigned char active; char pad22B9[3]; unsigned char locked;
} ThrowHero;
extern CollisionHit g_collision_hit;
extern char g_active_camera[], g_camera_eye_state[], g_throw_moby_list[], g_weapon_table[];
extern unsigned char g_throw_weapon_index;
typedef struct { char pad[0x54]; float speed; char tail[0x88]; } ThrowClass;
extern void moby_compute_throw_velocity(void *, void *, void *, float, float, float);
extern unsigned int stub_empty_8(int, int);
extern int stub_empty_5(int, int);
extern void stub_empty_10(int);
extern int stub_empty_6(int);
extern void stub_empty_11(void);
extern void thrown_item_launch(void *, void *, void *);
extern void *thrown_item_spawn(void *, void *, void *);


/* Updates the hero's item thrower. It holds the item in the hand, shows the aim, and throws it when fire is pressed. */
void UpdateProjectileThrower(unsigned char *self)
{
    struct { Vec4 position, offset, grip, basis[4], launch, end;
        char matrix[48]; char inverse[64]; Vec4 aim, velocity, temp; } frame;
#define position frame.position
#define offset frame.offset
#define grip frame.grip
#define basis frame.basis
#define launch frame.launch
#define end frame.end
#define matrix frame.matrix
#define inverse frame.inverse
#define aim frame.aim
#define velocity frame.velocity
#define temp frame.temp
    ProjectileThrowerVars *data;
    unsigned char *heldData;
    Moby *player;
    float angle, pitch, slope, distance, height, power;
    int hit;
    if (!self) return;
    grip.q = 0;
    grip.f[0] = 0.4f;
    grip.f[1] = -0.15f;
    grip.f[2] = -0.05f;
    data = ((Moby *)self)->pvars;
    copy_matrix3x4(matrix,g_active_camera);
    matrix_from_basis_rows(inverse,matrix);
    if (!data) return;
    qcopy(&position,self+0x10);
    FastVecScale(basis,self+0xD0,-1.0f);
    qcopy(&basis[1],self+0xC0);
    qcopy(&basis[2],self+0xE0);
    transform_vector(&offset,&grip,basis);
    FastVecAdd(data->child_position,&position,&offset);
    if ((unsigned char *)data->child) {
        data->child->ray_collision=1;
    }
    if (!(unsigned char *)data->child || ((unsigned char *)data->child)[0x20]==0xFE || ((unsigned char *)data->child)[0x20]==0xFD)
        data->child=0;
    if (g_hero.state.current==HERO_STATE_LOOK) stub_empty_8(0x1D,1);
    if ((unsigned char *)data->child && !g_hero.item_use_locked) {
        heldData=data->child->pvars;
        velocity.q=0;
        velocity.f[0]=(g_pad_state.held&PAD_L1)?PER_SEC(6):PER_SEC(4);
        aim.q=velocity.q;
        matrix_mul_vec3(&aim,&aim,((ThrowHero *)&g_hero)->aimMatrix);
        launch.f[0]=FastCos(FastAddRotations(-0.361968f,fast_arc_tan(g_hero.facing[0],g_hero.facing[1])))*0.859039f;
        launch.f[1]=FastSin(FastAddRotations(-0.361968f,fast_arc_tan(g_hero.facing[0],g_hero.facing[1])))*0.859039f;
        launch.f[2]=0;
        FastVecAdd(&launch,&launch,g_hero.motion.pos);
        launch.f[2]+=0.49082f;
        fast_arc_tan(aim.f[0],aim.f[1]);
        FastVecScale(&end,&aim,60.0f);
        FastVecAdd(&end,&end,&launch);
        if (g_pad_state.held&PAD_L1) {
            temp.q=0;
            temp.f[2]=6.0f;
            hit=0;
            velocity.q=temp.q;
            transform_vector(&velocity,&velocity,inverse);
            player=g_hero.moby;
            fast_subtract_rotations(player->rot[2],fast_arc_tan(velocity.f[0],velocity.f[1]));
            angle=fast_arc_tan(velocity.f[0],velocity.f[1]);
            pitch=fast_arc_tan(vec_length_xy(&velocity),velocity.f[2]);
            if(pitch>DEG(34)) pitch=DEG(34);
            if(pitch< -DEG(80)) pitch=-DEG(80);
            vec_build_spherical_offset(&velocity,(g_pad_state.held&PAD_L1)?6.0f:4.0f,angle,pitch);
            {
                float planarLength=vec_length_xy(&velocity);
                float z = velocity.f[2];
                if(planarLength!=0) slope=z/planarLength;
                else slope=z*100.0f;
            }
            {
                float fallTime=square_root((g_pad_state.held&PAD_L1)?PER_SEC(0.49f):PER_SEC_SQ(19.6f));
                distance=((fallTime+fallTime)*fallTime)*(1.0f-slope)*367.34692f;
            }
            height=slope*distance;
            if(distance>0) {
                velocity.f[0]=FastCos(angle)*distance;
                velocity.f[1]=FastSin(angle)*distance;
                velocity.f[2]=height;
                FastVecAdd(&temp,g_camera_eye_state,&velocity);
                if(CollLine(g_camera_eye_state,&temp,2,self,0) && (unsigned char *)g_collision_hit.moby!=g_hero.moby) {
                    qcopy(&end,g_collision_hit.point.f);
                    hit=1;
                    angle=fast_arc_tan(end.f[0]-launch.f[0],end.f[1]-launch.f[1]);
                }
                if(!hit) {
                    end.f[0]=(FastCos(angle)*distance)*5.0f;
                    end.f[1]=(FastSin(angle)*distance)*5.0f;
                    end.f[2]=height*5.0f;
                    FastVecAdd(&end,&end,g_camera_eye_state);
                }
            }
        }
        power=(g_pad_state.held&PAD_L1)?6.0f:4.0f;
        moby_compute_throw_velocity(&launch,&end,heldData,PER_SEC_SQ(9.8f),1.0f,power);
    }
    fast_dec_float_timer(&data->charge);
    switch(self[0x20]) {
    case 0:
        data->child=0;
        if (self[0x60]&2) self[0x20]=2;
        else self[0x20]=1;
        /* Fall through. */
    case 1:
        if(self[0x60]&2) self[0x20]=2;
        /* Fall through. */
    case 2:
        if(g_hero.state.current==HERO_STATE_LOOK) stub_empty_8(0x1D,1);
        if(self[0x42]==self[0x43] && self[0x42]==3 && (self[0x60]&2)) anim_start_blended(self,1,0,2);
        if(data->charge==0 && !g_hero.item_use_locked && (g_pad_state.held&g_hero.items[0].button_mask)) {
            if(stub_empty_5(-1,1)) {
                stub_empty_10(4);
                if(self[0x43]!=3) anim_start_blended(self,3,0,2);
                self[0x20]=3;
                {
                    ThrowClass *weapon = &((ThrowClass *)g_weapon_table)[g_throw_weapon_index];
                    data->charge = 1.0f / weapon->speed;
                }
            } else PlayMobySound(4,0,self);
        }
        if(!(g_pad_state.held&g_hero.items[0].button_mask) || !stub_empty_6(-1)) {
            if(g_hero.item_anim_frames>=9 || !g_hero.item_anim_active) stub_empty_11();
        }
        break;
    case 3:
        if(self[0x42]==self[0x43] && self[0x42]==3 && moby_get_anim_value(self)>=2.0f) {
            if((unsigned char *)data->child) {
                thrown_item_launch(&launch,(unsigned char *)data->child,data->child->pvars);
                AddMobyToIndexList((unsigned char *)data->child,g_throw_moby_list,0x3F);
                data->child=0;
                data->throw_delay=10;
            }
            self[0x20]=2;
        }
        break;
    case 4: break;
    case 5: self[0x20]=6; break;
    case 6:
        if((unsigned char *)data->child) {DeleteMoby((unsigned char *)data->child);data->child=0;}
        break;
    }
    fast_dec_word_timer(&data->throw_delay);
    if((unsigned char *)data->child) qcopy((unsigned char *)data->child+0x10,data->child_position);
    else if(!data->throw_delay && stub_empty_6(-1)) {
        qzero_nc(&aim);
        data->child=thrown_item_spawn(self,data->child_position,&aim);
    }
}
#undef position
#undef offset
#undef grip
#undef basis
#undef launch
#undef end
#undef matrix
#undef inverse
#undef aim
#undef velocity
#undef temp
