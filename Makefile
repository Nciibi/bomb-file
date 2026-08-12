CC     ?= gcc
WINCC   = x86_64-w64-mingw32-gcc
CFLAGS  = -O2 -Wall

all: bomb

bomb: bomb.c
	$(CC) $(CFLAGS) -o $@ $<

bomb.exe: bomb.c
	$(WINCC) $(CFLAGS) -o $@ $<

test: bomb
	$(CC) $(CFLAGS) -DBOMB_CAP_BYTES=1048576 -o /tmp/bomb_test bomb.c
	cd /tmp && rm -f bomb_*.dat && ./bomb_test && rm -f bomb_*.dat

clean:
	rm -f bomb bomb.exe