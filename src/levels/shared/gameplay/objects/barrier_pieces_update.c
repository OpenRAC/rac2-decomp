#include "include_asm.h"
#include "common.h"

/* The list counts and heads are ordinary externs: they take $gp in a single-word load
 * and lui/lw elsewhere. The first scan's end is recomputed but the second scan keeps
 * `end` and `active` in locals, which keeps them out of the outer loop's invariants. */
#define I(p,o) (*(int *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define U(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define F(p,o) (*(float *)((u8 *)(p)+(o)))
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
extern int g_barrier_tie_group_count; /* 1a9018: list count */
extern u16 **g_barrier_tie_group_table; /* 1a9014 */
extern int g_barrier_shrub_group_count; /* 1a9020 */
extern u16 **g_barrier_shrub_group_table; /* 1a901c */
extern u8 *g_barrier_tie_matrix_table; /* 1b279c */
extern u8 *g_barrier_tie_table; /* 1b2794 */
extern u8 *g_barrier_shrub_table; /* 1b2678 */
extern s16 g_barrier_tie_class_ids[]; /* 2277c0 */
extern u8 *g_barrier_tie_records MACRO_ADDR; /* gp+37a4 */
extern int g_barrier_seen_class_count __attribute__((sda)); /* gp+1a08 */
extern int g_barrier_seen_classes[]; /* 2557d0 */
extern u8 ref_L22_003F45D8_11[] __attribute__((sda)); /* 1b1d90 */
extern u8 *g_barrier_moby_array_base; /* 1b211c */
extern int g_current_map_index;
extern float vec_distance_xy(void *,void *), fast_vec_dist(void *,void *);
extern int FloatToInt(float), math_fast_float_d(void *);
extern u8 *CreateMoby(int), *part_find_owned_effect_slot(void *,int,int);
extern void moby_mark_spawned(void *),euler_rotation_basis(void *,void *);
extern void vec_add_transformed_point(void *,void *,float,float,float);
extern void FastVecScale(void *,void *,float),func_002A0F48(void *);
extern void BuildObjectAttachmentTransforms(void *,void *,int,int,int,int,int,int);
extern void moby_init_child_from_parent(void *,void *);
extern float ApproachValue(float *,float,float);
extern void sway_start(void *),sway_update_decaying(void *),moby_toggle_linked_by_distance(void *);
extern void multiply_matrix3x3(void *,void *,void *),moby_update_attached_transforms(void *,void *);
extern void part_spray_height(void *), part_emit_column(void *,int);
extern int snd_start_in_slot(int,int,int);
extern void SpawnRandomKindAt(void *,int),ref_L22_003F45D8_13(void *,int);

