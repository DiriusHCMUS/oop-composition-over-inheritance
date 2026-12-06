# Composition over Inheritance (C++)

Bài tập lớn môn Lập trình Hướng đối tượng (OOP) – **Phạm Chí Nguyên – MSSV 25120397**

Kho lưu trữ này chứa toàn bộ mã nguồn C++14, sơ đồ lớp Mermaid và kết quả chạy thực tế minh họa cho nguyên lý **Ưu tiên Hợp thành hơn Kế thừa (Composition over Inheritance)** qua 3 ví dụ thực tế (Phần 2), bài toán tái cấu trúc sâu (Phần 3) và các ví dụ minh họa sự đánh đổi / SOLID (Phần 4).

## Cấu trúc thư mục

```text
├── README.md
├── diagrams/
│   ├── part2_ex1_robot_cleaner.md      # Sơ đồ lớp Ví dụ 1 (Kế thừa vs Hợp thành)
│   ├── part2_ex2_payment.md            # Sơ đồ lớp Ví dụ 2 (Kế thừa vs Hợp thành)
│   ├── part2_ex3_report_export.md      # Sơ đồ lớp Ví dụ 3 (Kế thừa vs Hợp thành)
│   ├── part3_before_inheritance.md     # Sơ đồ lớp Phần 3 (Trước Refactor)
│   └── part3_after_composition.md      # Sơ đồ lớp Phần 3 (Sau Refactor)
├── output/                             # Kết quả console chạy thật của cả 9 chương trình
└── src/
    ├── part2/
    │   ├── ex1_robot_cleaner/          # Ví dụ 1 (IoT - tự nghĩ): Robot hút bụi
    │   ├── ex2_payment/                # Ví dụ 2 (TMĐT): Hệ thống thanh toán
    │   └── ex3_report_export/          # Ví dụ 3 (Tài liệu - tự nghĩ): Xuất báo cáo
    ├── part3/
    │   ├── before_inheritance.cpp      # Trước Refactor: Nhân vật game (Kế thừa + Test FAIL)
    │   └── after_composition.cpp       # Sau Refactor: Nhân vật game (Hợp thành + Test PASS)
    └── part4/
        └── snippets.cpp                # Minh họa IS-A phù hợp, OCP và DIP (có MockLogger)
```

## Yêu cầu môi trường

- Trình biên dịch `g++` hỗ trợ chuẩn **C++14** trở lên (ví dụ MinGW-w64 trên Windows hoặc GCC trên Linux/macOS).
- Không sử dụng thư viện ngoài (chỉ dùng C++ Standard Library).

## Cách biên dịch và chạy từng chương trình

### Phần 2 – Ví dụ 1: Robot hút bụi
```powershell
g++ -std=c++14 -Wall -Wextra src/part2/ex1_robot_cleaner/inheritance.cpp -o ex1_inh.exe
.\ex1_inh.exe

g++ -std=c++14 -Wall -Wextra src/part2/ex1_robot_cleaner/composition.cpp -o ex1_comp.exe
.\ex1_comp.exe
```

### Phần 2 – Ví dụ 2: Hệ thống thanh toán
```powershell
g++ -std=c++14 -Wall -Wextra src/part2/ex2_payment/inheritance.cpp -o ex2_inh.exe
.\ex2_inh.exe

g++ -std=c++14 -Wall -Wextra src/part2/ex2_payment/composition.cpp -o ex2_comp.exe
.\ex2_comp.exe
```

### Phần 2 – Ví dụ 3: Hệ thống xuất báo cáo
```powershell
g++ -std=c++14 -Wall -Wextra src/part2/ex3_report_export/inheritance.cpp -o ex3_inh.exe
.\ex3_inh.exe

g++ -std=c++14 -Wall -Wextra src/part2/ex3_report_export/composition.cpp -o ex3_comp.exe
.\ex3_comp.exe
```

### Phần 3 – Vấn đề thiết kế & Refactoring (Nhân vật game)
```powershell
# Trước khi Refactor (Kế thừa có vấn đề + bằng chứng lỗi)
g++ -std=c++14 -Wall -Wextra src/part3/before_inheritance.cpp -o part3_before.exe
.\part3_before.exe

# Sau khi Refactor (Hợp thành + kiểm thử PASS)
g++ -std=c++14 -Wall -Wextra src/part3/after_composition.cpp -o part3_after.exe
.\part3_after.exe
```

### Phần 4 – Minh họa Trade-offs, IS-A, OCP và DIP
```powershell
g++ -std=c++14 -Wall -Wextra src/part4/snippets.cpp -o part4_snippets.exe
.\part4_snippets.exe
```

## Tiến độ hoàn thành (7 ngày)

- [x] Ngày 1 – Khởi tạo repo, `README.md`, Phần 1: Khái niệm nền tảng
- [x] Ngày 2 – Phần 2: Ví dụ 1 (Robot hút bụi)
- [x] Ngày 3 – Phần 2: Ví dụ 2 (Thanh toán), Ví dụ 3 (Xuất báo cáo)
- [x] Ngày 4 – Phần 3: Phân tích 3 vấn đề thiết kế & code Kế thừa lỗi
- [x] Ngày 5 – Phần 3: Refactor sang Hợp thành, sơ đồ trước/sau & đánh giá trade-offs
- [x] Ngày 6 – Phần 4: Tư duy phản biện, Strategy/Decorator, OCP/DIP
- [x] Ngày 7 – Phần 5 (tự viết), hoàn thiện tài liệu tham khảo, rà soát toàn bộ mã nguồn & `README.md`
