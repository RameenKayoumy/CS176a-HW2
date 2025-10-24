CC   = gcc
ARGS = -Wall -Wextra -O2

all: server_c_udp client_c_udp server_c_tcp client_c_tcp

server_c_udp: server_c_udp.c
$(CC) $(ARGS) -o server_c_udp server_c_udp.c

client_c_udp: client_c_udp.c
$(CC) $(ARGS) -o client_c_udp client_c_udp.c

server_c_tcp: server_c_tcp.c
$(CC) $(ARGS) -o server_c_tcp server_c_tcp.c

client_c_tcp: client_c_tcp.c
$(CC) $(ARGS) -o client_c_tcp client_c_tcp.c

clean:
rm -f server_c_udp client_c_udp server_c_tcp client_c_tcp *.o *~ core