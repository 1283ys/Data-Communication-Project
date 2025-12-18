

#include "crc16.h"


uint16_t calculate_crc16(const char *data, size_t len) {
    uint16_t crc = CRC16_INIT_VALUE;
    
    for (size_t i = 0; i < len; i++) {
        
        crc ^= (uint16_t)(data[i] << 8); 

        
        for (int j = 0; j < 8; j++) {
          
            if (crc & 0x8000) { 
                
                crc = (crc << 1) ^ CRC16_POLYNOMIAL;
            } else {
                
                crc <<= 1;
            }
        }
    }
    return crc;
}