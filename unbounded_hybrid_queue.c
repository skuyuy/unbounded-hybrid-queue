#include <stdlib.h>
#include <string.h>

#include "unbounded_hybrid_queue.h"

node *_node_create() {
    node *n = malloc(sizeof(node));
    if(n) {
        memset(n, 0, sizeof(node));
    }
    return n;
}

bool unbounded_hybrid_queue_init(unbounded_hybrid_queue *queue) {
    if(!queue) {
        return false;
    }

    memset(&queue->block_list, 0, sizeof(node));

    atomic_exchange(&queue->head, 0);
    queue->current_write_node = &queue->block_list;

    atomic_exchange(&queue->tail, 0);
    queue->current_read_node = &queue->block_list;

    return true;
}

void unbounded_hybrid_queue_destroy(unbounded_hybrid_queue *queue) {
    if(!queue) {
        return;
    }

    unbounded_hybrid_queue_clear(queue);
    // additionally set these nodes to NULL
    queue->current_read_node = NULL;
    queue->current_write_node = NULL;
}

bool unbounded_hybrid_queue_push(unbounded_hybrid_queue *queue, const int value) {
    if(!queue) {
        return false;
    }

    node *writer_node = queue->current_write_node;
    // paranoia
    if(!writer_node) {
        return false;
    }

    size_t head = atomic_load(&queue->head);
    // put the value into the block, then advance
    writer_node->block[head] = value;

    if(BLOCK_SIZE == head + 1) { // check if we need another block
        node *next = _node_create();
        if(next) {
            writer_node->next = next;
            queue->current_write_node = next;
            head = 0;
        }
        // head is kinda locked in place if we could not allocate but thats fine since the queue will just be stuck
    } else {
        head++;
    }
    atomic_exchange(&queue->head, head);
    return true;
}

bool unbounded_hybrid_queue_pop(unbounded_hybrid_queue *queue) {
    if(!queue) {
        return false;
    }

    node *read_node = queue->current_read_node;
    if(!read_node) {
        return false;
    }

    const node *write_node = queue->current_write_node;
    size_t tail = atomic_load(&queue->tail);

    bool success = false;
    if(read_node != write_node) { // not the same block
        if(BLOCK_SIZE == tail + 1) { // check if were hitting the end of the block
            read_node = read_node->next;
            // try to advance the read block
            if(read_node == write_node) { // if the next node is the writer node, we need to check for a collision with the writer
                const size_t head = atomic_load(&queue->head);
                if(0 != head) { // writer is already somewhere else in the next block so we can advance
                    tail = 0;
                    queue->current_read_node = read_node;
                    success = true;
                }
            } else { // writer is at least one more block ahead, we can safely advance
                tail = 0;
                queue->current_read_node = read_node;
                success = true;
            }
        } else { // tail will not wrap, we can safely advance
            tail++;
            success = true;
        }
    } else { // writer and reader block are the same; check for collision with the writer
        const size_t head = atomic_load(&queue->head);
        if(head != tail + 1) { // no colission, we can advance
            tail++;
            success = true;
        }
    }
    atomic_exchange(&queue->tail, tail);
    return success;
}

bool unbounded_hybrid_queue_read(const unbounded_hybrid_queue *queue, int *value) {
    if(!(queue && queue->current_read_node)) {
        return false;
    }

    // if no value provided, still return result of read op
    const size_t tail = atomic_load(&queue->tail);
    // assume these values are correct (we cant change them either way)
    if(value) {
        *value = queue->current_read_node->block[tail];
    }
    return true;
}

void unbounded_hybrid_queue_clear(unbounded_hybrid_queue *queue) {
    if(!queue) {
        return;
    }

    node *curr = queue->block_list.next;
    while(curr) {
        node *tmp = curr;
        curr = tmp->next;
        free(tmp);
    }

    atomic_exchange(&queue->head, 0);
    queue->current_write_node = &queue->block_list;

    atomic_exchange(&queue->tail, 0);
    queue->current_read_node = &queue->block_list;
}
