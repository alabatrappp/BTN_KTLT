# BTN_KTLT
Chuyển đổi file dữ liệu sang dạng Morse code và ngược lại.
# HW03 - Morse Code Converter

Chương trình chuyển đổi hai chiều giữa **văn bản (Text)** và **mã Morse** viết bằng ngôn ngữ C.

## Cấu trúc thư mục
- `main.c`: Hàm chính xử lý đối số dòng lệnh, kiểm tra file và điều hướng luồng chương trình.
- `morse.c`: Cài đặt các hàm mã hóa, giải mã và kiểm tra lỗi.
- `morse.h`: Khai báo hằng số và nguyên mẫu hàm.

## Biên dịch
Sử dụng trình biên dịch GCC:
```bash
gcc -Wall -Wextra main.c morse.c -o morse
```

## Sơ đồ thiết kế Top-Down
![Sơ đồ thiết kế Top-Down](BTN.drawio.png)
```text
argc, argv (tên 2 file)
   │
   ▼
main()
   ├──▶ moTepVao(argv[1]) ──▶ fin (file đọc)
   ├──▶ moTepRa(argv[2])  ──▶ fout (file ghi, nếu có rồi thì hỏi y/n)
   │
   ▼
laFileMorse(fin) ──(rewind)──▶ trả về 1 (Morse) hoặc 0 (Text)
   │
   ├── [ = 1 ] ──▶ giaiMaMorse(fin, fout)
   │                  ├──▶ traMorseSangKyTu() (mã "........" ──▶ '#')
   │                  └──▶ mã sai ──▶ ghi '*' vào fout + báo lỗi stderr
   │
   └── [ = 0 ] ──▶ maHoaVanBan(fin, fout)
                      ├──▶ traKyTuSangMorse() (chữ hoa ──▶ chữ thường)
                      └──▶ ký tự lạ ──▶ bỏ qua + báo lỗi stderr
   │
   ▼
fclose(fin), fclose(fout) ──▶ kết thúc (return 0)
```

## Flowchart
<p align="center">
  <img src="Flowchart.drawio.png" alt="Flowchart" width="500">
</p>
