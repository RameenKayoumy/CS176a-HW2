#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAXLEN 128

static int all_digits(const char *s) {
    for (const unsigned char *p = (const unsigned char*)s; *p; ++p)
        if (!isdigit(*p)) return 0;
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

int main(int argc, char *argv[]) {
    if (argc != 2) { return 1; }
    int port = atoi(argv[1]);

    int sfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sfd < 0) return 1;

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (bind(sfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) return 1;

    for (;;) {
        char buf[MAXLEN + 2];
        struct sockaddr_in cli; socklen_t clen = sizeof(cli);
        ssize_t n = recvfrom(sfd, buf, sizeof(buf) - 1, 0,
                             (struct sockaddr*)&cli, &clen);
        if (n <= 0) continue;
        buf[n] = '\0';
        char *newline = strpbrk(buf, "\r\n");
        if (newline) *newline = '\0';
        buf[MAXLEN] = '\0';

        if (!all_digits(buf)) {
            const char *msg = "Sorry, cannot compute!\n";
            sendto(sfd, msg, strlen(msg), 0, (struct sockaddr*)&cli, clen);
            continue;
        }

        unsigned long s = sum_digits_str(buf);
        char out[64];
        while (1) {
            int m = snprintf(out, sizeof(out), "%lu\n", s);
            sendto(sfd, out, (size_t)m, 0, (struct sockaddr*)&cli, clen);
            if (s < 10) break;
            s = sum_digits_num(s);
        }
    }
}