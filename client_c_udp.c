#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define MAXLEN 128

int main(int argc, char *argv[]) {
    if (argc != 3) { return 1; }
    const char *ip = argv[1];
    int port = atoi(argv[2]);

    int sfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sfd < 0) return 1;

    struct sockaddr_in serv;
    memset(&serv, 0, sizeof(serv));
    serv.sin_family = AF_INET;
    serv.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &serv.sin_addr) != 1) return 1;

    char line[MAXLEN + 3];
    printf("Enter string: ");
    fflush(stdout);
    if (!fgets(line, sizeof(line), stdin)) { close(sfd); return 0; }
    size_t len = strcspn(line, "\r\n");
    line[len] = '\n'; line[len+1] = '\0';

    sendto(sfd, line, len + 1, 0, (struct sockaddr*)&serv, sizeof(serv));

    // Set a receive timeout
    // stop after no packets for 2 seconds
    struct timeval tv; tv.tv_sec = 2; tv.tv_usec = 0;
    setsockopt(sfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    for (;;) {
        char buf[512];
        struct sockaddr_in from; socklen_t flen = sizeof(from);
        ssize_t n = recvfrom(sfd, buf, sizeof(buf), 0, (struct sockaddr*)&from, &flen);
        if (n <= 0) break; // done when timeout or error
        // print one line (server sends newline-delimited)
        // strip trailing newline when printing with prefix
        size_t end = (size_t)n;
        while (end > 0 && (buf[end-1] == '\n' || buf[end-1] == '\r')) end--;
        printf("From server: %.*s\n", (int)end, buf);
    }
    close(sfd);
    return 0;
}