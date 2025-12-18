

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h> 
#include <ws2tcpip.h> 
#include <time.h>
#include <locale.h>   
#pragma comment(lib, "ws2_32.lib")

#define SERVER_PORT 12345
#define CLIENT2_IP "127.0.0.1"
#define CLIENT2_PORT 12346
#define BUFFER_SIZE 256
#define MAX_DATA_LEN 100


void inject_character_deletion(char *data, char *corrupted_data) {
    size_t len = strlen(data);
    if (len <= 1) {
        strcpy(corrupted_data, data);
        return;
    }
    
    
    int index_to_delete = rand() % len;
    
    strncpy(corrupted_data, data, index_to_delete);
    corrupted_data[index_to_delete] = '\0'; 
    strcat(corrupted_data, data + index_to_delete + 1);

    printf("Original Data: %s\n", data);
    printf("Deleted Index (Byte): %d\n", index_to_delete);
    printf("Corrupted Data (Deletion): %s\n", corrupted_data);
}

void inject_character_insertion(char *data, char *corrupted_data) {
    size_t len = strlen(data);
    
    
    char inserted_char = (char)('a' + (rand() % 26)); 
    
   
    int insertion_index = rand() % (len + 1); 
    
    
    strncpy(corrupted_data, data, insertion_index);
    corrupted_data[insertion_index] = '\0';
    
    
    corrupted_data[insertion_index] = inserted_char;
    corrupted_data[insertion_index + 1] = '\0';
    
    
    strcat(corrupted_data, data + insertion_index);

    printf("Original Data: %s\n", data);
    printf("Inserted Character: %c\n", inserted_char);
    printf("Insertion Index (Byte): %d\n", insertion_index);
    printf("Corrupted Data (Insertion): %s\n", corrupted_data);
}

void start_server() {
    SOCKET listenfd, connfd, client2_sock;
    struct sockaddr_in servaddr, client2_addr;
    char buffer[BUFFER_SIZE];
    
    srand((unsigned int)time(NULL));

    
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == INVALID_SOCKET) { 
        printf("Listen socket creation failed. Error Code: %d\n", WSAGetLastError());
        WSACleanup();
        return;
    }

    // Bind settings
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(SERVER_PORT);

    if (bind(listenfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) == SOCKET_ERROR) { 
        printf("Bind failed. Error Code: %d\n", WSAGetLastError()); 
        closesocket(listenfd); 
        WSACleanup(); 
        return; 
    }

    listen(listenfd, 10);
    printf("Server is listening on port %d (waiting for Client 1)....\n", SERVER_PORT);

    while (1) {
        connfd = accept(listenfd, (struct sockaddr *)NULL, NULL);
        if (connfd == INVALID_SOCKET) continue;

        memset(buffer, 0, BUFFER_SIZE);
        ssize_t n = recv(connfd, buffer, BUFFER_SIZE - 1, 0);
        if (n <= 0) { closesocket(connfd); continue; }
        
        printf("\n--- Server (Error Injector) ---\n");
        printf("Received from Client 1: %s\n", buffer);

        
        char *token;
        char temp_buffer[BUFFER_SIZE];
        strcpy(temp_buffer, buffer); 

        token = strtok(temp_buffer, "|"); char original_data[MAX_DATA_LEN] = ""; if (token) strcpy(original_data, token);
        token = strtok(NULL, "|"); char method[10] = ""; if (token) strcpy(method, token);
        token = strtok(NULL, "|"); char control_info[5] = ""; if (token) strcpy(control_info, token);

        char final_data[MAX_DATA_LEN];
        
        
        int random_num = rand() % 100; 

        if (random_num < 20) { 
            
            printf("\n[ERROR INJECTION]: Injecting character DELETION error.\n");
            inject_character_deletion(original_data, final_data);
        } 
        else if (random_num < 40) { 
            
            printf("\n[ERROR INJECTION]: Injecting character INSERTION error.\n");
            inject_character_insertion(original_data, final_data);
        }
        else {
            printf("\n[SUCCESSFUL TRANSMISSION]: Data not corrupted, forwarding as is.\n");
            strcpy(final_data, original_data);
        }

        
        char outbound_packet[BUFFER_SIZE];
        snprintf(outbound_packet, BUFFER_SIZE, "%s|%s|%s", final_data, method, control_info);
        
        printf("Forwarding to Client 2: %s\n", outbound_packet);

    
        client2_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client2_sock == INVALID_SOCKET) { 
            printf("Client 2 socket failed. Error: %d\n", WSAGetLastError()); 
            closesocket(connfd); 
            continue; 
        }

        memset(&client2_addr, 0, sizeof(client2_addr));
        client2_addr.sin_family = AF_INET;
        client2_addr.sin_port = htons(CLIENT2_PORT);
        inet_pton(AF_INET, CLIENT2_IP, &client2_addr.sin_addr);

        if (connect(client2_sock, (struct sockaddr *)&client2_addr, sizeof(client2_addr)) == SOCKET_ERROR) {
            printf("Failed to connect to Client 2. Error: %d\n", WSAGetLastError());
        } else {
            send(client2_sock, outbound_packet, (int)strlen(outbound_packet), 0);
            printf("Data forwarded to Client 2.\n");
        }
        
        closesocket(client2_sock);
        closesocket(connfd);
    }
}

int main() {
    WSADATA wsa;
    
    
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("ERROR: WSAStartup failed. Error: %d\n", WSAGetLastError());
        return 1;
    }
    
   
    setlocale(LC_ALL, ""); 
    
    start_server();
    
    
    WSACleanup();
    return 0;
}