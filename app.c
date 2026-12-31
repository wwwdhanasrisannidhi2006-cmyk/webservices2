
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int s, c, port;
    struct sockaddr_in a;

    port = atoi(getenv("PORT"));

    s = socket(AF_INET, SOCK_STREAM, 0);

    a.sin_family = AF_INET;
    a.sin_port = htons(port);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr*)&a, sizeof(a));
    
    listen(s, 5);

    printf("Server running...\n");

    while (1) {
        c = accept(s, NULL, NULL);

        char *msg = "Welcome to Cloud Computing";
        char response[200];

        sprintf(response,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: %lu\r\n"
            "Connection: close\r\n\r\n%s",
            (unsigned long)strlen(msg), msg);

        write(c, response, strlen(response));
        close(c);
    }

    return 0;
}
