#include "common.h"
#include "structs/memcard.h"


typedef struct {
    u8 prefix[0x30];
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3c;
    s32 field40;
    s32 field44;
} BarlowUtilityQueueView;

extern s32 g_game_l04_mode __attribute__((sda));
extern s32 req_pop_queue(BarlowUtilityQueueView *, s32 *, s32 *);
extern s32 request_begin_slot(s32, s32, u32, u32, u8 *);
extern void level_init_owner_object(BarlowUtilityQueueView *);

/* launches one queued request using mode-dependent word arguments and resets the queue after a negative submission status */
s32 req_launch_queued(BarlowUtilityQueueView *queue) {
    if (queue->field38 != 0) {
        s32 request[2];
        s32 status;
        s32 mode;
        queue->field3c = 0;
        queue->field44 = 1;
        request[0] = 0;
        request[1] = 0;
        req_pop_queue(queue, request, &request[1]);
        status = 0;
        mode = 1;
        if ((u32)(g_game_l04_mode - 1) < 2) mode = 2;
        queue->field40 = mode;
        if (request[1] == 0)
            status = request_begin_slot(1, mode, 0, request[0], 0);
        else if (request[1] == 1)
            status = request_begin_slot(2, mode, request[0], 0, 0);
        if (status < 0) level_init_owner_object(queue);
        return status == 0;
    }
    return 0;
}


extern MemoryCardState g_memcard_state;
extern s32 g_frontend_done_flag __attribute__((sda));
extern s32 g_small_data_value __attribute__((sda));
extern s32 g_save_menu_flags;
extern s32 g_pending_level_id;
extern void flag_clear_word(void);
extern int MemcardSave(s32, s32);

/* Stores a new value in the small data words and, when asked, resets the related state. */
void data_set_small_value_and_refresh(int newValue, int refresh)
{
    g_frontend_done_flag = 1;
    g_small_data_value = newValue;
    if (newValue == -1) {
        if (g_memcard_state.save_requests != 0) {
            g_memcard_state.save_requests = 0;
        }
        if (g_memcard_state.card[0].save_index >= 0) {
            g_memcard_state.card[0].save_index = (short)newValue;
        }
        g_save_menu_flags &= ~0x200;
    }
    if (refresh != 0) {
        flag_clear_word();
        MemcardSave(0, g_pending_level_id);
    }
}