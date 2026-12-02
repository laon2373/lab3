#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000

int main(void)
{
    int sock;
    struct sockaddr_in addr = {0};
    char buffer[1024] = {0};

    // TCP 소켓 생성
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket");
        return 1;
    }

    // 서버 주소 설정
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    // 서버 연결
    if (connect(sock, (struct sockaddr *)&addr,
                sizeof(addr)) < 0)
    {
        perror("connect");
        close(sock);
        return 1;
    }

    printf("Connected to server.\n");

    // 메시지 전송
    const char *msg = "Hello from client!";
    send(sock, msg, strlen(msg), 0);
    printf("Sent: %s\n", msg);

    // 서버 응답 수신
    ssize_t n = recv(sock, buffer, sizeof(buffer) - 1, 0);

    if (n > 0)
    {
        buffer[n] = '\0';
        printf("Received: %s\n", buffer);
    }

    // 소켓 종료
    close(sock);

    return 0;
}