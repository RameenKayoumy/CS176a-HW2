#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define MAXLEN 128

static int all_digits(const char *s) {
    for (const unsigned char *p = (const unsigned char*)s; *p; ++p) {
        if (!isdigit(*p)) return 0;
    }
    return *s != '\0';
}

static unsigned long sum_digits_str(const char *s) {
    unsigned long sum = 0;
    for (const unsigned char *p = (const unsigned char*)s; *p; ++p) sum += (*p - '0');
    return sum;
}

static unsigned long sum_digits_num(unsigned long n) {
    unsigned long sum = 0;
    while (n) { sum += n % 10; n /= 10; }
    return sum;
}

static void handle_client(int cfd) {
    char inbuf[MAXLEN + 2];
    ssize_t n = recv(cfd, inbuf, sizeof(inbuf) - 1, 0);
    if (n <= 0) { close(cfd); return; }
    inbuf[n] = '\0';

    // take only first line and limit length
    char *newline = strpbrk(inbuf, "\r\n");
    if (newline) *newline = '\0';
    inbuf[MAXLEN] = '\0';

    if (!all_digits(inbuf)) {
        const char *msg = "Sorry, cannot compute!\n";
        send(cfd, msg, strlen(msg), 0);
        close(cfd);
        return;
    }

    // first sum on the original string
    unsigned long s = sum_digits_str(inbuf);
    // continue until single digit
    char out[64];
    while (1) {
        snprintf(out, sizeof(out), "%lu\n", s);
        send(cfd, out, strlen(out), 0);
        if (s < 10) break;
        s = sum_digits_num(s);
    }
    close(cfd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) { return 1; }
    int port = atoi(argv[1]);

    int sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd < 0) return 1;

    int yes = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (bind(sfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) return 1;
    if (listen(sfd, 8) < 0) return 1;

    for (;;) {
        struct sockaddr_in cli; socklen_t clilen = sizeof(cli);
        int cfd = accept(sfd, (struct sockaddr*)&cli, &clilen);
        if (cfd < 0) continue;
        handle_client(cfd);
    }
}