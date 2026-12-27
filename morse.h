/*
 * File: morse.h
 * Công dụng: Khai báo hằng số, kiểu dữ liệu và nguyên mẫu hàm dùng chung
 *            cho chương trình chuyển đổi file Văn bản <-> Mã Morse (HW03).
 */
#ifndef MORSE_H
#define MORSE_H

#include <stdio.h>

/* Các hằng số tránh sử dụng giá trị hằng trực tiếp (magic numbers) */
#define SO_DOI_SO_HOP_LE    3
#define KICH_THUOC_TRA_LOI  8
#define SUC_CHUA_KHOI_TAO   16
#define DONG_BAT_DAU        1
#define THANH_CONG          1
#define THAT_BAI            0

/* Cấu trúc lưu một cặp ký tự thường và chuỗi mã Morse tương ứng */
typedef struct {
    char kyTu;
    const char *ma;
} CapMorse;

/* Các loại file có thể gặp sau khi đọc kiểm tra file đầu vào */
typedef enum {
    VAN_BAN,
    MORSE,
    LOI_DOC
} LoaiTep;

/* Mở file đầu vào ở chế độ đọc */
FILE *moTepVao(const char *ten);

/* Kiểm tra nội dung file là VAN_BAN hay MORSE và đưa con trỏ về đầu file */
LoaiTep nhanDangTep(FILE *vao);

/* Kiểm tra file đầu ra đã tồn tại chưa (hỏi y/n) và mở file để ghi */
FILE *chuanBiTepRa(const char *ten, int *huy);

/* Chuyển 1 ký tự thường sang chuỗi mã Morse */
const char *doiKyTuSangMorse(int c);

/* Chuyển 1 chuỗi mã Morse sang ký tự (trả '#' nếu là 8 dấu chấm) */
int doiMorseSangKyTu(const char *ma);

/* Mã hóa file văn bản sang file Morse */
int maHoaVanBan(FILE *vao, FILE *ra);

/* Giải mã file Morse sang file văn bản */
int giaiMaMorse(FILE *vao, FILE *ra);

#endif
