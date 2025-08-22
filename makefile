CC=gcc
CFLAGS=-Wall -lrt

all: producer worker

producer: producer.c
	$(CC) $(CFLAGS) producer.c -o producer

worker: worker.c
	$(CC) $(CFLAGS) worker.c -o worker

clean:
	rm -f producer worker