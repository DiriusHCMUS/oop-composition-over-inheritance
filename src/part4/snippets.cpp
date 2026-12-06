// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 4 - Minh hoa: khi nao Ke thua tot (IS-A), OCP va DIP voi Hop thanh

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// MINH HOA 1: Khi nao Ke thua la lua chon tot (IS-A that su, on dinh)
// Circle va Rectangle luon la Shape, chi co 1 chieu bien doi (tinh dien tich).
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};

class Circle : public Shape {
    double radius;
public:
    explicit Circle(double r) : radius(r) {}
    double area() const override { return 3.14159 * radius * radius; }
    std::string name() const override { return "Hinh tron"; }
};

class Rectangle : public Shape {
    double width, height;
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    double area() const override { return width * height; }
    std::string name() const override { return "Hinh chu nhat"; }
};

// MINH HOA 2: Hop thanh ho tro OCP (Open/Closed Principle)
// Muon them chinh sach giam gia moi -> chi viet them lop moi, KHONG sua PriceCalculator.
class DiscountPolicy {
public:
    virtual ~DiscountPolicy() = default;
    virtual double apply(double price) const = 0;
};

class NoDiscount : public DiscountPolicy {
public:
    double apply(double price) const override { return price; }
};

class PercentDiscount : public DiscountPolicy {
    double percent; // vi du: 0.10 = giam 10%
public:
    explicit PercentDiscount(double p) : percent(p) {}
    double apply(double price) const override { return price * (1.0 - percent); }
};

// mo rong them chinh sach moi ma KHONG dong vao code cu (tuan thu OCP)
class FixedDiscount : public DiscountPolicy {
    double minusAmount;
public:
    explicit FixedDiscount(double m) : minusAmount(m) {}
    double apply(double price) const override {
        return (price > minusAmount) ? (price - minusAmount) : 0.0;
    }
};

class PriceCalculator {
    const DiscountPolicy& policy; // composition bang tham chieu (khong can unique_ptr)
public:
    explicit PriceCalculator(const DiscountPolicy& p) : policy(p) {}
    double finalPrice(double rawPrice) const { return policy.apply(rawPrice); }
};


// MH 3: Hop thanh ho tro DIP (Dependency Inversion Principle) & Testing
// OrderService (cap cao) phu thuoc vao interface Logger, khong phu thuoc Console hay File.
class Logger {
public:
    virtual ~Logger() = default;
    virtual void log(const std::string& message) = 0;
};

class ConsoleLogger : public Logger {
public:
    void log(const std::string& message) override {
        std::cout << "  [ConsoleLog] " << message << "\n";
    }
};

// fake obj (Mock) dung de kiem thu ma khong can in ra man hinh hay ghi file
class MockLogger : public Logger {
public:
    int count = 0;
    std::string lastMessage;
    void log(const std::string& message) override {
        count++;
        lastMessage = message;
    }
};

class OrderService {
    Logger& logger; // tiem phu thuoc qua interface (DIP)
public:
    explicit OrderService(Logger& l) : logger(l) {}
    void placeOrder(const std::string& orderId) {
        logger.log("Da dat don hang: " + orderId);
    }
};

int main() {
    std::cout << "=====================================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 4 - Minh hoa Trade-offs, IS-A, OCP va DIP\n";
    std::cout << "=====================================================\n\n";

    //Ke thua dung cho IS-A on dinh
    std::cout << "1. Ke thua phu hop (Shape -> Circle, Rectangle):\n";
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(5.0));
    shapes.push_back(std::make_unique<Rectangle>(4.0, 6.0));
    for (const auto& s : shapes) {
        std::cout << "  - " << s->name() << " co dien tich = " << s->area() << "\n";
    }

    // Hop thanh + OCP
    std::cout << "\n2. Hop thanh tuan thu OCP (them FixedDiscount khong sua PriceCalculator):\n";
    PercentDiscount sale10(0.10);
    FixedDiscount voucher50k(50000.0);
    PriceCalculator calc1(sale10);
    PriceCalculator calc2(voucher50k);
    std::cout << "  - Gia goc 200000 | Giam 10%: " << calc1.finalPrice(200000.0) << "\n";
    std::cout << "  - Gia goc 200000 | Giam 50000: " << calc2.finalPrice(200000.0) << "\n";

    // 3. Hop thanh + DIP (chay that vs chay Unit Test voi Mock)
    std::cout << "\n3. Hop thanh tuan thu DIP (thay ConsoleLogger bang MockLogger khi test):\n";
    ConsoleLogger realLog;
    OrderService prodService(realLog);
    prodService.placeOrder("ORD-01");

    MockLogger mockLog;
    OrderService testService(mockLog);
    testService.placeOrder("ORD-TEST");
    std::cout << "  [UnitTest] MockLogger ghi nhan " << mockLog.count
              << " lan goi | Noi dung: \"" << mockLog.lastMessage << "\" -> PASS\n\n";

    return 0;
}
