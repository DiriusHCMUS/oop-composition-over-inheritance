// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 2 - Vi du 2: He thong thanh toan (Ke thua)

#include <iomanip>
#include <iostream>
#include <string>

// Lop cha truu tuong cho moi phuong thuc thanh toan
class Payment {
public:
    virtual ~Payment() = default;
    virtual double calculateFee(double amount) const = 0;
    virtual void process(double amount) const = 0;
};

// The tin dung thong thuong: phi 2%
class CreditCardPayment : public Payment {
public:
    double calculateFee(double amount) const override {
        return amount * 0.02;
    }

    void process(double amount) const override {
        double fee = calculateFee(amount);
        std::cout << "[The tin dung] Tien hang: " << amount
                  << " VND | Phi: " << fee
                  << " VND | Tong thu: " << (amount + fee) << " VND\n";
    }
};

// Khi san co chinh sach "Khach VIP duoc mien phi the tin dung",
// ban ke thua buoc phai tao them lop con moi:
class CreditCardVipPayment : public CreditCardPayment {
public:
    double calculateFee(double) const override {
        return 0.0; // free
    }
};

// thanh toan QR thong thuong: free
class QRPayment : public Payment {
public:
    double calculateFee(double) const override {
        return 0.0;
    }

    void process(double amount) const override {
        double fee = calculateFee(amount);
        std::cout << "[Vi QR] Tien hang: " << amount
                  << " VND | Phi: " << fee
                  << " VND | Tong thu: " << (amount + fee) << " VND\n";
    }
};

// Neu them chinh sach thu phi co dinh 5000 VND cho QR don nho,
// lai phai tao them mot lop con khac (va neu ap dung cho Tien mat cung phai tao them lop):
class QRFixedFeePayment : public QRPayment {
public:
    double calculateFee(double) const override {
        return 5000.0;
    }
};

int main() {
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "==========================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 2 - Vi du 2: Thanh toan (Ke thua)\n";
    std::cout << "==========================================\n\n";

    double orderAmount = 1000000.0; //1.000.000 VND

    CreditCardPayment normalCard;
    std::cout << "1. Khach thuong dung The tin dung:\n";
    normalCard.process(orderAmount);

    // Khong doi duoc chinh sach phi tren doi tuong normalCard co san,
    // bat buoc phai dung mot lop con rieng la CreditCardVipPayment.
    CreditCardVipPayment vipCard;
    std::cout << "\n2. Khach VIP dung The tin dung (phai tao lop con rieng):\n";
    vipCard.process(orderAmount);

    QRFixedFeePayment qrSmallOrder;
    std::cout << "\n3. Don nho dung QR co phi co dinh (phai tao them lop con):\n";
    qrSmallOrder.process(80000.0);


    std::cout << "\n";
    return 0;
}
