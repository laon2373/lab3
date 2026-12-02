#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/select.h>

#define PORT 9001
#define BUF_SIZE 1024

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in addr = {0};
    fd_set active_fds, read_fds;
    char buffer[BUF_SIZE];

    // TCP 서버 소켓 생성
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    // 서버 주소 설정
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&addr,
             sizeof(addr)) < 0)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) < 0)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }

    // 소켓 감시 집합 초기화
    FD_ZERO(&active_fds);
    FD_SET(server_fd, &active_fds);

    int max_fd = server_fd;

    printf("Chat server started on port %d\n", PORT);

    while (1)
    {
        read_fds = active_fds;

        // 여러 소켓의 입출력 상태 감시
        if (select(max_fd + 1, &read_fds,
                   NULL, NULL, NULL) < 0)
        {
            perror("select");
            break;
        }

        for (int i = 0; i <= max_fd; i++)
        {
            if (!FD_ISSET(i, &read_fds))
                continue;

            if (i == server_fd)
            {
                // 새로운 클라이언트 연결 수락
                client_fd = accept(server_fd, NULL, NULL);

                if (client_fd < 0)
                    continue;

                if (client_fd >= FD_SETSIZE)
                {
                    close(client_fd);
                    continue;
                }

                FD_SET(client_fd, &active_fds);

                if (client_fd > max_fd)
                    max_fd = client_fd;

                printf("Client %d connected.\n", client_fd);
            }
            else
            {
                // 클라이언트 메시지 수신
                ssize_t n = recv(i, buffer,
                                 sizeof(buffer) - 1, 0);

                if (n <= 0)
                {
                    printf("Client %d disconnected.\n", i);
                    close(i);
                    FD_CLR(i, &active_fds);
                }
                else
                {
                    buffer[n] = '\0';

                    printf("Client %d: %s", i, buffer);

                    // 발신자를 제외한 클라이언트에게 전달
                    for (int j = 0; j <= max_fd; j++)
                    {
                        if (FD_ISSET(j, &active_fds) &&
                            j != server_fd && j != i)
                        {
                            send(j, buffer, n, MSG_NOSIGNAL);
                        }
                    }
                }
            }
        }
    }

    close(server_fd);
    return 0;
}