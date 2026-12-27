#include "common.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/help_message_id_tables.h"

typedef struct { int id; int value; } MappingEntry;

typedef struct { int v[12]; } Blob;

extern MappingEntry g_vendor_items_by_level[];

extern Blob g_items_not_in_quick_select;

extern void *memset(u8 *, s32, s32);

extern void req_reset_queue(unsigned char *);

typedef struct {
    int word00;
    unsigned char byte04;
    unsigned char pad05[7];
    int word0C;
    unsigned char pad10[0x3A];
    short child;
    short parent;
    unsigned char pad4E[0x32];
    int word80;
    unsigned char pad84[4];
    unsigned short half88;
    unsigned char pad8A[8];
    unsigned short half92;
    unsigned char pad94[0x4C];
} __attribute__((aligned(16))) ClassRecord;

/* a pending table row: five halfwords, the value compared at +6 */
typedef struct {
    short id;
    short pad0;
    short pad1;
    short value;
    short pad2;
} PendingEntry;

extern int g_quick_select_items[] __attribute__((section(".sdata")));

extern PendingEntry g_help_pending_entries[];

extern int item_is_on_menu_page(int);

/* Find a mapped record by its unsigned halfword class and return its opaque word. */

/* req_reset_queue : clears three fields, initializes a block, then sets two flags */

/* 48-byte `ldl/ldr` → `sdl/sdr` stack copy of an absolute global, then a */
/* Returns 1 for the items that never go into the quick select, otherwise 0. */
int item_never_in_quick_select(int item)
{
    Blob table;
    int i;
    table = g_items_not_in_quick_select;
    for (i = 0; table.v[i]; i++)
        if (item == table.v[i])
            return 1;
    return 0;
}

/* Puts a new item into a free place of the quick select, unless it is there already or never goes there. */
void quick_select_add_item(int item)
{
    ClassRecord *record;
    short *idPtr;
    int i;

    if (item_is_on_menu_page(item) == 0)
        return;
    if (g_help_pending_entries[0].value != -1) {
        idPtr = &g_help_pending_entries[0].value;
        do {
            if (item == *idPtr)
                return;
            idPtr += 5;
        } while (*idPtr != -1);
    }
    record = (ClassRecord *)&g_weapon_table[g_item_slot_to_record[item]].is_weapon;
    if (record->word0C != 0)
        return;
    if (item_never_in_quick_select(item) != 0)
        return;
    for (i = 0; i < 8; i++) {
        if (g_quick_select_items[i] == 0 || g_quick_select_items[i] == item)
            break;
    }
    if (i < 8)
        g_quick_select_items[i] = item;
}

/* search56 byte-mapped E0 records by U16class3C, return opaque32 marker0 elsezero */
/* Looks through the 56 help records for one with the given class code and returns its first word, or 0. */
unsigned int icon_is_of_weapon(unsigned int key)
{
    int i;
    for (i = 0; i < 56; i++) {
        WeaponRow *record = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[i]].is_weapon;
        if (record->icon == key)
            return record->is_weapon;
    }
    return 0;
}

extern HelpMessageIdTables g_help_message_id_tables;

extern unsigned short g_help_message_flag;

/* Pick the action of the mapped class of PARAM, then hand it to the game. */
void item_show_message(int item)
{
    HelpMessageIdTables table;
    int messageId;
    int i;

    if (item == ITEM_WRENCH) {
        subtitle_request_voice_line(0x9F8, 0x4F);
    } else if (item == ITEM_MINIROCKET_TUBE) {
        subtitle_request_voice_line(0x9F7, 0x4E);
    } else if (g_help_message_flag == 0) {
        subtitle_request_voice_line(0x9AA, 1);
    }

    messageId = -1;
    table = g_help_message_id_tables;
    {
        WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]].is_weapon;
        int *actionList = 0;
        if (entry->level < 6) {
            actionList = (int *)table.lists[((u8 *)entry)[4]];
        }
        if (actionList) {
            for (i = 0; actionList[i] != -1; i += 2) {
                if (actionList[i] == item) { messageId = actionList[i + 1]; break; }
            }
        }
    }
    if (item == ITEM_WRENCH) {
        u8 *levelEntry = (unsigned char *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_WRENCH]].is_weapon;
        int level = levelEntry[4];
        if (level >= 2) messageId = 0x1296;
        if (level >= 3) messageId = 0x1297;
        if (level >= 4) messageId = 0x1296;
        if (level >= 5) messageId = 0x1297;
    }
    if (messageId >= 0)
        msg_box_show_short_text_id(messageId, -1);
    else
        msg_box_show_short_text_id(0, -1);
}

