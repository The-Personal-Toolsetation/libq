/** ANCHOR - Định nghĩa FIFO (First-In-First-Out) cho hệ thống UEDP
 * @file fifo.h
 * @author Shang Huang
 * @version 0.1
 * @date 2026-04-16
 * @copyright MIT License
 * @attention Thư viện không có cơ chế khóa. Không dùng chung một FIFO giữa
 *            ISR và task, hoặc giữa hai task, khi chưa có bảo vệ bên ngoài
 */
#ifndef FIFO_H
#define FIFO_H

#include <stdbool.h>
#include <stdint.h>

// ANCHOR - Giá trị trả về khi thao tác thành công
#define RET_FIFO_OK (0x01)
// ANCHOR - Giá trị trả về khi thao tác thất bại
#define RET_FIFO_NG (0x00)

/** ANCHOR - Cấu trúc quản lý một FIFO
 * @attention Các trường là nội bộ thư viện, chỉ truy cập qua các hàm fifo_*
 */
typedef struct fifo_t {
	// ANCHOR - Vị trí ghi tiếp theo
	uint32_t tail_index;
	// ANCHOR - Vị trí của phần tử sẽ được lấy ra tiếp theo
	uint32_t head_index;
	// ANCHOR - Số phần tử đang được lưu trong FIFO
	uint32_t fill_size;
	// ANCHOR - Số phần tử tối đa FIFO có thể chứa
	uint32_t buffer_size;
	// ANCHOR - Kích thước mỗi phần tử, tính bằng byte
	uint32_t element_size;
	// ANCHOR - Vùng nhớ do người gọi cấp phát, lưu dữ liệu của FIFO
	void *buffer;
} fifo_t;

/** ANCHOR - Khởi tạo FIFO và xóa toàn bộ vùng nhớ buffer về 0
 * @attention Gọi lại trên FIFO đang dùng sẽ làm mất toàn bộ dữ liệu
 * @note Nếu fifo là NULL thì không làm gì. Nếu buffer là NULL, buffer_size
 *       hoặc element_size bằng 0, hoặc buffer_size * element_size vượt quá
 *       UINT32_MAX, FIFO bị xóa về 0 và ở trạng thái chưa khởi tạo
 * @param fifo: Con trỏ đến cấu trúc FIFO cần khởi tạo
 * @param buffer: Con trỏ đến vùng nhớ, phải có ít nhất
 *                buffer_size * element_size byte
 * @param buffer_size: Số phần tử tối đa của FIFO
 * @param element_size: Kích thước mỗi phần tử, tính bằng byte
 */
void fifo_init(fifo_t *fifo, void *buffer, uint32_t buffer_size,
               uint32_t element_size);

// ANCHOR - Trả về true nếu FIFO đã được khởi tạo, ngược lại false
bool fifo_isinit(fifo_t *fifo);

// ANCHOR - Trả về số phần tử đang lưu trong FIFO, 0 nếu fifo là NULL
uint32_t fifo_available(fifo_t *fifo);

// ANCHOR - Trả về true nếu FIFO rỗng hoặc fifo là NULL
bool fifo_is_empty(fifo_t *fifo);

// ANCHOR - Trả về true nếu FIFO đã khởi tạo và đã đầy
bool fifo_is_full(fifo_t *fifo);

/** ANCHOR - Thêm một phần tử vào cuối FIFO
 * @note Sao chép element_size byte từ data, FIFO không đổi nếu thất bại
 * @param fifo: Con trỏ đến cấu trúc FIFO cần thêm phần tử
 * @param data: Con trỏ đến dữ liệu cần thêm, phải có element_size byte
 * @return RET_FIFO_OK nếu thành công, RET_FIFO_NG nếu FIFO chưa khởi tạo,
 *         đã đầy hoặc data là NULL
 */
uint32_t fifo_put(fifo_t *fifo, void *data);

/** ANCHOR - Lấy phần tử ở đầu FIFO ra khỏi FIFO
 * @note Vùng nhớ của phần tử vừa lấy được xóa về 0, FIFO không đổi nếu thất
 *       bại
 * @param fifo: Con trỏ đến cấu trúc FIFO cần lấy phần tử
 * @param data: Con trỏ đến vùng nhớ nhận dữ liệu, phải có element_size byte
 * @return RET_FIFO_OK nếu thành công, RET_FIFO_NG nếu FIFO chưa khởi tạo,
 *         rỗng hoặc data là NULL
 */
uint32_t fifo_get(fifo_t *fifo, void *data);

/** ANCHOR - Thêm một phần tử vào đầu FIFO, fifo_get sẽ lấy phần tử này trước
 * @note Sao chép element_size byte từ data, FIFO không đổi nếu thất bại
 * @param fifo: Con trỏ đến cấu trúc FIFO cần thêm phần tử
 * @param data: Con trỏ đến dữ liệu cần thêm, phải có element_size byte
 * @return RET_FIFO_OK nếu thành công, RET_FIFO_NG nếu FIFO chưa khởi tạo,
 *         đã đầy hoặc data là NULL
 */
uint32_t fifo_put_head(fifo_t *fifo, void *data);

#endif // FIFO_H
