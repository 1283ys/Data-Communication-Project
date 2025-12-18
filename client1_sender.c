

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h> 
#include <ws2tcpip.h> 
#include <locale.h>   
#include "crc16.h"


#pragma comment(lib, "ws2_32.lib")

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 12345
#define MAX_DATA_SIZE 100
#define PACKET_BUFFER_SIZE 256

void send_data() {
    SOCKET sock;
    struct sockaddr_in serv_addr;
    char data_to_send[MAX_DATA_SIZE];
    char packet[PACKET_BUFFER_SIZE];
    uint16_t crc_value;
    char crc_hex[5];

   
    printf("Enter the text to send (max %d characters): ", MAX_DATA_SIZE - 1);
    if (fgets(data_to_send, MAX_DATA_SIZE, stdin) == NULL) return;
    data_to_send[strcspn(data_to_send, "\n")] = 0; 

  
    crc_value = calculate_crc16(data_to_send, strlen(data_to_send));
    snprintf(crc_hex, 5, "%04X", crc_value);

 
    snprintf(packet, PACKET_BUFFER_SIZE, "%s|CRC16|%s", data_to_send, crc_hex);

    printf("\n--- Client 1 (Sender) ---\n");
    printf("Calculated CRC: %s\n", crc_hex);
    printf("Sent Packet: %s\n", packet);

    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        printf("Socket creation failed. Error Code: %d\n", WSAGetLastError());
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);

 
    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        printf("Invalid address / Address translation failed\n");
        closesocket(sock);
        return;
    }

   
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR) {
        printf("Connection failed (Server might be offline). Error Code: %d\n", WSAGetLastError());
        closesocket(sock);
        return;
    }

    send(sock, packet, strlen(packet), 0);
    printf("Data successfully sent to server.\n");

    
    closesocket(sock);
}

int main() {
    WSADATA wsa;
    
    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("ERROR: WSAStartup failed. Error Code: %d\n", WSAGetLastError());
        return 1;
    }
    

    setlocale(LC_ALL, ""); 
    
    send_data();
    
   
    WSACleanup();
    return 0;
}