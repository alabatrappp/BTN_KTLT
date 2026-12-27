/*
 * File: morse.c
 * Công dụng: Cài đặt bảng mã Morse chuẩn và toàn bộ các hàm xử lý tệp,
 *            nhận dạng loại file, mã hóa Văn bản -> Morse và giải mã Morse -> Văn bản.
 */
#include "morse.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char kyTu;
    const char *ma;
} BangMorse;

/* Bảng mã Morse chuẩn theo đề bài: chữ cái (a-z), chữ số (0-9) và 5 dấu câu */
static const BangMorse BANG_MORSE[] = {
    {'a', ".-"},     {'b', "-..."},   {'c', "-.-."},   {'d', "-.."},
    {'e', "."},      {'f', "..-."},   {'g', "--."},    {'h', "...."},
    {'i', ".."},     {'j', ".---"},   {'k', "-.-"},    {'l', ".-.."},
    {'m', "--"},     {'n', "-."},     {'o', "---"},    {'p', ".--."},
    {'q', "--.-"},   {'r', ".-."},    {'s', "..."},    {'t', "-"},
    {'u', "..-"},    {'v', "...-"},   {'w', ".--"},    {'x', "-..-"},
    {'y', "-.--"},   {'z', "--.."},
    {'0', "-----"},  {'1', ".----"},  {'2', "..---"},  {'3', "...--"},
    {'4', "....-"},  {'5', "....."},  {'6', "-...."},  {'7', "--..."},
    {'8', "---.."},  {'9', "----."},
    {'.', ".-.-.-"}, {',', "--..--"}, {'?', "..--.."}, {':', "---..."},
    {'-', "-....-"}
};

static const size_t SO_LUONG_MA = sizeof(BANG_MORSE) / sizeof(BANG_MORSE[0]);

/*
 * Mục đích: Tra một ký tự văn bản sang chuỗi mã Morse tương ứng.
 * Đầu vào:  c - ký tự cần chuyển đổi (không phân biệt hoa/thường).
 * Đầu ra:   Con trỏ tới chuỗi mã Morse; trả về NULL nếu không tìm thấy.
 */
static const char *traKyTuSangMorse(char c) {
    c = (char)tolower((unsigned char)c);
    for (size_t i = 0; i < SO_LUONG_MA; i++) {
        if (BANG_MORSE[i].kyTu == c) {
            return BANG_MORSE[i].ma;
        }
    }
    return NULL;
}

/*
 * Mục đích: Tra một chuỗi mã Morse sang ký tự văn bản tương ứng.
 *           Riêng mã lỗi "........" (8 dấu chấm) được dịch thành '#'.
 * Đầu vào:  ma - chuỗi ký tự chỉ gồm '.' và '-'.
 * Đầu ra:   Ký tự thường tương ứng (hoặc '#'); trả về '\0' nếu mã không hợp lệ.
 */
static char traMorseSangKyTu(const char *ma) {
    if (strcmp(ma, "........") == 0) {
        return '#';
    }
    for (size_t i = 0; i < SO_LUONG_MA; i++) {
        if (strcmp(BANG_MORSE[i].ma, ma) == 0) {
            return BANG_MORSE[i].kyTu;
        }
    }
    return '\0';
}

/*
 * Mục đích: Mở tệp đầu vào ở chế độ đọc và báo lỗi nếu không mở được.
 * Đầu vào:  tenTep - đường dẫn/tên tệp đầu vào.
 * Đầu ra:   Con trỏ FILE* đã mở; trả về NULL nếu mở thất bại.
 */
FILE *moTepVao(const char *tenTep) {
    FILE *fin = fopen(tenTep, "r");
    if (fin == NULL) {
        fprintf(stderr, "Error: %s could not be opened.\n", tenTep);
        return NULL;
    }
    return fin;
}

/*
 * Mục đích: Kiểm tra tệp đầu ra đã tồn tại chưa; nếu có thì hỏi người dùng ghi đè (y/n).
 * Đầu vào:  tenTep - đường dẫn/tên tệp đầu ra.
 * Đầu ra:   Con trỏ FILE* mở để ghi; trả về NULL nếu người dùng từ chối hoặc lỗi mở tệp.
 */
FILE *moTepRa(const char *tenTep) {
    FILE *check = fopen(tenTep, "r");
    if (check != NULL) {
        fclose(check);
        printf("Warning: %s already exists. Do you wish to overwrite (y,n)? ", tenTep);
        char traLoi[16];
        if (fgets(traLoi, sizeof(traLoi), stdin) == NULL ||
            (traLoi[0] != 'y' && traLoi[0] != 'Y')) {
            return NULL;
        }
    }

    FILE *fout = fopen(tenTep, "w");
    if (fout == NULL) {
        fprintf(stderr, "Error: %s could not be opened.\n", tenTep);
        return NULL;
    }
    return fout;
}

