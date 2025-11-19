#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>  // ← ДОБАВЬ ЭТУ СТРОЧКУ!

int main() {
    struct sockaddr_in server_addr;
    int socket_fd;
    char buffer[512];

    // Настройка адреса сервера
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(7500);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Создание сокета
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Подключение к серверу
    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(socket_fd);
        exit(1);
    }

    printf("=== Tour Search Client ===\n");
    printf("Connected to tour server successfully!\n\n");
    printf("Available tours on server:\n");
    printf("1. Paris Romantic Getaway - $1200.50\n");
    printf("2. Italian Adventure - $950.75\n");
    printf("3. Greek Islands Cruise - $1800.00\n");
    printf("4. Alps Hiking Tour - $650.25\n");
    printf("5. Baltic Sea Circuit - $1450.00\n\n");

    while (true) {
        printf("Enter your maximum budget in dollars (or 'quit' to exit): $");

        // Читаем ввод пользователя
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;
        }

        // Удаляем символ новой строки
        buffer[strcspn(buffer, "\n")] = 0;

        // Проверяем на выход
        if (strcmp(buffer, "quit") == 0 || strcmp(buffer, "exit") == 0) {
            printf("Thank you for using our service! Goodbye!\n");
            break;
        }

        // Проверяем, что введено число
        double budget = atof(buffer);
        if (budget <= 0) {
            printf("Error: Please enter a positive number\n\n");
            continue;
        }

        // Отправляем бюджет серверу
        if (send(socket_fd, buffer, strlen(buffer) + 1, 0) < 0) {
            perror("Send failed");
            break;
        }

        // Получаем ответ от сервера
        int bytes_received = recv(socket_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            printf("Server disconnected\n");
            break;
        }
        buffer[bytes_received] = '\0';

        printf("\n=== Search Results ===\n");
        printf("%s\n", buffer);
        printf("======================\n\n");
    }

    close(socket_fd);
    return 0;
}