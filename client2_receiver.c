

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h> 
#include <ws2tcpip.h> 
#include <stdint.h>
#include <locale.h>   
#include "crc16.h"


#pragma comment(lib, "ws2_32.lib")

#define RECEIVER_PORT 12346
#define BUFFER_SIZE 256
#define MAX_DATA_LEN 100

void start_receiver() {
    SOCKET listenfd, connfd;
    struct sockaddr_in servaddr;
    char buffer[BUFFER_SIZE];

    // Create Socket
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == INVALID_SOCKET) { 
        printf("Listen socket creation failed. Error Code: %d\n", WSAGetLastError());
        WSACleanup();
        return;
    }

    
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(RECEIVER_PORT);

    if (bind(listenfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) == SOCKET_ERROR) {
        printf("Bind failed. Error Code: %d\n", WSAGetLastError());
        closesocket(listenfd);
        WSACleanup();
        return;
    }

   
    listen(listenfd, 10);
    printf("Client 2 (Receiver) is listening on port %d (waiting for Server)...\n", RECEIVER_PORT);

    while (1) {
        
        connfd = accept(listenfd, (struct sockaddr *)NULL, NULL);
        if (connfd == INVALID_SOCKET) continue;

        memset(buffer, 0, BUFFER_SIZE);
        ssize_t n = recv(connfd, buffer, BUFFER_SIZE - 1, 0);
        if (n <= 0) { closesocket(connfd); continue; }
        
        printf("\n--- Client 2 (Receiver + Controller) ---\n");
        
        
        char *token;
        char temp_buffer[BUFFER_SIZE];
        strcpy(temp_buffer, buffer);

        
        token = strtok(temp_buffer, "|"); char received_data[MAX_DATA_LEN]; if (token) strcpy(received_data, token);
        token = strtok(NULL, "|"); char method[10]; if (token) strcpy(method, token);
        token = strtok(NULL, "|"); char sent_crc_hex[5]; if (token) strcpy(sent_crc_hex, token);
        
        
        uint16_t sent_crc_value;
        sscanf(sent_crc_hex, "%hx", &sent_crc_value);

        uint16_t computed_crc_value = calculate_crc16(received_data, (size_t)strlen(received_data));
        char computed_crc_hex[5];
        snprintf(computed_crc_hex, 5, "%04X", computed_crc_value);
        
       
        int is_corrupted = (sent_crc_value != computed_crc_value);

       
        printf("Received Data         : %s\n", received_data);
        printf("Method                : %s\n", method);
        printf("Original Sent CRC     : %s\n", sent_crc_hex);
        printf("Computed New CRC      : %s\n", computed_crc_hex);

        if (is_corrupted) {
            printf("Status                : **DATA CORRUPTED**\n");
        } else {
            printf("Status                : **DATA CORRECT**\n");
        }

        closesocket(connfd);
    }
}

int main() {
    WSADATA wsa;
    
    
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("ERROR: WSAStartup failed. Error Code: %d\n", WSAGetLastError());
        return 1;
    }
    
    
    setlocale(LC_ALL, ""); 
    
    start_receiver();
    
   
    WSACleanup();
    return 0;
}