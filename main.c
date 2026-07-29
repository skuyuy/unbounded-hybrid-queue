#include <stdio.h>
#include <stdlib.h>

#include "unbounded_hybrid_queue.h"

int main() {
    int result = EXIT_SUCCESS;
    unbounded_hybrid_queue q;
    if(!unbounded_hybrid_queue_init(&q)) {
        fprintf_s(stderr, "Could not init queue");
        result = EXIT_FAILURE;
    }

    for(int i = 0; i < 8; ++i) {
        if(!unbounded_hybrid_queue_push(&q, i)) {
            fprintf_s(stderr, "Could not push at index <%d>", i);
            result = EXIT_FAILURE;
        }
    }

    int index = 0;
    do {
        int val;
        if(!unbounded_hybrid_queue_read(&q, &val)) {
            fprintf_s(stderr, "Could not read at index <%d>", index);
            result = EXIT_FAILURE;
        }
        index++;
    } while (unbounded_hybrid_queue_pop(&q));

    if(unbounded_hybrid_queue_pop(&q)) {
        fprintf_s(stderr, "Unexpectedly successfully popped element");
        result = EXIT_FAILURE;
    }

    unbounded_hybrid_queue_destroy(&q);
    return result;
}

#include "unbounded_hybrid_queue.c"