typedef unsigned int Qword __attribute__((mode(TI)));
typedef struct {
    Qword basis;
    int group;
    s16 count, second_group;
    u8 *children[14];
    u8 *converted[14];
} ControllerPrefix;
/* Per-frame update for moby class 3389: finds the nearby group of level pieces, spawns layered copies of it, swaps pieces for solid objects when they are hit, and cleans up at the end. */
void barrier_pieces_update(u8 *obj) {
    u8 *ctl=P(obj,0x68);
    float matrix[12] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    switch(B(obj,0x20)) {
        case 0:
        {
            int i,known,layer,nearest,kind;
            u16 *list;
            float best,max,d,scale,offset;
            u8 *created;
            nearest=-1;
            best=9999.0f;
            max=0.0f;
            kind=-1;
            for(i=0;i<g_barrier_tie_group_count;i++) {
                for(list=g_barrier_tie_group_table[i]; list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[i]); list++) {
                    int index,type;
                    u8 *entity,*inst;
                    index=*list&0x7fff;
                    entity=g_barrier_tie_matrix_table+index*64;
                    if(!entity) break;
                    inst=g_barrier_tie_records+index*32;
                    type=g_barrier_tie_class_ids[B(inst,0x1d)];
                    d=vec_distance_xy(entity+0x30,obj+0x10);
                    if(d<best) {
                        kind=type;
                        best=d;
                        nearest=i;
                    }
                }
            }
            if(nearest==-1 || best>2.0f) {
                moby_mark_spawned(obj);
                return;
            }
            I(ctl,0x10)=nearest;
            I(ctl,0xa4)=kind;
            euler_rotation_basis(obj+0xc0,obj+0xf0);
            {
                u16 group=U(ctl,0x10);
                int count=g_barrier_shrub_group_count;
                H(ctl,0x16)=group;
                if((s16)group>=count) H(ctl,0x16)=-1;
            }
            for(known=0;known<g_barrier_seen_class_count;known++) if(g_barrier_seen_classes[known]==kind) break;
            if(known==g_barrier_seen_class_count) {
                g_barrier_seen_class_count=known+1;
                g_barrier_seen_classes[known]=kind;
            }
            for(list=g_barrier_tie_group_table[I(ctl,0x10)];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[I(ctl,0x10)]);list++) {
                int index,type;
                u8 *entity,*inst;
                index=*list&0x7fff;
                entity=g_barrier_tie_matrix_table+index*64;
                if(!entity) break;
                inst=g_barrier_tie_records+index*32;
                type=g_barrier_tie_class_ids[B(inst,0x1d)];
                if(type!=0xca4 && type!=0xca5 && type!=0xca7) {
                    d=fast_vec_dist(entity+0x30,ref_L22_003F45D8_11);
                    if(max<d) max=d;
                }
            }
            H(ctl,0x14)=FloatToInt((max-fast_vec_dist(obj+0x10,ref_L22_003F45D8_11)+4.5f)*0.25f);
            F(ctl,0xa0)=H(ctl,0x14)*4.0f;
            qcopy_nc(ctl,obj+0xe0);
            scale=1.0f;
            offset=0.0f;
            for(layer=0;layer<H(ctl,0x14);layer++) {
                if(kind==0xc4c) created=CreateMoby(0xdcb);
                else created=CreateMoby(0xdcc);
                if(created) {
                    qcopy(created+0x10,obj+0x10);
                    qcopy(created+0xf0,obj+0xf0);
                    *(Qword *)(created+0xc0)=*(Qword *)(obj+0xc0);
                    *(Qword *)(created+0xd0)=*(Qword *)(obj+0xd0);
                    *(Qword *)(created+0xe0)=*(Qword *)(obj+0xe0);
                    vec_add_transformed_point(obj,created+0x10,0.0f,0.0f,offset);
                    offset+=4.0f;
                    FastVecScale(created+0xc0,created+0xc0,scale);
                    FastVecScale(created+0xd0,created+0xd0,scale);
                    U(created,0x34)|=0x4100;
                    func_002A0F48(created);
                    P(ctl,0x18+layer*4)=created;
                }
                scale*=1.08f;
            }
            BuildObjectAttachmentTransforms(obj,ctl+0xd0,90,-1,I(ctl,0x10),H(ctl,0x16),7,0);
            B(ctl,0x11d)=1;
            F(ctl,0xac)=50.0f;
            B(obj,0x30)=255;
            B(obj,0x20)=1;
            break;
        }
        case 1:
        {
            int j,i,index,type,second,first,active;
            u16 *list;
            u8 *entity,*inst,*created,*hit,*scan,*rec,*found,*end;
            hit=0;
            for(i=0;i<H(ctl,0x14);i++) {
                if(!((ControllerPrefix *)ctl)->children[i]) continue;
                found=part_find_owned_effect_slot(((ControllerPrefix *)ctl)->children[i],0x80000,0);
                if(!found) continue;
                hit=found;
                if(I(ctl,0xa8) || !(F(hit,0x2c)<F(ctl,0xac))) continue;
                for(list=g_barrier_tie_group_table[I(ctl,0x10)];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[I(ctl,0x10)]);list++) {
                    index=*list&0x7fff;
                    entity=g_barrier_tie_matrix_table+index*64;
                    if(!entity) break;
                    inst=g_barrier_tie_records+index*32;
                    type=g_barrier_tie_class_ids[B(inst,0x1d)];
                    if(type!=0xc4a && type!=0xc4c && type!=0xc4f && type!=0xc50 && type!=0xf5f && type!=0xc55) continue;
                    if(fast_vec_dist(entity+0x30,((ControllerPrefix *)ctl)->children[i]+0x10)>2.0f) continue;
                    first=0xdc2;
                    second=0xdc3;
                    switch(type) {
                        case 0xc4c:
                        first=0xdc4;
                        second=0xdc5;
                        break;
                        case 0xc4f:
                        first=0xdc6;
                        second=0xdc7;
                        break;
                        case 0xc50:
                        second=first=0xdc8;
                        break;
                        case 0xc51:
                        second=first=0xdc9;
                        break;
                        case 0xc55:
                        second=first=0xdca;
                        break;
                        case 0xf5f:
                        second=first=0x1217;
                        break;
                        case 0xf61:
                        second=first=0x1218;
                        break;
                        case 0xf83:
                        second=first=0x1219;
                        break;
                        case 0xf84:
                        second=first=0x121a;
                        break;
                        case 0xf8a:
                        second=first=0x121b;
                        break;
                        case 0xf8b:
                        second=first=0x121c;
                        break;
                        case 0xf9a:
                        second=first=0x121d;
                        break;
                        case 0xf9b:
                        second=first=0x121e;
                        break;
                        case 0xfff:
                        second=first=0x121f;
                        break;
                        case 0x1000:
                        second=first=0x1220;
                        break;
                        case 0xffd:
                        second=first=0x1221;
                        break;
                        case 0xffe:
                        second=first=0x1222;
                        break;
                        case 0xf8d:
                        second=first=0x1223;
                        break;
                    }
                    created=0;
                    if(((ControllerPrefix *)ctl)->converted[i]) {
                        if(H(((ControllerPrefix *)ctl)->converted[i],0xaa)!=second) {
                            created=CreateMoby(second);
                            if(!created) break;
                            moby_mark_spawned(((ControllerPrefix *)ctl)->converted[i]);
                            rec=ctl;
                            do {
                                if(!B(rec,0x11c) && ((ControllerPrefix *)ctl)->converted[i]==g_barrier_moby_array_base+H(rec,0x118)*256) H(rec,0x118)=(created-g_barrier_moby_array_base)>>8;
                                rec+=0x50;
                            } while((int)rec<(int)(ctl+0x1c20));
                            ((ControllerPrefix *)ctl)->converted[i]=created;
                        }
                    } else created=CreateMoby(first);
                    if(created) {
                        end=ctl+0x1c20;
                        active=1;
                        for(scan=ctl;(int)scan<(int)end;scan+=0x50) {
                            if(B(scan,0x11c)==active && H(scan,0x118)==index) {
                                B(scan,0x11c)=0;
                                H(scan,0x118)=(created-g_barrier_moby_array_base)>>8;
                                break;
                            }
                        }
                        moby_init_child_from_parent(created,((ControllerPrefix *)ctl)->children[i]);
                        ((ControllerPrefix *)ctl)->converted[i]=created;
                        *(Qword *)(created+0xc0)=*(Qword *)(entity);
                        *(Qword *)(created+0xd0)=*(Qword *)(entity+0x10);
                        *(Qword *)(created+0xe0)=*(Qword *)(entity+0x20);
                        U(created,0x34)|=0x100;
                        B(inst,0x1e)|=4;
                    }
                    break;
                }
            }
            if(math_fast_float_d(ctl+0xa8) && hit) {
                ApproachValue((float *)(ctl+0xac),0.0f,F(hit,0x2c));
                if(F(ctl,0xac)==0.0f) {
                    B(obj,0x20)=2;
                    break;
                }
                sway_start(obj);
                I(ctl,0xa8)=40;
            }
            for(j=0;j<H(ctl,0x14);j++) B(((ControllerPrefix *)ctl)->children[j],0xa8)=255;
            sway_update_decaying(obj);
            if(I(ctl,0xc8)) {
                qzero_nc(rotation);
                rotation[2]=0.008726648055016995f;
                euler_rotation_basis(matrix,rotation);
                multiply_matrix3x3(obj+0xc0,obj+0xc0,matrix);
            }
            moby_toggle_linked_by_distance(obj);
            if(F(ctl,0xbc)!=0.0f || I(ctl,0xc8)) moby_update_attached_transforms(obj,ctl+0xd0);
            break;
        }
        case 2:
        {
            int i,j;
            u16 *list;
            u8 *inst;
            snd_start_in_slot(16,0,0);
            part_spray_height(obj);
            part_emit_column(obj,1);
            if(g_current_map_index==22) SpawnRandomKindAt(obj+0x10,0);
            else if(g_current_map_index==23) ref_L22_003F45D8_13(obj+0x10,0);
            for(i=0;i<H(ctl,0x14);i++) if(((ControllerPrefix *)ctl)->children[i]) moby_mark_spawned(((ControllerPrefix *)ctl)->children[i]);
            for(j=0;j<H(ctl,0x14);j++) if(((ControllerPrefix *)ctl)->converted[j]) moby_mark_spawned(((ControllerPrefix *)ctl)->converted[j]);
            if(I(ctl,0x10)>=0) {
                for(list=g_barrier_tie_group_table[I(ctl,0x10)];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[I(ctl,0x10)]);list++) {
                    inst=g_barrier_tie_table+(*list&0x7fff)*32;
                    if(!inst)break;
                    B(inst,0x1e)|=4;
                }
            }
            if(H(ctl,0x16)>=0) {
                for(list=g_barrier_shrub_group_table[H(ctl,0x16)];list && ((s16)list[-1]>=0 || list==g_barrier_shrub_group_table[H(ctl,0x16)]);list++) {
                    inst=g_barrier_shrub_table+(*list&0x7fff)*32;
                    if(!inst)break;
                    B(inst,0x16)|=1;
                }
            }
            B(obj,0x20)=3;
            break;
        }
    }
}
