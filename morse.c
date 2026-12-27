/*
 * File: morse.c
 * Công dụng: Cài đặt bảng mã Morse chuẩn và toàn bộ các hàm xử lý tệp,
 *            nhận dạng loại file, mã hóa Văn bản -> Morse và giải mã Morse -> Văn bản.
 */
#include "morse.h"
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Bảng mã Morse chuẩn (chữ thường, chữ số 0-9 và các dấu câu theo đề bài) */
static const CapMorse bangMorse[] = {
    {'a', ".-"},   {'b', "-..."}, {'c', "-.-."}, {'d', "-.."},  {'e', "."},
    {'f', "..-."}, {'g', "--."},  {'h', "...."}, {'i', ".."},   {'j', ".---"},
    {'k', "-.-"},  {'l', ".-.."}, {'m', "--"},   {'n', "-."},   {'o', "---"},
    {'p', ".--."}, {'q', "--.-"}, {'r', ".-."},  {'s', "..."},  {'t', "-"},
    {'u', "..-"},  {'v', "...-"}, {'w', ".--"},  {'x', "-..-"}, {'y', "-.--"},
    {'z', "--.."}, {'0', "-----"}, {'1', ".----"}, {'2', "..---"},
    {'3', "...--"}, {'4', "....-"}, {'5', "....."}, {'6', "-...."},
    {'7', "--..."}, {'8', "---.."}, {'9', "----."}, {'.', ".-.-.-"},
    {',', "--..--"}, {'?', "..--.."}, {':', "---..."}, {'-', "-....-"}
};

static const size_t soCap = sizeof(bangMorse) / sizeof(bangMorse[0]);

/*
 * Hàm: moTepVao
 * Chức năng: Mở file đầu vào để đọc.
 * Đầu vào: ten - đường dẫn/tên file đầu vào.
 * Đầu ra: Con trỏ FILE đã mở, hoặc NULL nếu thất bại (có in lỗi ra stderr).
 */
FILE *moTepVao(const char *ten) {
    /* Mở chế độ "rb" để xử lý đồng nhất ký tự xuống dòng giữa Windows và Linux */
    FILE *tep = fopen(ten, "rb");
    if (!tep) {
        fprintf(stderr, "Error: %s could not be opened.\n", ten);
    }
    return tep;
}

/*
 * Hàm: nhanDangTep
 * Chức năng: Quét toàn bộ file để phân loại MORSE hay VAN_BAN, sau đó tua về đầu file.
 * Đầu vào: vao - con trỏ file đầu vào đã mở.
 * Đầu ra: MORSE, VAN_BAN, hoặc LOI_DOC nếu đọc/tua file thất bại.
 */
LoaiTep nhanDangTep(FILE *vao) {
    LoaiTep loai = MORSE;
    int c;

    while ((c = fgetc(vao)) != EOF) {
        /* Nếu gặp bất kỳ ký tự nào khác '.', '-', '/' và khoảng trắng -> là file VAN_BAN */
        if (c != '.' && c != '-' && c != '/' && !isspace((unsigned char)c)) {
            loai = VAN_BAN;
            break;
        }
    }

    /* Kiểm tra lỗi đọc và đưa vị trí đọc về lại đầu file */
    if (ferror(vao) || fseek(vao, 0, SEEK_SET) != 0) {
        return LOI_DOC;
    }
    return loai;
}

/*
 * Hàm: chuanBiTepRa
 * Chức năng: Kiểm tra file đầu ra đã tồn tại chưa; nếu có thì hỏi ghi đè (y,n) rồi mở để ghi.
 * Đầu vào: ten - tên file đầu ra; huy - con trỏ cờ báo người dùng từ chối ghi đè.
 * Đầu ra: Con trỏ FILE mở để ghi, hoặc NULL (nếu lỗi hoặc hủy).
 */
FILE *chuanBiTepRa(const char *ten, int *huy) {
    *huy = 0;

    /* Mở thử ở chế độ "r": nếu != NULL nghĩa là file đã tồn tại */
    FILE *kiemTra = fopen(ten, "r");
    if (kiemTra != NULL) {
        fclose(kiemTra);
        char traLoi[KICH_THUOC_TRA_LOI];
        printf("Warning: %s already exists. Do you wish to overwrite (y,n)? ", ten);
        fflush(stdout); /* Đảm bảo câu hỏi được in ra ngay trước khi chờ nhập */

        /* Đọc bằng fgets để tránh kẹt ký tự thừa trong bộ đệm */
        if (!fgets(traLoi, sizeof(traLoi), stdin) ||
            (strcmp(traLoi, "y\n") != 0 && strcmp(traLoi, "y") != 0 &&
             strcmp(traLoi, "Y\n") != 0 && strcmp(traLoi, "Y") != 0)) {
            *huy = 1;
            return NULL;
        }
    }

    FILE *tep = fopen(ten, "w");
    if (!tep) {
        fprintf(stderr, "Error: %s could not be opened.\n", ten);
    }
    return tep;
}

/*
 * Hàm: doiKyTuSangMorse
 * Chức năng: Tìm chuỗi mã Morse tương ứng với 1 ký tự thường trong bảng.
 * Đầu vào: c - ký tự đã được chuyển về chữ thường.
 * Đầu ra: Con trỏ chuỗi mã Morse, hoặc NULL nếu không tồn tại (kể cả '#').
 */
