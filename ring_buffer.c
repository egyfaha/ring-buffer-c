// Ring buffer in C: a fixed-size queue for sensor samples, with no malloc.
// When the end of the array is reached, the next position wraps back to 0.
#include <stdbool.h>
#include <stdio.h>

#define CAPACITY 4

typedef struct {
    int data[CAPACITY];
    int head;   // where the next sample is written
    int tail;   // where the oldest sample is read
    int count;  // how many samples are stored now
} RingBuffer;

void rb_init(RingBuffer *rb) {
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

// Add a sample. Returns false if the buffer is full.
bool rb_push(RingBuffer *rb, int sample) {
    if (rb->count == CAPACITY) {
        return false;
    }
    rb->data[rb->head] = sample;
    rb->head = (rb->head + 1) % CAPACITY;
    rb->count++;
    return true;
}

// Remove the oldest sample into *out. Returns false if the buffer is empty.
bool rb_pop(RingBuffer *rb, int *out) {
    if (rb->count == 0) {
        return false;
    }
    *out = rb->data[rb->tail];
    rb->tail = (rb->tail + 1) % CAPACITY;
    rb->count--;
    return true;
}

// Average of the stored samples, without removing them. 0 if empty.
float rb_average(const RingBuffer *rb) {
    if (rb->count == 0) {
        return 0.0f;
    }
    int sum = 0;
    for (int i = 0; i < rb->count; i++) {
        sum += rb->data[(rb->tail + i) % CAPACITY];
    }
    return (float)sum / rb->count;
}
// Add a sample. If the buffer is full, drop the oldest one to make room.
void rb_push_overwrite(RingBuffer *rb, int sample) {
    if (rb->count == CAPACITY) {
        int dropped;
        rb_pop(rb, &dropped);
    }
    rb_push(rb, sample);
}

// ---------- Tests: no changes needed below ----------

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("%s  %s\n", passed ? "PASS" : "FAIL", name);
    if (!passed) failures++;
}

int main(void) {
    RingBuffer rb;
    int out = 0;
    rb_init(&rb);

    check("average of an empty buffer is 0", rb_average(&rb) == 0.0f);

    bool pushed = true;
    for (int i = 1; i <= CAPACITY; i++) pushed = rb_push(&rb, i * 10) && pushed;
    check("fills to capacity", pushed && rb.count == CAPACITY);
    check("rejects a sample when full", !rb_push(&rb, 99) && rb.count == CAPACITY);
    check("average of 10, 20, 30, 40 is 25", rb_average(&rb) == 25.0f);

    check("oldest sample comes out first", rb_pop(&rb, &out) && out == 10);
    check("wraps around after a pop", rb_push(&rb, 50) && rb.head == 1);
    check("average works across the wrap", rb_average(&rb) == 35.0f);

    bool in_order = true;
    for (int want = 20; want <= 50; want += 10)
        in_order = rb_pop(&rb, &out) && out == want && in_order;
    check("order is kept across the wrap", in_order);
    check("empty again after removing everything", in_order && rb.count == 0 && !rb_pop(&rb, &out));

        rb_init(&rb);
    for (int i = 1; i <= 5; i++) rb_push_overwrite(&rb, i * 10);
    check("overwrite drops the oldest", rb.count == CAPACITY && rb_pop(&rb, &out) && out == 20);

    printf(failures ? "\nNot done yet.\n" : "\nAll tests passed!\n");
    return failures ? 1 : 0;
}
