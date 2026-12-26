#include "common.h"
#include "structs/pad.h"

extern PadState g_pad_device_state;
extern int g_pad_port_request_block[2] __attribute__((sda));

extern int sceDbcInit(void *);
extern int pad_init_socket_table(int);
extern int scePad2CreateSocket(void *, char *);

/* Sets up both controller ports at start-up. */
void pad_init_ports(void *padInfo)
{
    int *requestBlock = g_pad_port_request_block;
    int portMode = 2;

    sceDbcInit(padInfo);
    pad_init_socket_table(0);
    g_pad_port_request_block[0] = portMode;
    g_pad_port_request_block[1] = 0;
    g_pad_state.socket = scePad2CreateSocket(requestBlock, &g_pad_state);
    g_pad_state.profile_state = 0;
    g_pad_state.device_state = 0;
    g_pad_port_request_block[0] = portMode;
    g_pad_port_request_block[1] = 1;
    g_pad_device_state.socket = scePad2CreateSocket(requestBlock, (char *)&g_pad_device_state);
    g_pad_device_state.profile_state = 0;
    g_pad_device_state.device_state = 0;
}