const char *doiKyTuSangMorse(int c) {
    for (size_t i = 0; i < soCap; ++i) {
        if (bangMorse[i].kyTu == c) {
            return bangMorse[i].ma;
        }
    }
    return NULL;
}

/*
 * Hàm: doiMorseSangKyTu
 * Chức năng: Tìm ký tự tương ứng với 1 cụm mã Morse trọn vẹn.
 * Đầu vào: ma - chuỗi các dấu '.' và '-' đã kết thúc bằng '\0'.
 * Đầu ra: Ký tự hợp lệ ('#' cho 8 dấu chấm), hoặc EOF nếu mã sai.
 */
int doiMorseSangKyTu(const char *ma) {
    if (strcmp(ma, "........") == 0) {
        return '#';
    }
    for (size_t i = 0; i < soCap; ++i) {
        if (strcmp(bangMorse[i].ma, ma) == 0) {
            return bangMorse[i].kyTu;
        }
    }
    return EOF;
}

/*
 * Hàm: maHoaVanBan
 * Chức năng: Đọc từng ký tự từ file văn bản (dòng dài vô hạn), ghi mã Morse sang file đích.
 * Đầu vào: vao - file văn bản nguồn; ra - file Morse đích.
 * Đầu ra: THANH_CONG (1) nếu thành công, THAT_BAI (0) nếu gặp lỗi đọc/ghi.
 */
int maHoaVanBan(FILE *vao, FILE *ra) {
    size_t dong = DONG_BAT_DAU;
    int daGhi = 0;   /* Đánh dấu đã ghi ít nhất 1 mã trên dòng hiện tại */
    int sangTu = 0;  /* Đánh dấu vừa gặp khoảng trắng giữa 2 từ */
    int c;

    while ((c = fgetc(vao)) != EOF) {
        if (c == '\n') {
            if (fputc('\n', ra) == EOF) return THAT_BAI;
            ++dong;
            daGhi = 0;
            sangTu = 0;
        } else if (isspace((unsigned char)c)) {
            /* Chỉ đánh dấu chuyển từ nếu trước đó đã có chữ trên dòng */
            sangTu = daGhi;
        } else {
            const char *ma = doiKyTuSangMorse(tolower((unsigned char)c));
            if (!ma) {
                /* Ký tự không có trong bảng (bao gồm '#') -> bỏ qua & báo lỗi theo dòng */
                fprintf(stderr, "Error: Unrecognised character %c on line %lu.\n", c, (unsigned long)dong);
                continue;
            }
            /* Giữa 2 từ chèn " / ", giữa 2 chữ cái trong cùng 1 từ chèn " " */
            if (daGhi && fputs(sangTu ? " / " : " ", ra) == EOF) return THAT_BAI;
            if (fputs(ma, ra) == EOF) return THAT_BAI;
            daGhi = 1;
            sangTu = 0;
        }
    }
    return !ferror(vao);
}

/*
 * Hàm: giaiMaMorse
 * Chức năng: Đọc từng cụm Morse (cấp phát động bằng realloc) và ghi văn bản sang file đích.
 * Đầu vào: vao - file Morse nguồn; ra - file văn bản đích.
 * Đầu ra: THANH_CONG (1) nếu thành công, THAT_BAI (0) nếu hết bộ nhớ hoặc lỗi đọc/ghi.
 */
int giaiMaMorse(FILE *vao, FILE *ra) {
    size_t dong = DONG_BAT_DAU;
    size_t dai = 0;
    size_t sucChua = 0;
    char *cum = NULL; /* Bộ đệm động gom các dấu '.' và '-' của 1 mã Morse */
    int daGhi = 0;
    int sangTu = 0;
    int thanhCong = THAT_BAI;

    for (;;) {
        int c = fgetc(vao);
        if (c == EOF && ferror(vao)) break;

        if (c == '.' || c == '-') {
            /* Mở rộng bộ đệm gấp đôi khi sắp đầy (chừa 1 chỗ cho '\0') */
            if (dai + 1 >= sucChua) {
                if (sucChua > SIZE_MAX / 2) break;
                size_t moi = sucChua ? sucChua * 2 : SUC_CHUA_KHOI_TAO;
                char *vungMoi = realloc(cum, moi);
                if (!vungMoi) break;
                cum = vungMoi;
                sucChua = moi;
            }
            cum[dai++] = (char)c;
            continue;
        }

        /* Gặp ký tự ngăn cách (' ', '/', '\n' hoặc EOF) -> dịch cụm đang có */
        if (dai > 0) {
            cum[dai] = '\0';
            int kyTu = doiMorseSangKyTu(cum);
            if (kyTu == EOF) {
               fprintf(stderr, "Error: Invalid Morse code %s on line %lu.\n", cum, (unsigned long)dong);
                kyTu = '*';
            }
            if (sangTu && fputc(' ', ra) == EOF) break;
            if (fputc(kyTu, ra) == EOF) break;
            dai = 0;
            daGhi = 1;
            sangTu = 0;
        }

        if (c == EOF) {
            thanhCong = THANH_CONG;
            break;
        }
        if (c == '/') {
            sangTu = daGhi;
        }
        if (c == '\n') {
            if (fputc('\n', ra) == EOF) break;
            ++dong;
            daGhi = 0;
            sangTu = 0;
        }
    }

    free(cum); /* Giải phóng bộ nhớ động trước khi thoát hàm */
    return thanhCong;
}
