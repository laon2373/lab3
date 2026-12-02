#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const char *method = getenv("REQUEST_METHOD");
    const char *length = getenv("CONTENT_LENGTH");

    char body[1025] = {0};
    long size = length ? strtol(length, NULL, 10) : 0;

    // 요청 데이터 읽기
    if (size > 0 && size <= 1024)
        fread(body, 1, size, stdin);

    // HTTP 응답 출력
    printf("HTTP/1.0 200 OK\r\n");
    printf("Content-Type: text/plain\r\n");
    printf("Connection: close\r\n\r\n");

    printf("CGI Program Executed Successfully!\n");
    printf("Request Method: %s\n", method ? method : "Unknown");

    if (size > 0 && size <= 1024)
        printf("Received Data: %s\n", body);

    return 0;
}