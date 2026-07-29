#pragma once
#include <stdatomic.h>
#include <stdbool.h>

#define BLOCK_SIZE 256

typedef struct _node {
    int block[BLOCK_SIZE]; // values in queue
    struct _node *next;
} node;

typedef struct _unbounded_hybrid_queue {
    node block_list; // we always keep at least one block

    // use atomics just to be sure
    // writer
    atomic_size_t head;
    node *current_write_node;

    // reader
    atomic_size_t tail;
    node *current_read_node;
} unbounded_hybrid_queue;

bool unbounded_hybrid_queue_init(unbounded_hybrid_queue *queue);
void unbounded_hybrid_queue_destroy(unbounded_hybrid_queue *queue);

bool unbounded_hybrid_queue_push(unbounded_hybrid_queue *queue, const int value);
bool unbounded_hybrid_queue_pop(unbounded_hybrid_queue *queue);
bool unbounded_hybrid_queue_read(const unbounded_hybrid_queue *queue, int *value);
void unbounded_hybrid_queue_clear(unbounded_hybrid_queue *queue);
