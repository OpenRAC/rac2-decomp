#include "common.h"

#include "structs/pad.h"
#include "game/gameplay.h"
extern int scePad2GetState(int socket);
extern int pad_read_button_mask(int socket, void *profile);
extern int pad_send_command(int socket, void *profile);
extern int pad_read_record(int socket, void *data);
extern int sceVibSetActParam(int socket, int profile_size, void *profile, int data_size, void *data);
extern void pad_decode_reading_pal(void *pad, void *data, int size);
extern int g_pad_device_idle_flag;

/* Polls one controller: reads its state, identifies the device and its vibration support, sends vibration and decodes the button reading (PAL). */
void poll_pad_device_state_pal(void *controller)
{
    PadState *pad = controller;
    unsigned char data[64];
    short motors;
    int status, size, i;

    pad->held = 0;
    pad->prev_held = pad->last_held;
    pad->prev_raw_held = pad->raw_held;
    pad->raw_held = 0;
    status = scePad2GetState(pad->socket);
    pad->device_state = status;
    if (status == 1) {
        switch (pad->profile_state) {
        case 0: {
            int size;

            size = pad_read_button_mask(pad->socket, data);
            if (*(unsigned int *)data == 0xFFFFFFFF)
                pad->model = PAD_DUALSHOCK2;
            else
                pad->model = 0;
            if (size < 5) {
                for (i = 0; i < size; i++)
                    pad->profile[i] = data[i];
                pad->profile_state = 1;
            } else {
                pad->profile_state = 2;
                size = 0;
            }
            for (i = size; i < 4; i++)
                pad->profile[i] = data[i];
            size = pad_send_command(pad->socket, data);
            if (size < 5) {
                for (i = 0; i < size; i++)
                    pad->act[i] = data[i];
            } else {
                size = 0;
            }
            for (i = size; i < 4; i++)
                pad->act[i] = data[i];
            ClearPadInput(pad);
            break;
        }
        case 1:
            size = pad_read_record(pad->socket, data);
            motors = 0;
            if (pad->act[0] & 2)
                motors = pad->large_motor;
            if (pad->act[0] & 1) {
                short shifted = motors << 1;

                motors = shifted | (pad->small_motor & 1);
            }
            sceVibSetActParam(pad->socket, 1, pad->act, 2, &motors);
            pad_decode_reading_pal(pad, data, size);
            break;
        case 2:
            ClearPadInput(pad);
            break;
        }
    } else {
        ClearPadInput(pad);
        pad->profile_state = 0;
    }
    pad->small_motor = 0;
    pad->large_motor = 0;
    g_pad_device_idle_flag = g_pad_state.device_state == 0;
}
