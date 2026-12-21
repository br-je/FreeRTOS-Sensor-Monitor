#!/bin/sh
set -eu
cd "$(dirname "$0")"
gcc -std=gnu11 -g -pthread -I. -Ikernel/include -Ikernel/Posix \
    main.c kernel/*.c kernel/Posix/port.c kernel/Posix/utils/wait_for_event.c -o heartbeat
exec ./heartbeat
