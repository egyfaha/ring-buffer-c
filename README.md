# Ring Buffer in C
A fixed-size queue for sensor samples, written in C with no dynamic memory.
When the buffer is full, it can either reject new samples or overwrite the oldest.
## Run it
    gcc -std=c11 -Wall ring_buffer.c -o ring && ./ring
This runs 10 tests covering full, empty, wraparound, and overwrite cases.
