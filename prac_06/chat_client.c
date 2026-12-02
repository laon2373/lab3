#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/select.h>

#define PORT 9001
#define BUF_SIZE 1024

int main(void)
{
    int sock;
    struct sockaddr_in addr = {0};
    fd_set read_fds;
    char buffer[BUF_SIZE];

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

    printf("Connected to chat server.\n");
    printf("Enter a message (exit to quit):\n");

    while (1)
    {
        FD_ZERO(&read_fds);
        FD_SET(STDIN_FILENO, &read_fds);
        FD_SET(sock, &read_fds);

        // 사용자 입력과 서버 메시지 동시 감시
        if (select(sock + 1, &read_fds,
                   NULL, NULL, NULL) < 0)
        {
            perror("select");
            break;
        }

        // 사용자 입력 처리
        if (FD_ISSET(STDIN_FILENO, &read_fds))
        {
            if (fgets(buffer, sizeof(buffer), stdin) == NULL)
                break;

            if (strcmp(buffer, "exit\n") == 0)
                break;

            if (send(sock, buffer, strlen(buffer),
                     MSG_NOSIGNAL) < 0)
                break;
        }

        // 서버 메시지 수신
        if (FD_ISSET(sock, &read_fds))
        {
            ssize_t n = recv(sock, buffer,
                             sizeof(buffer) - 1, 0);

            if (n <= 0)
            {
                printf("Server disconnected.\n");
                break;
            }

            buffer[n] = '\0';
            printf("Received: %s", buffer);
        }
    }

    close(sock);
    return 0;
}