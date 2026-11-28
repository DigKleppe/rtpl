
void udpServerTask (void *pvParameters);


typedef struct {
    int port;
} udpTaskParams_t;

typedef struct {
    uint8_t * pBuf;
} udpMssg_t;


#include "build_config.h"

#define UDPBUFSIZE CONFIG_PCM_CHUNK_SIZE + 12   // 12 = rtp header#include "sdkconfig.h"

extern QueueHandle_t udpMssgBox;
extern udpMssg_t udpMssg;
extern uint8_t udpReceiveBuf1[UDPBUFSIZE];
extern uint8_t udpReceiveBuf2[UDPBUFSIZE];

