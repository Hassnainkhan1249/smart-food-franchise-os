CC ?= cc
CFLAGS=-Wall -Wextra -O2
LDFLAGS=-lpthread

all: smartfood

smartfood: manager.o worker.o customer.o
	$(CC) $(CFLAGS) -o smartfood manager.o worker.o customer.o $(LDFLAGS)

manager.o: manager.c common.h
	$(CC) $(CFLAGS) -c manager.c

worker.o: worker.c common.h
	$(CC) $(CFLAGS) -c worker.c

customer.o: customer.c common.h
	$(CC) $(CFLAGS) -c customer.c

clean:
	rm -f *.o smartfood sales.txt waiter_sales.txt

