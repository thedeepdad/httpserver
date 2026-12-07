#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "core.h"

int main() {

    // функционал сервака
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Ошибка создания сокета");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr))) {
        perror("Ошибка привязки");
        close(server_fd);
        return EXIT_FAILURE;
    }

    if (listen(server_fd, BACKLOG) < 0) {
        perror("Ошибка listen()");
        close(server_fd);
        return EXIT_FAILURE;
    }

    printf("Сервер запущен на порту %d\n", PORT);

    const char *body = "Hello, my friend!\r\n";
    char response[512];
    int resp_len = snprintf(
        response, 
        sizeof(response), 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: %zu\r\n"
        "\r\n"
        "%s",
        strlen(body),
        body
    );

    if (resp_len < 0 || (size_t)resp_len >= sizeof(response)) {
        fprintf(stderr, "Ошибка формирования ответа\n");
        close(server_fd);
        return EXIT_FAILURE;
    }

    // функционал клиента
    int client_fd;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    while (1) {
        printf("\nОжидание нового соединения...\n");
    
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Ошибка accept()");
            continue;
        }
    
        printf("Подключился клиент: %s\n", inet_ntoa(client_addr.sin_addr));
    
        char buffer[1024] = {0};
        ssize_t nread = read(client_fd, buffer, sizeof(buffer) - 1);
        if (nread > 0) {
            buffer[nread] = '\0';
            printf("Запрос:\n%s\n", buffer);
            
            ssize_t sent = write(client_fd, response, (size_t)resp_len);
            if (sent < 0) {
                perror("Ошибка write()");
            }
        } else if (nread < 0) {
            perror("Ошибка read()");
        }
        close(client_fd);
    }
    close(server_fd);  
    return EXIT_SUCCESS; 
}