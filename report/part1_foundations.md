# Phần 1 – Khái niệm nền tảng

*Phạm Chí Nguyên – MSSV 25120397*

## 1.1. Kế thừa (Inheritance)

**Khái niệm.** Kế thừa cho phép một lớp con (derived class) nhận lại dữ liệu và hàm của lớp cha (base class), rồi thêm hoặc sửa hành vi của riêng nó. Trong C++:

```cpp
class Animal { public: void eat(); };
class Dog : public Animal { public: void bark(); };  // Dog có sẵn eat()
```

**Vấn đề nó giải quyết.** Hai lớp có phần chung thì không phải viết lại phần đó. Ngoài ra, kế thừa kết hợp với hàm ảo (`virtual`) cho phép đa hình (polymorphism): code dùng con trỏ `Animal*` mà vẫn gọi đúng hành vi của `Dog` hay `Cat`.

**Quan hệ IS-A.** Kế thừa công khai (`public`) mô hình hóa quan hệ "là một": `Dog` *là một* `Animal`. Phép thử thực tế: ở bất kỳ chỗ nào code đang dùng `Animal`, đưa `Dog` vào thì chương trình vẫn đúng. Nếu phép thử này sai thì quan hệ IS-A đó là giả [1][4].

**Ưu điểm:**
- Dùng lại code nhanh, ít dòng.
- Hỗ trợ đa hình, thêm lớp con mới mà code gọi không phải sửa.
- Mô hình dễ hiểu khi phân cấp thật sự tồn tại (`Shape` → `Circle`, `Rectangle`).

**Nhược điểm:**
- Quan hệ cố định lúc biên dịch (compile time). Một đối tượng `Dog` không thể đổi thành `Cat` khi đang chạy.
- Lớp con phụ thuộc chi tiết cài đặt của lớp cha. Sửa lớp cha có thể làm hỏng lớp con.
- C++ chỉ có một cây kế thừa cho mỗi hướng. Khi một lớp biến thiên theo nhiều chiều (ví dụ: cách di chuyển × cách tấn công), số lớp con tăng theo tích số.
- Dễ dùng sai, lấy kế thừa chỉ để "mượn" code dù quan hệ không phải IS-A [2].

## 1.2. Hợp thành (Composition)

**Khái niệm.** Một lớp chứa đối tượng của lớp khác làm thành viên, rồi giao việc (delegation) cho nó:

```cpp
class Engine { public: void start(); };
class Car {
    Engine engine;                       // Car CÓ một Engine
public:
    void start() { engine.start(); }     // giao việc cho Engine
};
```

**Khác kế thừa ở đâu.** Kế thừa nói "A là một B". Hợp thành nói "A có một B và nhờ B làm việc". `Car` không phải một `Engine`, và `Car` chỉ biết `Engine` qua các hàm công khai của nó, không đụng vào phần bên trong.

**Quan hệ HAS-A.** "Xe có động cơ", "nhân vật có vũ khí", "bộ xuất báo cáo có bộ định dạng". Khi mối quan hệ nghe tự nhiên hơn theo kiểu "có" hay "dùng" thì đó là dấu hiệu nên dùng hợp thành.

**Cách tái sử dụng code.** Thay vì thừa hưởng từ cha, lớp ngoài tái sử dụng bằng cách **giữ một đối tượng và gọi hàm của nó**. Nếu thành viên là con trỏ hay tham chiếu đến một interface (lớp trừu tượng), ta còn **thay được đối tượng bên trong lúc chạy**:

```cpp
class Character {
    std::unique_ptr<Weapon> weapon;      // trỏ tới interface Weapon
public:
    void setWeapon(std::unique_ptr<Weapon> w) { weapon = std::move(w); }
};
```

Cái giá phải trả: lớp ngoài phải viết hàm chuyển tiếp (forwarding function) cho từng hành vi muốn công khai. Kế thừa được các hàm này miễn phí [2].

## 1.3. Bảng so sánh

