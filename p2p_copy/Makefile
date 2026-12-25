CC ?= gcc
CPPFLAGS := -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2 -g
LDLIBS := -pthread
CRYPTO_LIBS := -lcrypto

.PHONY: all clean
all: tracker peer downloader

tracker: src/tracker/tracker.c include/common.h include/protocol.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@ $(LDLIBS)

peer: src/peer/peer.c include/common.h include/protocol.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@ $(LDLIBS) $(CRYPTO_LIBS)

downloader: src/peer/downloader.c include/common.h include/protocol.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@ $(LDLIBS) $(CRYPTO_LIBS)

clean:
	rm -f tracker peer downloader
