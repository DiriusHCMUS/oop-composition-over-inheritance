# Sơ đồ lớp – Phần 2, Ví dụ 3: Hệ thống xuất báo cáo

## 1. Thiết kế Kế thừa (Inheritance) – Bùng nổ tổ hợp tính năng bật/tắt

```mermaid
classDiagram
    class TextReportExporter {
        +exportReport(content) string
    }

    class TextWithHeaderExporter {
        +exportReport(content) string
    }

    class TextEncryptedExporter {
        +exportReport(content) string
    }

    class TextWithHeaderAndEncryptedExporter {
        +exportReport(content) string
    }

    TextReportExporter <|-- TextWithHeaderExporter
    TextReportExporter <|-- TextEncryptedExporter
    TextReportExporter <|-- TextWithHeaderAndEncryptedExporter
```

## 2. Thiết kế Hợp thành (Composition / Wrapping) – Xếp lớp linh hoạt

```mermaid
classDiagram
    class ReportExporter {
        <<interface>>
        +exportReport(content)* string
    }

    class PlainTextExporter {
        +exportReport(content) string
    }

    class CsvExporter {
        +exportReport(content) string
    }

    class HeaderWrapper {
        -unique_ptr~ReportExporter~ wrapped
        -string title
        +exportReport(content) string
    }

    class EncryptWrapper {
        -unique_ptr~ReportExporter~ wrapped
        +exportReport(content) string
    }

    class FooterWrapper {
        -unique_ptr~ReportExporter~ wrapped
        -string footer
        +exportReport(content) string
    }

    ReportExporter <|.. PlainTextExporter
    ReportExporter <|.. CsvExporter
    ReportExporter <|.. HeaderWrapper
    ReportExporter <|.. EncryptWrapper
    ReportExporter <|.. FooterWrapper

    HeaderWrapper o-- ReportExporter : wraps (has-a)
    EncryptWrapper o-- ReportExporter : wraps (has-a)
    FooterWrapper o-- ReportExporter : wraps (has-a)
```
