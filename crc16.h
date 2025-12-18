

#ifndef CRC16_H
#define CRC16_H

#include <stdint.h>
#include <stddef.h> 


#define CRC16_POLYNOMIAL 0x1021
#define CRC16_INIT_VALUE 0xFFFF


uint16_t calculate_crc16(const char *data, size_t len);

#endif