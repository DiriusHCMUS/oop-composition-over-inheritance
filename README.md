# Composition over Inheritance (C++)

Bài tập lớn OOP – **Phạm Chí Nguyên – MSSV 25120397**

## Cấu trúc

```
src/       Mã nguồn C++ (part2, part3, part4)
diagrams/  Sơ đồ lớp Mermaid
output/    Kết quả console chạy thật
```

## Cách biên dịch và chạy

Chỉ cần `g++` (chuẩn C++14 trở lên), không cần thư viện ngoài.

### Phần 2 – Ví dụ 1: Robot hút bụi
```powershell
# Phiên bản Kế thừa
g++ -std=c++14 -Wall -Wextra src/part2/ex1_robot_cleaner/inheritance.cpp -o ex1_inh.exe
.\ex1_inh.exe

# Phiên bản Hợp thành
g++ -std=c++14 -Wall -Wextra src/part2/ex1_robot_cleaner/composition.cpp -o ex1_comp.exe
.\ex1_comp.exe
```

### Phần 2 – Ví dụ 2: Hệ thống thanh toán
```powershell
# Phiên bản Kế thừa
g++ -std=c++14 -Wall -Wextra src/part2/ex2_payment/inheritance.cpp -o ex2_inh.exe
.\ex2_inh.exe

# Phiên bản Hợp thành
g++ -std=c++14 -Wall -Wextra src/part2/ex2_payment/composition.cpp -o ex2_comp.exe
.\ex2_comp.exe
```

### Phần 2 – Ví dụ 3: Hệ thống xuất báo cáo
```powershell
# Phiên bản Kế thừa
g++ -std=c++14 -Wall -Wextra src/part2/ex3_report_export/inheritance.cpp -o ex3_inh.exe
.\ex3_inh.exe

# Phiên bản Hợp thành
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

## Tiến độ

- [x] Ngày 1 – Phần 1: Khái niệm nền tảng
- [x] Ngày 2 – Phần 2: Ví dụ 1 (Robot hút bụi)
- [x] Ngày 3 – Phần 2: Ví dụ 2 (Thanh toán), Ví dụ 3 (Xuất báo cáo)
- [x] Ngày 4 – Phần 3: phân tích vấn đề, code kế thừa lỗi
- [x] Ngày 5 – Phần 3: refactor bằng hợp thành
- [x] Ngày 6 – Phần 4: trade-offs
- [ ] Ngày 7 – Phần 5, tài liệu tham khảo, hoàn thiện
