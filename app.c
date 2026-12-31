
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a = {AF_INET, htons(5000), INADDR_ANY};

    bind(s, (struct sockaddr*)&a, sizeof(a));
    listen(s, 5);

    printf("Server running on port 5000\n");

    while (1) {
        int c = accept(s, NULL, NULL);
        char msg[] = "HTTP/1.1 200 OK\r\n\r\nWelcome to Cloud Computing";
        write(c, msg, sizeof(msg)-1);
        close(c);
    }
    return 0;
}
