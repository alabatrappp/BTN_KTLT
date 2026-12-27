/*
 * File: morse.h
 * Công dụng: Khai báo hằng số, kiểu dữ liệu và nguyên mẫu hàm dùng chung
 *            cho chương trình chuyển đổi file Văn bản <-> Mã Morse (HW03).
 */
#ifndef MORSE_H
#define MORSE_H

#include <stdio.h>

/* Mở tệp đầu vào để đọc; báo lỗi ra stderr nếu không mở được. */
FILE *moTepVao(const char *tenTep);

/* Mở tệp đầu ra để ghi; nếu tệp đã tồn tại sẽ hỏi xác nhận ghi đè (y/n). */
FILE *moTepRa(const char *tenTep);

/* Nhận diện tệp là mã Morse (trả về 1) hay văn bản thường (trả về 0). */
int laFileMorse(FILE *fin);

/* Mã hóa nội dung từ tệp văn bản fin sang mã Morse ghi vào fout. */
void maHoaVanBan(FILE *fin, FILE *fout);

/* Giải mã nội dung từ tệp mã Morse fin sang văn bản thường ghi vào fout. */
void giaiMaMorse(FILE *fin, FILE *fout);

#endif