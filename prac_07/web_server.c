#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>

#define PORT 8080
#define BUF_SIZE 4096
#define BODY_SIZE 1024

// HTTP 응답 전송
void response(int fd, const char *status, const char *body)
{
    dprintf(fd,
            "HTTP/1.0 %s\r\n"
            "Content-Type: text/plain; charset=UTF-8\r\n"
            "Content-Length: %zu\r\n"
            "Connection: close\r\n\r\n%s",
            status, strlen(body), body);
}

// HTTP 요청 처리
void handle_client(int fd)
{
    char line[BUF_SIZE];
    char method[16], path[256], version[16];
    char body[BODY_SIZE + 1] = {0};
    long content_length = 0;

    FILE *input = fdopen(dup(fd), "r");

    if (input == NULL)
        return;

    // HTTP 요청라인 확인
    if (fgets(line, sizeof(line), input) == NULL ||
        sscanf(line, "%15s %255s %15s",
               method, path, version) != 3)
    {
        response(fd, "400 Bad Request", "Invalid request\n");
        fclose(input);
        return;
    }

    // HTTP 헤더 확인
    while (fgets(line, sizeof(line), input) != NULL)
    {
        if (strcmp(line, "\r\n") == 0)
            break;

        if (strncasecmp(line, "Content-Length:", 15) == 0)
            content_length = strtol(line + 15, NULL, 10);
    }

    if (content_length < 0 || content_length > BODY_SIZE)
    {
        response(fd, "413 Payload Too Large", "Invalid body size\n");
        fclose(input);
        return;
    }

    // POST 요청 데이터 수신
    if (strcmp(method, "POST") == 0 &&
        content_length > 0)
    {
        if (fread(body, 1, content_length, input) !=
            (size_t)content_length)
        {
            response(fd, "400 Bad Request", "Incomplete body\n");
            fclose(input);
            return;
        }
    }

    fclose(input);

    printf("%s %s\n", method, path);

    // GET과 POST 이외의 요청 제한
    if (strcmp(method, "GET") != 0 &&
        strcmp(method, "POST") != 0)
    {
        response(fd, "405 Method Not Allowed",
                 "Unsupported method\n");
        return;
    }

    // 지정된 CGI 프로그램 실행
    if (strcmp(path, "/cgi-bin/hello") == 0)
    {
        int pipe_fd[2];

        if (pipe(pipe_fd) < 0)
        {
            response(fd, "500 Internal Server Error",
                     "Pipe failed\n");
            return;
        }

        pid_t pid = fork();

        if (pid == 0)
        {
            // CGI 표준 입력 및 출력 연결
            close(pipe_fd[1]);
            dup2(pipe_fd[0], STDIN_FILENO);
            dup2(fd, STDOUT_FILENO);
            close(pipe_fd[0]);

            char length[32];
            snprintf(length, sizeof(length), "%ld",
                     content_length);

            setenv("REQUEST_METHOD", method, 1);
            setenv("CONTENT_LENGTH", length, 1);

            execl("./hello.cgi", "hello.cgi", (char *)NULL);
            _exit(1);
        }

        close(pipe_fd[0]);

        if (pid < 0)
        {
            close(pipe_fd[1]);
            response(fd, "500 Internal Server Error",
                     "CGI execution failed\n");
            return;
        }

        if (content_length > 0)
            write(pipe_fd[1], body, content_length);

        close(pipe_fd[1]);
        waitpid(pid, NULL, 0);
    }
    // 기본 페이지 요청 처리
    else if (strcmp(path, "/") == 0)
    {
        if (strcmp(method, "GET") == 0)
        {
            response(fd, "200 OK", "HTTP GET Success!\n");
        }
        else
        {
            char result[BODY_SIZE + 64];

            snprintf(result, sizeof(result),
                     "HTTP POST Success!\nReceived: %s\n", body);

            response(fd, "200 OK", result);
        }
    }
    else
    {
        response(fd, "404 Not Found", "Page not found\n");
    }
}

int main(void)
{
    struct sockaddr_in addr = {0};

    signal(SIGPIPE, SIG_IGN);

    // TCP 서버 소켓 생성
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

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

    printf("Web server started on port %d\n", PORT);

    // HTTP 클라이언트 연결 및 요청 처리
    while (1)
    {
        int client_fd = accept(server_fd, NULL, NULL);

        if (client_fd < 0)
            continue;

        handle_client(client_fd);
        close(client_fd);
    }

    close(server_fd);

    return 0;
}