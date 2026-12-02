#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in addr = {0};
    char buffer[1024] = {0};

    // TCP 소켓 생성
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket");
        return 1;
    }

    // 서버 주소 설정
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(PORT);

    // 소켓에 주소 할당
    if (bind(server_fd, (struct sockaddr *)&addr,
             sizeof(addr)) < 0)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    // 클라이언트 연결 대기
    if (listen(server_fd, 5) < 0)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("Server waiting on port %d...\n", PORT);

    // 클라이언트 연결 수락
    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0)
    {
        perror("accept");
        close(server_fd);
        return 1;
    }

    printf("Client connected.\n");

    // 클라이언트 메시지 수신
    ssize_t n = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

    if (n > 0)
    {
        buffer[n] = '\0';
        printf("Received: %s\n", buffer);

        // 응답 메시지 전송
        const char *msg = "Hello from server!";
        send(client_fd, msg, strlen(msg), 0);
    }

    // 소켓 종료
    close(client_fd);
    close(server_fd);

    return 0;
}