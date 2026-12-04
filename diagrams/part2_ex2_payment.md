# Sơ đồ lớp – Phần 2, Ví dụ 2: Hệ thống thanh toán

## 1. Thiết kế Kế thừa (Inheritance) – Sinh thêm lớp con theo từng chính sách phí

```mermaid
classDiagram
    class Payment {
        <<abstract>>
        +calculateFee(amount)* double
        +process(amount)* void
    }

    class CreditCardPayment {
        +calculateFee(amount) double
        +process(amount) void
    }

    class CreditCardVipPayment {
        +calculateFee(amount) double
    }

    class QRPayment {
        +calculateFee(amount) double
        +process(amount) void
    }

    class QRFixedFeePayment {
        +calculateFee(amount) double
    }

    Payment <|-- CreditCardPayment
    CreditCardPayment <|-- CreditCardVipPayment
    Payment <|-- QRPayment
    QRPayment <|-- QRFixedFeePayment
```

## 2. Thiết kế Hợp thành (Composition) – Tách kênh thanh toán và chính sách phí

```mermaid
classDiagram
    class PaymentProcessor {
        -unique_ptr~PaymentChannel~ channel
        -unique_ptr~FeePolicy~ feePolicy
        +setChannel(newChannel) void
        +setFeePolicy(newPolicy) void
        +checkout(orderAmount) void
    }

    class PaymentChannel {
        <<interface>>
        +getName()* string
        +pay(totalAmount)* void
    }

    class FeePolicy {
        <<interface>>
        +calculateFee(amount)* double
    }

    PaymentProcessor *-- PaymentChannel : has-a
    PaymentProcessor *-- FeePolicy : has-a

    PaymentChannel <|.. CreditCardChannel
    PaymentChannel <|.. QRChannel
    PaymentChannel <|.. CashChannel

    FeePolicy <|.. NoFee
    FeePolicy <|.. PercentFee
    FeePolicy <|.. FixedFee
```
