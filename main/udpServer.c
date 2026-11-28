/*
 * udpServer.cpp
 *
 *  Created on: May 2, 2022
 *      Author: dig
 */

// Server side implementation of UDP client-server model
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "udpServer.h"

#define TAG "UDPserver"

uint8_t udpReceiveBuf1[UDPBUFSIZE];
uint8_t udpReceiveBuf2[UDPBUFSIZE];

QueueHandle_t udpMssgBox;


void udpServerTask(void *pvParameters) {
	udpTaskParams_t udpTaskParams = *(udpTaskParams_t *)pvParameters;
	int sockfd;
	bool err = false;
	struct sockaddr_in servaddr, cliaddr;
	int len, n;
	int bufIdx = 0;
	udpMssgBox = xQueueCreate(2, sizeof(uint8_t *));
	udpMssg_t udpMssg;

	memset(&servaddr, 0, sizeof(servaddr));
	memset(&cliaddr, 0, sizeof(cliaddr));

	// Filling server information
	servaddr.sin_family = AF_INET; // IPv4
	servaddr.sin_addr.s_addr = INADDR_ANY;
	servaddr.sin_port = htons(udpTaskParams.port);
	len = sizeof(cliaddr);

	ESP_LOGI(TAG, "1: %ld 2:%ld ", udpReceiveBuf1, udpReceiveBuf2);

	
	while (1) {
		if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
			ESP_LOGE(TAG, "socket creation failed");
			err = true;
		} else {
			n = 0;
			// Bind the socket with the server address
			if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
				ESP_LOGE(TAG, "bind failed");
				err = true;
				closesocket(sockfd);
			} else {
				if (bufIdx == 0) {
				 	n = recvfrom(sockfd, udpReceiveBuf1, UDPBUFSIZE, MSG_WAITALL, (struct sockaddr *)&cliaddr, (socklen_t *)&len);
					udpMssg.pBuf = udpReceiveBuf1;

				} else {
				 	n = recvfrom(sockfd, udpReceiveBuf2, UDPBUFSIZE, MSG_WAITALL, (struct sockaddr *)&cliaddr, (socklen_t *)&len);
				 	udpMssg.pBuf = udpReceiveBuf2;
				}
				if (n > 0) {
					if (bufIdx > 0)
						bufIdx = 0;
					else
						bufIdx = 1;

					if (!xQueueSend(udpMssgBox, &udpMssg, 0))
						err = true;
				}

			//	ESP_LOGI(TAG, "received %d bytes", n);
				if (err)
					ESP_LOGE(TAG, "udpMssgBox full");
				err = false;
			}
			closesocket(sockfd);
			vTaskDelay(  pdMS_TO_TICKS(1000));
		}
	}
	if (err) {
		vTaskDelay(100);
		err = false;
	}
}
