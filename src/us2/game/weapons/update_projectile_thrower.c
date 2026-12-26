#include "include_asm.h"

#include "common.h"
#include "pvars/projectile_thrower.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/pad.h"
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void anim_start_blended(void *, int, int, int);
extern void DeleteMoby(void *);
typedef struct {
    char pad0[0x80]; float launchOrigin[4];
    char pad90[0x148]; int action; char pad1DC[0x554]; char aimMatrix[48];
    float aimX, aimY;
    char pad768[0xAC8]; int fireMask;
    char pad1234[0x105C]; unsigned char *moby; int mode;
    char pad2298[0x20]; unsigned char active; char pad22B9[3]; unsigned char locked;
} ThrowHero;
extern ThrowHero g_hero;
extern PadState g_pad_state;
extern CollisionHit g_collision_hit;
extern char g_active_camera[], g_camera_eye_state[], g_throw_moby_list[], g_weapon_table[];
extern unsigned char g_throw_weapon_index;
typedef struct { char pad[0x54]; float speed; char tail[0x88]; } ThrowClass;
extern void copy_matrix3x4(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_subtract_rotations(float, float);
extern float vec_length_xy(void *);
extern float square_root(float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern void moby_compute_throw_velocity(void *, void *, void *, float, float, float);
extern int fast_dec_float_timer(void *);
extern int fast_dec_word_timer(void *);
extern unsigned int stub_empty_7(int, int);
extern int stub_empty_5();
extern void stub_empty_9(int);
extern int PlayMobySound(int, int, void *);
extern void stub_empty_10();
extern float moby_get_anim_value(void *);
extern void thrown_item_launch(void *, void *, void *);
extern void AddMobyToIndexList(void *, void *, int);
extern void *thrown_item_spawn(void *, void *, void *);
extern unsigned int stub_empty_8(int, int);
extern void stub_empty_11();
extern int stub_empty_6(int);

/* Updates the projectile thrower weapon: aims the arc from the camera, spawns the held projectile and launches it when fired (v2.00 copy). */
void UpdateProjectileThrower_us2(unsigned char *moby)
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
    unsigned char *vars, *held_data, *hero_moby;
    float angle, pitch, slope, distance, height, power;
    int hit;
    if (!moby) return;
    grip.q = 0;
    grip.f[0] = 0.4f;
    grip.f[1] = -0.15f;
    grip.f[2] = -0.05f;
    vars = *(unsigned char **)((u8 *)moby + 0x68);
    copy_matrix3x4(matrix,g_active_camera);
    matrix_from_basis_rows(inverse,matrix);
    if (!vars) return;
    qcopy(&position,moby+0x10);
    FastVecScale(basis,moby+0xD0,-1.0f);
    qcopy(&basis[1],moby+0xC0);
    qcopy(&basis[2],moby+0xE0);
    transform_vector(&offset,&grip,basis);
    FastVecAdd(((ProjectileThrowerVars *)vars)->unk_40,&position,&offset);
    if ((unsigned char *)((ProjectileThrowerVars *)vars)->child) {
        *(int *)((u8 *)(unsigned char *)((ProjectileThrowerVars *)vars)->child + 0x9C)=1;
    }
    if (!(unsigned char *)((ProjectileThrowerVars *)vars)->child || ((unsigned char *)((ProjectileThrowerVars *)vars)->child)[0x20]==0xFE || ((unsigned char *)((ProjectileThrowerVars *)vars)->child)[0x20]==0xFD)
        ((ProjectileThrowerVars *)vars)->child=0;
    if (g_hero.mode==1) stub_empty_8(0x1D,1);
    if ((unsigned char *)((ProjectileThrowerVars *)vars)->child && !g_hero.locked) {
        held_data=*(unsigned char **)((u8 *)(unsigned char *)((ProjectileThrowerVars *)vars)->child + 0x68);
        velocity.q=0;
        velocity.f[0]=(g_pad_state.held&PAD_L1)?0.10000000894f:0.06666667014f;
        aim.q=velocity.q;
        matrix_mul_vec3(&aim,&aim,g_hero.aimMatrix);
        launch.f[0]=FastCos(FastAddRotations(-0.3619680106639862f,fast_arc_tan(g_hero.aimX,g_hero.aimY)))*0.8590390086f;
        launch.f[1]=FastSin(FastAddRotations(-0.3619680106639862f,fast_arc_tan(g_hero.aimX,g_hero.aimY)))*0.8590390086f;
        launch.f[2]=0;
        FastVecAdd(&launch,&launch,g_hero.launchOrigin);
        launch.f[2]+=0.4908199906f;
        fast_arc_tan(aim.f[0],aim.f[1]);
        FastVecScale(&end,&aim,60.0f);
        FastVecAdd(&end,&end,&launch);
        if (g_pad_state.held&PAD_L1) {
            temp.q=0;
            temp.f[2]=6.0f;
            hit=0;
            velocity.q=temp.q;
            transform_vector(&velocity,&velocity,inverse);
            hero_moby=g_hero.moby;
            fast_subtract_rotations(((Moby *)hero_moby)->rot[2],fast_arc_tan(velocity.f[0],velocity.f[1]));
            angle=fast_arc_tan(velocity.f[0],velocity.f[1]);
            pitch=fast_arc_tan(vec_length_xy(&velocity),velocity.f[2]);
            if(pitch>0.5934119821f) pitch=0.5934119821f;
            if(pitch< -1.396263599f) pitch=-1.396263599f;
            vec_build_spherical_offset(&velocity,(g_pad_state.held&PAD_L1)?6.0f:4.0f,angle,pitch);
            {
                float planar_length=vec_length_xy(&velocity);
                float z = velocity.f[2];
                if(planar_length!=0) slope=z/planar_length;
                else slope=z*100.0f;
            }
            {
                float fall_time=square_root((g_pad_state.held&PAD_L1)?0.008166667074f:0.005444444716f);
                distance=((fall_time+fall_time)*fall_time)*(1.0f-slope)*367.3469238f;
            }
            height=slope*distance;
            if(distance>0) {
                velocity.f[0]=FastCos(angle)*distance;
                velocity.f[1]=FastSin(angle)*distance;
                velocity.f[2]=height;
                FastVecAdd(&temp,g_camera_eye_state,&velocity);
                if(CollLine(g_camera_eye_state,&temp,2,moby,0) && (unsigned char *)g_collision_hit.moby!=g_hero.moby) {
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
        moby_compute_throw_velocity(&launch,&end,held_data,0.002722222358f,1.0f,power);
    }
    fast_dec_float_timer(&((ProjectileThrowerVars *)vars)->unk_58);
    switch(moby[0x20]) {
    case 0:
        ((ProjectileThrowerVars *)vars)->child=0;
        if (moby[0x60]&2) moby[0x20]=2;
        else moby[0x20]=1;
        /* Fall through. */
    case 1:
        if(moby[0x60]&2) moby[0x20]=2;
        /* Fall through. */
    case 2:
        if(g_hero.mode==1) stub_empty_8(0x1D,1);
        if(moby[0x42]==moby[0x43] && moby[0x42]==3 && (moby[0x60]&2)) anim_start_blended(moby,1,0,2);
        if(((ProjectileThrowerVars *)vars)->unk_58==0 && !g_hero.locked && (g_pad_state.held&g_hero.fireMask)) {
            if(stub_empty_5(-1,1)) {
                stub_empty_10(4);
                if(moby[0x43]!=3) anim_start_blended(moby,3,0,2);
                moby[0x20]=3;
                {
                    ThrowClass *weapon = &((ThrowClass *)g_weapon_table)[g_throw_weapon_index];
                    ((ProjectileThrowerVars *)vars)->unk_58 = 1.0f / weapon->speed;
                }
            } else PlayMobySound(4,0,moby);
        }
        if(!(g_pad_state.held&g_hero.fireMask) || !stub_empty_6(-1)) {
            if(g_hero.action>=9 || !g_hero.active) stub_empty_11();
        }
        break;
    case 3:
        if(moby[0x42]==moby[0x43] && moby[0x42]==3 && moby_get_anim_value(moby)>=2.0f) {
            if((unsigned char *)((ProjectileThrowerVars *)vars)->child) {
                thrown_item_launch(&launch,(unsigned char *)((ProjectileThrowerVars *)vars)->child,*(unsigned char **)((u8 *)(unsigned char *)((ProjectileThrowerVars *)vars)->child + 0x68));
                AddMobyToIndexList((unsigned char *)((ProjectileThrowerVars *)vars)->child,g_throw_moby_list,0x3F);
                ((ProjectileThrowerVars *)vars)->child=0;
                ((ProjectileThrowerVars *)vars)->unk_54=10;
            }
            moby[0x20]=2;
        }
        break;
    case 4: break;
    case 5: moby[0x20]=6; break;
    case 6:
        if((unsigned char *)((ProjectileThrowerVars *)vars)->child) {DeleteMoby((unsigned char *)((ProjectileThrowerVars *)vars)->child);((ProjectileThrowerVars *)vars)->child=0;}
        break;
    }
    fast_dec_word_timer(&((ProjectileThrowerVars *)vars)->unk_54);
    if((unsigned char *)((ProjectileThrowerVars *)vars)->child) qcopy((unsigned char *)((ProjectileThrowerVars *)vars)->child+0x10,((ProjectileThrowerVars *)vars)->unk_40);
    else if(!((ProjectileThrowerVars *)vars)->unk_54 && stub_empty_6(-1)) {
        qzero_nc(&aim);
        ((ProjectileThrowerVars *)vars)->child=thrown_item_spawn(moby,((ProjectileThrowerVars *)vars)->unk_40,&aim);
    }
}
