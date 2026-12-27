#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

extern u8 g_hero_joint_eases_l24[];


typedef struct {
    /* 0x00 */ u8 pad_00[0xA2];
    /* 0xA2 */ s16 unk_A2;
    /* 0xA4 */ u8 pad_A4[0x8];
    /* 0xAC */ f32 unk_AC;
} AttachmentResetAllP;

/* Detaches every active attachment record from its owner and resets its blend and rotation values. */
void attachment_reset_all(void) {
 u8 *records=g_hero_joint_eases_l24;
 u8 *rotPtr=records+0x40;
 u8 *posVelPtr=records+0x90;
 u8 *rotVelPtr=records+0x60;
 u8 *p=records;
 u8 *endPtr=p+0x1bc0;
 do {
  if(p[1]!=0) {
   void *owner=attachment_get_owner_by_kind(((AttachmentResetAllP *)p)->unk_A2);
   if(owner!=0) moby_detach_manipulator(owner,p);
  }
  vec_clear_128(rotPtr);rotPtr+=0xb0;
  vec_clear_128(rotVelPtr);rotVelPtr+=0xb0;
  vec_clear_128(posVelPtr);posVelPtr+=0xb0;
  ((AttachmentResetAllP *)p)->unk_AC=1.0f;
  p+=0xb0;
 } while((s32)rotPtr<(s32)endPtr);
}
