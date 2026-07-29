# Unbounded Hybrid Queue

Concept from [this paper](https://www.fi.muni.cz/~xbarnat/IV112/fifos.pdf).

Lock-free unbounded reader-writer queue which allocates queues in chunks.

## How it works

The queue works like a circular buffer, except that when the writer reaches the
end of a block, it allocates a new one and attaches it to the end of a linked
list of other blocks. Additionally to the read and write index, the queue keeps
track of the current block the reader / writer are in.

## API

* `unbounded_hybrid_queue_init`: initialize the data structure
* `unbounded_hybrid_queue_destroy`: destroy the data structure
* `unbounded_hybrid_queue_push`: push a new element into the queue
* `unbounded_hybrid_queue_pop`: pop the next element from the queue
* `unbounded_hybrid_queue_read`: read the next element from the queue
* `unbounded_hybrid_queue_clear`: clear the queue
