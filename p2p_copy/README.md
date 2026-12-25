# P2P file sharing project

## Requirements
- Linux / POSIX environment
- GCC or compatible C compiler
- pthreads
- OpenSSL development headers and library (`libssl-dev` on Debian/Ubuntu)

## Build
```sh
make
```

## Run
Start the tracker:
```sh
./tracker
```

In each directory containing files to share, start a peer:
```sh
./peer
```
The peer listens on TCP port 9001 and announces regular files in its current directory to the tracker at `127.0.0.1:9000`.

Download a file:
```sh
./downloader download 127.0.0.1 9000 REMOTE_FILE OUTPUT
```
The downloader requests metadata from the tracker, downloads fixed-size 16 KiB chunks concurrently from available peers, retries failed chunks up to three rounds, verifies the final SHA-256 hash, and atomically renames `OUTPUT.part` to `OUTPUT`.

## Protocol
- Tracker: `ANNOUNCE <filename> <size> <sha256> <port>` and `GET <filename>`.
- Peer: `PIECE <filename> <chunk_number>`; response is `DATA <length>` followed by exactly that many binary bytes.
- Peer connections may carry multiple sequential PIECE requests.

Only simple filenames (letters, digits, `.`, `_`, `-`) in the peer's current working directory are shared.