| Tiêu chí | Kế thừa | Hợp thành |
|---|---|---|
| **Code reuse** | Dùng lại bằng cách thừa hưởng toàn bộ hàm công khai và được bảo vệ của lớp cha, không cần viết lại gì. Nhanh, nhưng lấy cả những thứ lớp con không cần. | Dùng lại bằng cách gọi đối tượng bên trong, chỉ lấy đúng phần cần. Phải viết hàm chuyển tiếp, nên dài hơn. |
| **Coupling** | Chặt. Lớp con biết cấu trúc và cả cách làm việc của lớp cha (thành viên `protected`, thứ tự gọi hàm). Sửa cha là ảnh hưởng con. | Lỏng hơn. Lớp ngoài chỉ gọi qua interface công khai của thành viên. Cài đặt bên trong thay đổi mà giao diện giữ nguyên thì lớp ngoài không phải sửa. |
| **Flexibility** | Quan hệ cố định lúc biên dịch. Đã là `Dog` thì mãi là `Dog`, không đổi hành vi khi đang chạy. | Đổi được lúc chạy bằng cách gán thành viên khác (ví dụ `setWeapon`), vì thành viên chỉ là một con trỏ tới interface. |
| **Extensibility** | Thêm một lớp con là xong khi chỉ có **một** chiều biến đổi. Khi có hai chiều trở lên, số lớp tăng theo tích (3 × 3 = 9 lớp) và cây rối. | Mỗi chiều biến đổi là một thành phần riêng. Thêm biến thể mới ở chiều nào chỉ cần thêm 1 lớp ở chiều đó (3 + 3 = 6 lớp cho cả hai chiều). |
| **Maintainability** | Cây sâu thì muốn hiểu một hàm phải lần ngược nhiều tầng. Sửa lớp cha có thể phá lớp con ở xa (Fragile Base Class). | Mỗi lớp nhỏ, làm một việc, dễ đọc riêng từng cái. Đổi lại phải đọc thêm chỗ ráp các thành phần, và số lớp/file nhiều hơn. |
| **Testing** | Khó test lớp con riêng lẻ vì kéo theo cả lớp cha, kể cả phần cha cần tài nguyên nặng (file, mạng). | Dễ thay thành viên thật bằng đối tượng giả (mock/stub) để test riêng từng phần, vì thành viên được tiêm từ ngoài vào. |

## 1.4. Nguyên lý Composition over Inheritance

**Ý nghĩa.** Khi cần dùng lại code hoặc thêm khả năng cho một lớp, hãy nghĩ tới hợp thành trước. Chỉ chọn kế thừa khi quan hệ IS-A thực sự đúng và ổn định. Đây là một nguyên lý thiết kế được GoF nêu rõ: "Favor object composition over class inheritance" [1]. Sách Effective Java cũng có một mục riêng về nó [3].

**Vì sao được khuyến nghị.**
- Kế thừa cho kết nối rất chặt (cha-con) nhưng ít linh hoạt. Hợp thành cho kết nối lỏng và đổi được.
- Hợp thành che giấu chi tiết bên trong (encapsulation). Kế thừa làm lộ chi tiết lớp cha cho lớp con [1].
- Nhiều thiết kế thực tế có nhiều chiều biến đổi độc lập. Hợp thành xử lý tự nhiên hơn.

**Vấn đề nó giúp ngăn chặn.**
- Bùng nổ lớp con (subclass explosion).
- Lớp cơ sở dễ vỡ (Fragile Base Class).
- Quan hệ IS-A sai, ví dụ `Penguin` kế thừa `Bird` có hàm `fly()`, làm vi phạm nguyên lý thay thế Liskov (LSP) [4][5].
- Không đổi được hành vi lúc chạy.

**Có cấm dùng kế thừa không?** Không. Đây là lời khuyên ưu tiên (prefer), không phải lệnh cấm. Kế thừa vẫn đúng khi quan hệ IS-A thật sự, lớp cha được thiết kế để làm lớp cha, và lớp con giữ đúng hợp đồng của cha. Ví dụ điển hình là interface/lớp cơ sở trừu tượng cho đa hình (`Shape` với `area()`). Phần 4 sẽ bàn kỹ hơn khi nào kế thừa là lựa chọn tốt.

## Tài liệu trích dẫn trong phần này

Xem danh sách đầy đủ ở [references.md](references.md): [1] GoF, [2] Effective C++, [3] Effective Java, [4] C++ Core Guidelines, [5] Liskov & Wing.
