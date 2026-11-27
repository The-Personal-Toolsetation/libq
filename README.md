# libq

`libq` is a small, dependency-free FIFO (ring buffer) library for embedded systems. It stores fixed-size elements in a caller-provided buffer, so it never allocates memory.

## Files

| File | Description |
| ------ | ------------- |
| `fifo.h` | Public API, types and return codes |
| `fifo.c` | Implementation |

## Features

- No dynamic memory allocation; the caller owns the storage.
- Fixed-size elements, copied by value with `memcpy`.
- Full capacity is usable: `buffer_size` elements can be stored (no reserved slot).
- Push at the tail (`fifo_put`) and at the head (`fifo_put_head`).
- NULL checks on every public function.
- Initialization rejects sizes whose product `buffer_size * element_size` would overflow `UINT32_MAX`.

## Requirements

- C99 or later.
- Standard headers: `<stdint.h>`, `<stdbool.h>`, `<string.h>`.

## Integration

Add `fifo.c` to your build and include `fifo.h`:

```c
#include "fifo.h"
```

## API

### Types

```c
typedef struct fifo_t {
 uint32_t tail_index;
 uint32_t head_index;
 uint32_t fill_size;
 uint32_t buffer_size;
 uint32_t element_size;
 void *buffer;
} fifo_t;
```

Treat the fields as private. Use the functions below to access the queue.

### Return codes

| Macro | Value | Meaning |
| ------- | ------- | --------- |
| `RET_FIFO_OK` | `0x01` | Operation succeeded |
| `RET_FIFO_NG` | `0x00` | Operation failed (NULL argument, FIFO not initialized, full or empty) |

### Functions

| Function | Description |
| ---------- | ------------- |
| `void fifo_init(fifo_t *fifo, void *buffer, uint32_t buffer_size, uint32_t element_size)` | Initialize the queue and zero the storage. If `fifo` is NULL, nothing happens. If `buffer` is NULL, `buffer_size` or `element_size` is 0, or `buffer_size * element_size` overflows `uint32_t`, the queue structure is cleared to zero and is not initialized. |
| `bool fifo_isinit(fifo_t *fifo)` | Returns `true` if the queue has a valid buffer. Returns `false` for NULL. |
| `uint32_t fifo_available(fifo_t *fifo)` | Returns the number of elements currently stored. Returns 0 for NULL. |
| `bool fifo_is_empty(fifo_t *fifo)` | Returns `true` if no elements are stored. Returns `true` for NULL. |
| `bool fifo_is_full(fifo_t *fifo)` | Returns `true` if `buffer_size` elements are stored. Returns `false` if the queue is not initialized. |
| `uint32_t fifo_put(fifo_t *fifo, void *data)` | Copy one element from `data` to the tail. Returns `RET_FIFO_OK` or `RET_FIFO_NG`. |
| `uint32_t fifo_put_head(fifo_t *fifo, void *data)` | Copy one element from `data` to the head, so it is the next element returned by `fifo_get`. Returns `RET_FIFO_OK` or `RET_FIFO_NG`. |
| `uint32_t fifo_get(fifo_t *fifo, void *data)` | Copy the element at the head into `data` and clear its slot. Returns `RET_FIFO_OK` or `RET_FIFO_NG`. |

## Usage

```c
#include "fifo.h"

#define QUEUE_LEN 8

typedef struct {
 uint16_t id;
 uint16_t value;
} msg_t;

static msg_t storage[QUEUE_LEN];
static fifo_t queue;

void app_init(void)
{
 fifo_init(&queue, storage, QUEUE_LEN, sizeof(msg_t));
}

void producer(void)
{
 msg_t msg = { .id = 1, .value = 42 };

 if (fifo_put(&queue, &msg) == RET_FIFO_NG) {
  /* queue is full */
 }
}

void consumer(void)
{
 msg_t msg;

 if (fifo_get(&queue, &msg) == RET_FIFO_OK) {
  /* process msg */
 }
}
```

## Behavior notes

- `fifo_put`, `fifo_put_head` and `fifo_get` return `RET_FIFO_NG` when the queue is full or empty, and do not modify the queue in that case.
- `fifo_get` zeroes the slot it removes.
- `fifo_put`, `fifo_put_head` and `fifo_get` copy `element_size` bytes; `data` must point to at least `element_size` readable (put) or writable (get) bytes.
- Re-calling `fifo_init` on an existing queue discards its contents.

## Thread safety and interrupts

`libq` does not use locks, critical sections or atomic operations. The update of `fill_size`, `head_index` and `tail_index` is not atomic.

- Do not share one queue between an ISR and a task, or between two tasks, without external protection.
- For single-producer / single-consumer use across an interrupt, wrap calls in a critical section or disable interrupts around each `fifo_put`/`fifo_get` call.

## Known limitations

- `fifo_init` cannot check that the caller's buffer holds `buffer_size * element_size` bytes. The caller must guarantee this.
- The element type is not checked. `fifo_put` and `fifo_get` only copy bytes.

## Testing

The library was built with `gcc -std=c99 -Wall -Wextra -Werror -pedantic` and checked with a host-side unit test covering: basic put/get, wrap-around, `fifo_put_head`, full and empty states, NULL arguments, uninitialized queues, and the size-overflow guard in `fifo_init`.
