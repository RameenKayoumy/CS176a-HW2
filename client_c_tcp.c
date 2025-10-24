#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define MAXLEN 128

static void print_from_server_lines(const char *buf, size_t len) {
    size_t i = 0;
    while (i < len) {
        size_t j = i;
        while (j < len && buf[j] != '\n') j++;
        if (j > i) {
            fwrite("From server: ", 1, 13, stdout);
            fwrite(buf + i, 1, j - i, stdout);
            fputc('\n', stdout);
        }
        if (j == len) break;
        i = j + 1;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) { return 1; }
    const char *ip = argv[1];
    int port = atoi(argv[2]);

    int sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd < 0) return 1;

    struct sockaddr_in serv;
    memset(&serv, 0, sizeof(serv));
    serv.sin_family = AF_INET;
    serv.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &serv.sin_addr) != 1) return 1;

    if (connect(sfd, (struct sockaddr*)&serv, sizeof(serv)) < 0) return 1;

    char line[MAXLEN + 3];
    printf("Enter string: ");
    fflush(stdout);
    if (!fgets(line, sizeof(line), stdin)) { close(sfd); return 0; }

    // send what was typed
    size_t len = strcspn(line, "\r\n");
    line[len] = '\n'; line[len+1] = '\0';
    send(sfd, line, len + 1, 0);
    shutdown(sfd, SHUT_WR);

    char buf[512];
    ssize_t n;
    while ((n = recv(sfd, buf, sizeof(buf), 0)) > 0) {
        print_from_server_lines(buf, (size_t)n);
    }
    close(sfd);
    return 0;
}