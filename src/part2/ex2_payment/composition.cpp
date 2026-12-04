// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 2 - Vi du 2: He thong thanh toan (hop thanh)

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>

// Chieu 1: kenh thanh toan (Interface)
class PaymentChannel {
public:
    virtual ~PaymentChannel() = default;
    virtual std::string getName() const = 0;
    virtual void pay(double totalAmount) const = 0;
};

class CreditCardChannel : public PaymentChannel {
public:
    std::string getName() const override { return "The tin dung"; }
    void pay(double totalAmount) const override {
        std::cout << "  -> Quet the tin dung thanh cong: " << totalAmount << " VND\n";
    }
};

class QRChannel : public PaymentChannel {
public:
    std::string getName() const override { return "Vi QR"; }
    void pay(double totalAmount) const override {
        std::cout << "  -> Quet ma QR thanh cong: " << totalAmount << " VND\n";
    }
};

class CashChannel : public PaymentChannel {
public:
    std::string getName() const override { return "Tien mat (COD)"; }
    void pay(double totalAmount) const override {
        std::cout << "  -> Thu tien mat khi giao hang: " << totalAmount << " VND\n";
    }
};

// Chieu 2: Chinh sach tinh phi (Interface)
class FeePolicy {
public:
    virtual ~FeePolicy() = default;
    virtual double calculateFee(double amount) const = 0;
};

class NoFee : public FeePolicy {
public:
    double calculateFee(double) const override {
        return 0.0;
    }
};

class PercentFee : public FeePolicy {
private:
    double rate; //0.02 ~ 2%

public:
    explicit PercentFee(double feeRate) : rate(feeRate) {}
    double calculateFee(double amount) const override {
        return amount * rate;
    }
};

class FixedFee : public FeePolicy {
private:
    double flatAmount;

public:
    explicit FixedFee(double feeAmount) : flatAmount(feeAmount) {}
    double calculateFee(double) const override {
        return flatAmount;
    }
};

// PaymentProcessor HAS-A kenh thanh toan va HAS-A chinh sach phi doc lap
class PaymentProcessor {
private:
    std::unique_ptr<PaymentChannel> channel;
    std::unique_ptr<FeePolicy> feePolicy;

public:
    PaymentProcessor(std::unique_ptr<PaymentChannel> ch, std::unique_ptr<FeePolicy> fp)
        : channel(std::move(ch)), feePolicy(std::move(fp)) {}

    // doi chinh sach phi ngay luc chay (khi khach ap ma VIP)
    void setFeePolicy(std::unique_ptr<FeePolicy> newPolicy) {
        feePolicy = std::move(newPolicy);
    }

    // doi kenh thanh toan ngay luc chay
    void setChannel(std::unique_ptr<PaymentChannel> newChannel) {
        channel = std::move(newChannel);
    }

    void checkout(double orderAmount) const {
        if (!channel || !feePolicy) return;

        double fee = feePolicy->calculateFee(orderAmount);
        double total = orderAmount + fee;

        std::cout << "[" << channel->getName() << "] Tien hang: " << orderAmount
                  << " VND | Phi: " << fee
                  << " VND | Tong thu: " << total << " VND\n";
        channel->pay(total);
    }
};

int main() {
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "============================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 2 - Vi du 2: Thanh toan (Hop thanh)\n";
    std::cout << "============================================\n\n";

    double orderAmount = 1000000.0; // 1.000.000 VND

    //khoi tao the tin dung + phi 2%
    PaymentProcessor processor(
        std::make_unique<CreditCardChannel>(),
        std::make_unique<PercentFee>(0.02)
    );
    std::cout << "1. Khach thuong dung The tin dung (phi 2%):\n";
    processor.checkout(orderAmount);

    // khach nhap ma VIP -> doi sang NoFee ngay luc chay, khong can lop con moi
    std::cout << "\n2. Khach ap ma VIP -> doi sang chinh sach mien phi:\n";
    processor.setFeePolicy(std::make_unique<NoFee>());
    processor.checkout(orderAmount);

    // don hang nho chuyen sang Vi QR + phi co dinh 5000 VND
    std::cout << "\n3. Don nho chuyen sang Vi QR + phi co dinh 5000 VND:\n";
    processor.setChannel(std::make_unique<QRChannel>());
    processor.setFeePolicy(std::make_unique<FixedFee>(5000.0));
    processor.checkout(80000.0);


    std::cout << "\n";
    return 0;
}
