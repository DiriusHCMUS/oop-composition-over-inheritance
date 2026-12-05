// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 2 - Vi du 3: Xuat bao cao (hop thanh)

#include <iostream>
#include <memory>
#include <string>

// interface chung cho moi bo xuat bao cao
class ReportExporter {
public:
    virtual ~ReportExporter() = default;
    virtual std::string exportReport(const std::string& content) const = 0;
};

//Cac bo xuat co ban (dinh dang goc)
class PlainTextExporter : public ReportExporter {
public:
    std::string exportReport(const std::string& content) const override {
        return content;
    }
};

class CsvExporter : public ReportExporter {
public:
    std::string exportReport(const std::string& content) const override {
        return "NoiDung,\"" + content + "\"";
    }
};

// Cac lop boc dung Hop thanh (HAS-A ReportExporter ben trong)
// Boc them tieu de
class HeaderWrapper : public ReportExporter {
private:
    std::unique_ptr<ReportExporter> wrapped; // chua object goc ben trong
    std::string title;

public:
    HeaderWrapper(std::unique_ptr<ReportExporter> inner, const std::string& headerTitle)
        : wrapped(std::move(inner)), title(headerTitle) {}

    std::string exportReport(const std::string& content) const override {
        // goi doi tuong ben trong truoc, roi them tieu de len tren
        return "[HEADER] " + title + "\n" + wrapped->exportReport(content);
    }
};

// Boc ma hoa don gian (Caesar +3 tren chu cai)
class EncryptWrapper : public ReportExporter {
private:
    std::unique_ptr<ReportExporter> wrapped;

    static std::string caesarEncrypt(const std::string& text) {
        std::string result = text;
        for (char& c : result) {
            if (c >= 'a' && c <= 'z') {
                c = static_cast<char>('a' + (c - 'a' + 3) % 26);
            } else if (c >= 'A' && c <= 'Z') {
                c = static_cast<char>('A' + (c - 'A' + 3) % 26);
            }
        }
        return result;
    }

public:
    explicit EncryptWrapper(std::unique_ptr<ReportExporter> inner)
        : wrapped(std::move(inner)) {}

    std::string exportReport(const std::string& content) const override {
        return caesarEncrypt(wrapped->exportReport(content));
    }
};

// Boc them Footer
class FooterWrapper : public ReportExporter {
private:
    std::unique_ptr<ReportExporter> wrapped;
    std::string footer;

public:
    FooterWrapper(std::unique_ptr<ReportExporter> inner, const std::string& footerText)
        : wrapped(std::move(inner)), footer(footerText) {}

    std::string exportReport(const std::string& content) const override {
        return wrapped->exportReport(content) + "\n[FOOTER] " + footer;
    }
};

int main() {
    std::cout << "============================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 2 - Vi du 3: Xuat bao cao (Hop thanh)\n";
    std::cout << "============================================\n\n";

    std::string data = "Doanh thu: 500 trieu";

    // 1: PlainText -> them Header -> ma hoa toan bo (ca Header cung bi ma hoa)
    std::unique_ptr<ReportExporter> exp1 = std::make_unique<PlainTextExporter>();
    exp1 = std::make_unique<HeaderWrapper>(std::move(exp1), "Bao cao tong hop");
    exp1 = std::make_unique<EncryptWrapper>(std::move(exp1));

    std::cout << "1. Text -> Header -> Encrypt (ca tieu de bi ma hoa):\n"
              << exp1->exportReport(data) << "\n\n";

    // 2: Dao thu tu! CSV -> ma hoa noi dung -> them Header & Footer ben ngoai
    // Khong can tao them lop moi
    std::unique_ptr<ReportExporter> exp2 = std::make_unique<CsvExporter>();
    exp2 = std::make_unique<EncryptWrapper>(std::move(exp2));
    exp2 = std::make_unique<HeaderWrapper>(std::move(exp2), "Bao cao CSV mat");
    exp2 = std::make_unique<FooterWrapper>(std::move(exp2), "Nguoi lap: Pham Chi Nguyen");

    std::cout << "2. CSV -> Encrypt -> Header -> Footer (chi ma hoa noi dung, giu nguyen tieu de/chan trang):\n"
              << exp2->exportReport(data) << "\n";

            
    std::cout << "\n";
    return 0;
}
