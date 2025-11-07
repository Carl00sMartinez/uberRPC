# Makefile simple para Uber RPC
CC = gcc
CFLAGS = -g -I/usr/include/tirpc
LIBS = -ltirpc -lm

all: uber_server uber_client

uber_server: uber_server.c uber_svc.c uber_xdr.c
	$(CC) $(CFLAGS) -o uber_server uber_server.c uber_svc.c uber_xdr.c $(LIBS)

uber_client: uber_client.c uber_clnt.c uber_xdr.c
	$(CC) $(CFLAGS) -o uber_client uber_client.c uber_clnt.c uber_xdr.c $(LIBS)

clean:
	rm -f uber_server uber_client *.o

.PHONY: all clean