/*
 * File: main.c
 * Công dụng: Nhận đối số dòng lệnh, điều phối quá trình mở, nhận dạng,
 *            chuyển đổi và đóng file cho chương trình HW03 (Text <-> Morse).
 */
#include "morse.h"
#include <stdlib.h>

/*
 * Hàm: main
 * Chức năng: Nhận tên file từ dòng lệnh, điều phối quá trình mở, nhận dạng, dịch và đóng file.
 * Đầu vào: argc - số lượng đối số; argv - mảng chuỗi đối số (argv[1]: vào, argv[2]: ra).
 * Đầu ra: EXIT_SUCCESS (0) nếu hoàn tất/hủy an toàn, EXIT_FAILURE (1) nếu có lỗi.
 */
int main(int argc, char **argv) {
    /* 1. Kiểm tra đúng cú pháp 3 đối số: morse <input> <output> */
    if (argc != SO_DOI_SO_HOP_LE) {
        fprintf(stderr, "Usage: morse <input file> <output file>\n");
        return EXIT_FAILURE;
    }

    /* 2. Mở file đầu vào */
    FILE *vao = moTepVao(argv[1]);
    if (!vao) {
        return EXIT_FAILURE;
    }

    /* 3. Nhận dạng file là MORSE hay VAN_BAN */
    LoaiTep loai = nhanDangTep(vao);
    if (loai == LOI_DOC) {
        fclose(vao);
        return EXIT_FAILURE;
    }

    /* 4. Kiểm tra ghi đè và mở file đầu ra */
    int huy = 0;
    FILE *ra = chuanBiTepRa(argv[2], &huy);
    if (!ra) {
        fclose(vao);
        return huy ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    /* 5. Chuyển đổi theo đúng loại file */
    int thanhCong = (loai == MORSE) ? giaiMaMorse(vao, ra) : maHoaVanBan(vao, ra);

    /* 6. Đóng cả 2 file (kiểm tra thêm lỗi xả bộ đệm khi đóng file ghi) */
    if (fclose(ra) != 0) {
        thanhCong = THAT_BAI;
    }
    fclose(vao);

    return thanhCong ? EXIT_SUCCESS : EXIT_FAILURE;
}
