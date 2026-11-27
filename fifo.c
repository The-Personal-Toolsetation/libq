/** ANCHOR - Cài đặt FIFO (First-In-First-Out) cho hệ thống UEDP
 * @file fifo.c
 * @author Shang Huang
 * @version 0.1
 * @date 2026-04-16
 * @copyright MIT License
 */
#include "fifo.h"

#include <string.h>

void fifo_init(fifo_t *fifo, void *buffer, uint32_t buffer_size,
               uint32_t element_size) {
	if (fifo == NULL)
		return;

	if (buffer == NULL || buffer_size == 0 || element_size == 0 ||
	    buffer_size > UINT32_MAX / element_size) {
		memset(fifo, 0, sizeof(*fifo));
		return;
	}

	fifo->tail_index = 0;
	fifo->head_index = 0;
	fifo->fill_size = 0;
	fifo->buffer_size = buffer_size;
	fifo->element_size = element_size;
	fifo->buffer = buffer;
	memset(buffer, 0, buffer_size * element_size);
}

bool fifo_isinit(fifo_t *fifo) {
	return fifo != NULL && fifo->buffer != NULL;
}

uint32_t fifo_available(fifo_t *fifo) {
	return (fifo != NULL) ? fifo->fill_size : 0;
}

bool fifo_is_empty(fifo_t *fifo) {
	return fifo == NULL || fifo->fill_size == 0;
}

bool fifo_is_full(fifo_t *fifo) {
	return fifo_isinit(fifo) && fifo->fill_size == fifo->buffer_size;
}

uint32_t fifo_put(fifo_t *fifo, void *data) {
	uint8_t *dest;

	if (!fifo_isinit(fifo) || data == NULL || fifo_is_full(fifo))
		return RET_FIFO_NG;

	dest = (uint8_t *)fifo->buffer + (fifo->tail_index * fifo->element_size);
	memcpy(dest, data, fifo->element_size);
	fifo->tail_index = (fifo->tail_index + 1) % fifo->buffer_size;
	fifo->fill_size++;

	return RET_FIFO_OK;
}

uint32_t fifo_get(fifo_t *fifo, void *data) {
	uint8_t *src;

	if (!fifo_isinit(fifo) || data == NULL || fifo_is_empty(fifo))
		return RET_FIFO_NG;

	src = (uint8_t *)fifo->buffer + (fifo->head_index * fifo->element_size);
	memcpy(data, src, fifo->element_size);
	memset(src, 0, fifo->element_size);
	fifo->head_index = (fifo->head_index + 1) % fifo->buffer_size;
	fifo->fill_size--;

	return RET_FIFO_OK;
}

uint32_t fifo_put_head(fifo_t *fifo, void *data) {
	uint32_t new_head;
	uint8_t *dest;

	if (!fifo_isinit(fifo) || data == NULL || fifo_is_full(fifo))
		return RET_FIFO_NG;

	if (fifo->head_index == 0)
		new_head = fifo->buffer_size - 1;
	else
		new_head = fifo->head_index - 1;

	dest = (uint8_t *)fifo->buffer + (new_head * fifo->element_size);
	memcpy(dest, data, fifo->element_size);
	fifo->head_index = new_head;
	fifo->fill_size++;

	return RET_FIFO_OK;
}
