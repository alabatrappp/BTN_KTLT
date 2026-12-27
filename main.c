/*
 * File: main.c
 * Công dụng: Nhận đối số dòng lệnh, điều phối quá trình mở, nhận dạng,
 *            chuyển đổi và đóng file cho chương trình HW03 (Text <-> Morse).
 */
#include "morse.h"
#include <stdio.h>

/*
 * Mục đích: Hàm chính điều phối toàn bộ chương trình chuyển đổi mã Morse:
 *           kiểm tra đối số dòng lệnh, mở tệp, nhận diện loại tệp,
 *           gọi hàm mã hóa/giải mã tương ứng và đóng tệp an toàn.
 * Đầu vào:  argc - số lượng đối số dòng lệnh; argv - mảng chuỗi đối số.
 * Đầu ra:   Trả về 0 nếu thành công, trả về 1 nếu có lỗi đối số hoặc mở tệp.
 */
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: morse <input file> <output file>\n");
        return 1;
    }

    FILE *fin = moTepVao(argv[1]);
    if (fin == NULL) {
        return 1;
    }

    FILE *fout = moTepRa(argv[2]);
    if (fout == NULL) {
        fclose(fin);
        return 1;
    }

    if (laFileMorse(fin)) {
        giaiMaMorse(fin, fout);
    } else {
        maHoaVanBan(fin, fout);
    }

    fclose(fin);
    fclose(fout);
    return 0;
}