extern int is_challenge_mode(void);

/* True when the id is in the mapping table and its value is at or past the
   table's bound while still inside the small id range. */
int item_is_sold_on_level(int id, int value)
{
    int i;

    if (id == 9 && is_challenge_mode() != 0)
        return 1;
    for (i = 0; g_vendor_items_by_level[i].id != -2; i++) {
        if (id == g_vendor_items_by_level[i].id && value >= g_vendor_items_by_level[i].value && value < 0x15)
            return 1;
    }
    return 0;
}

/* Returns 1 when the id is in the mapping table. */
int item_is_sold(int id) {
    int i;
    for (i = 0; g_vendor_items_by_level[i].id != -2; i++)
        if (id == g_vendor_items_by_level[i].id) return 1;
    return 0;
}

/* Walks to the root of the chain index is in, then depth links down it, and
   copies that entry to dst when its kind byte equals depth.  Returns 1 when
   copied. */
int weapon_copy_row_of_level(ClassRecord *dst, int index, int depth)
{
    int ret = 0;
    int i;
    int n;

    if (depth < 0xFF) {
        i = index;
        while (g_weapon_table[i].prev_row != 0)
            i = g_weapon_table[i].prev_row;
        for (n = 0; n < depth && g_weapon_table[i].next_row != 0; n++)
            i = g_weapon_table[i].next_row;
        if (g_weapon_table[i].level == depth) {
            ret = 1;
            *dst = *(ClassRecord *)&g_weapon_table[i].is_weapon;
        }
    }
    return ret;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} ReqQueue;

/* Resets a request queue: empties it and fills its slots with the "none" value. */
void req_reset_queue(u8 *queue) {
    ((ReqQueue *)queue)->unk_30 = 0;
    ((ReqQueue *)queue)->unk_34 = 0;
    ((ReqQueue *)queue)->unk_38 = 0;
    memset(queue + 8, 0xcd, 0x28);
    ((ReqQueue *)queue)->unk_44 = 0;
    ((ReqQueue *)queue)->unk_40 = 1;
}

/* Takes the oldest request out of the queue and gives back its value and flag. Returns 0 if the queue is empty. */
s32 req_pop_queue(ReqQueue *queue,s32 *outValue,s32 *outFlag) {
 s32 *values,*flags; s32 idx;
 if(queue->unk_38==0) return 0;
 if(--queue->unk_38==0) queue->unk_44=0;
 values=(s32 *)((u8 *)queue+8); flags=(s32 *)((u8 *)queue+12);
 *outValue=*(s32 *)((u32)values+(queue->unk_34<<3));
 *outFlag=*(s32 *)((u32)flags+(queue->unk_34<<3));
 values=(s32 *)((u32)values+(queue->unk_34<<3)); *values=-1;
 flags=(s32 *)((u32)flags+(queue->unk_34<<3)); *flags=-1;
 idx=queue->unk_34+1;
 if(idx==5) idx=0;
 queue->unk_34=idx;
 return 1;
}

/* Adds a request to the end of the queue. Returns 0 if the queue is full or locked. */
s32 req_push_queue(ReqQueue *queue,s32 value) {
 s32 next;
 if(queue->unk_38==5 || queue->unk_44!=0) return 0;
 *(s32 *)((u32)queue+(queue->unk_30<<3)+8)=value;
 *(u32 *)((u32)queue+(queue->unk_30<<3)+12)=(u32)(value-0x20)<0x91;
 next=queue->unk_30+1;
 if(next==5) next=0;
 queue->unk_38=queue->unk_38+1;
 queue->unk_30=next;
 return 1;
}
