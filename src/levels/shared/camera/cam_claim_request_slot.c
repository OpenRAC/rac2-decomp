#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"

typedef struct Keyed {
    unsigned char unknown_00[28];
    char *owner_1c;
} Keyed;

extern char *g_follow_camera_object;

extern Keyed *g_camera_def_table;

/* Tries to claim the camera request slot. A new request wins if the current owner has a lower priority; returns -1 if the camera is not in the normal mode. */
int cam_claim_request_slot(char *request)
{
    Camera *camera = g_follow_camera_object;
    FollowCameraState *state;
    char *current;

    if (camera->id != 0) {
        return -1;
    }
    state = camera->state_buf;
    current = (char *)state->control.volume;
    if (current == 0) {
        *(char * *)&state->control.volume = request;
        return 1;
    }
    if (current == request) {
        return 1;
    }
    if (*(unsigned char *)(g_camera_def_table[*(short *)(current + 132)].owner_1c + 28) <
        *(unsigned char *)(g_camera_def_table[*(short *)(request + 132)].owner_1c + 28)) {
        *(char * *)&state->control.volume = request;
        return 1;
    }
    return 0;
}
