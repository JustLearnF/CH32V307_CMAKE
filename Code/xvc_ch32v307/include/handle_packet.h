#ifndef _HANDLE_PACKET_H_
#define _HANDLE_PACKET_H_
#include <stdio.h>

#define OPERATION_BIT 0xC0
#define OPERATION_BYTE 0xC1

void handle_packet(uint8_t command[], uint32_t count);
#endif