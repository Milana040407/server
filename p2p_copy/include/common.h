#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <pthread.h>

#define DEFAULT_TRACKER_PORT 9000

#define CHUNK_SIZE (16 * 1024)

#define MAX_FILENAME 256
#define HASH_SIZE 65

#define MAX_FILES 256
#define MAX_PEERS 128

// Информация о раздающем пире
typedef struct {
    char ip[16];
    uint16_t port;
} PeerInfo;

// Информация о файле
typedef struct {
    char name[MAX_FILENAME];
    uint64_t size;
    char hash[HASH_SIZE];

    PeerInfo peers[MAX_PEERS];
    int peer_count;
} FileEntry;

// Состояние отдельного куска
typedef enum {
    CHUNK_MISSING,
    CHUNK_DOWNLOADING,
    CHUNK_DONE
} ChunkState;

// Информация о куске
typedef struct {
    uint64_t offset;
    uint32_t size;
    ChunkState state;
} ChunkInfo;

#endif