/*
 * Mục đích: Nhận diện tệp đầu vào là tệp Mã Morse hay Văn bản thường,
 *           sau đó đưa con trỏ đọc về lại đầu tệp bằng rewind().
 * Đầu vào:  fin - con trỏ tệp đầu vào đang mở.
 * Đầu ra:   1 nếu là tệp Morse (chỉ gồm '.', '-', '/', whitespace và có ít nhất '.' hoặc '-');
 *           0 nếu là tệp văn bản thường.
 */
int laFileMorse(FILE *fin) {
    int c;
    int coDauChamGach = 0;
    int laMorse = 1;

    while ((c = fgetc(fin)) != EOF) {
        if (c == '.' || c == '-') {
            coDauChamGach = 1;
        } else if (c == '/' || isspace((unsigned char)c)) {
            /* Hợp lệ trong tệp mã Morse */
        } else {
            laMorse = 0;
            break;
        }
    }

    rewind(fin);
    return (laMorse && coDauChamGach);
}

/*
 * Mục đích: Chuyển đổi tệp Văn bản sang Mã Morse (đọc từng ký tự nên không giới hạn độ dài dòng).
 *           Bỏ qua ký tự không hợp lệ (kể cả '#') và in thông báo lỗi kèm số dòng.
 * Đầu vào:  fin - tệp nguồn văn bản; fout - tệp đích mã Morse.
 * Đầu ra:   Ghi kết quả mã Morse vào fout; lỗi ghi ra stderr.
 */
void maHoaVanBan(FILE *fin, FILE *fout) {
    int c;
    int soDong = 1;
    int dauDong = 1;
    int canDauCachTu = 0;

    while ((c = fgetc(fin)) != EOF) {
        if (c == '\r') {
            continue;
        }

        if (c == '\n') {
            fputc('\n', fout);
            soDong++;
            dauDong = 1;
            canDauCachTu = 0;
            continue;
        }

        if (c == ' ' || c == '\t') {
            if (!dauDong) {
                canDauCachTu = 1;
            }
            continue;
        }

        const char *ma = traKyTuSangMorse((char)c);
        if (ma == NULL) {
            fprintf(stderr, "Error: Unrecognised character %c on line %d.\n", c, soDong);
            continue;
        }

        if (canDauCachTu) {
            fprintf(fout, " / ");
            canDauCachTu = 0;
        } else if (!dauDong) {
            fputc(' ', fout);
        }

        fprintf(fout, "%s", ma);
        dauDong = 0;
    }
}

/*
 * Mục đích: Chuyển đổi tệp Mã Morse sang Văn bản (đọc từng ký tự nên không giới hạn độ dài dòng).
 *           Mã lỗi "........" -> '#'. Mã không hợp lệ -> ghi '*' và in thông báo lỗi kèm số dòng.
 * Đầu vào:  fin - tệp nguồn mã Morse; fout - tệp đích văn bản.
 * Đầu ra:   Ghi kết quả văn bản chữ thường vào fout; lỗi ghi ra stderr.
 */
void giaiMaMorse(FILE *fin, FILE *fout) {
    int c;
    int soDong = 1;
    char token[64];
    size_t len = 0;

    while ((c = fgetc(fin)) != EOF) {
        if (c == '.' || c == '-') {
            if (len < sizeof(token) - 1) {
                token[len++] = (char)c;
            }
            continue;
        }

        /* Kết thúc một cụm mã Morse nếu bộ đệm đang chứa ký tự */
        if (len > 0) {
            token[len] = '\0';
            char kyTu = traMorseSangKyTu(token);
            if (kyTu != '\0') {
                fputc(kyTu, fout);
            } else {
                fputc('*', fout);
                fprintf(stderr, "Error: Invalid Morse code %s on line %d.\n", token, soDong);
            }
            len = 0;
        }

        if (c == '/') {
            fputc(' ', fout);
        } else if (c == '\n') {
            fputc('\n', fout);
            soDong++;
        }
    }

    /* Xử lý cụm mã Morse cuối cùng nếu tệp không kết thúc bằng '\n' */
    if (len > 0) {
        token[len] = '\0';
        char kyTu = traMorseSangKyTu(token);
        if (kyTu != '\0') {
            fputc(kyTu, fout);
        } else {
            fputc('*', fout);
            fprintf(stderr, "Error: Invalid Morse code %s on line %d.\n", token, soDong);
        }
    }
}