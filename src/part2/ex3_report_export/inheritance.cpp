// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 2 - Vi du 3: Xuat bao cao (Ke thua)

#include <iostream>
#include <string>

// ham ho tro ma hoa (Caesar +3 tren chu cai)
std::string simpleCaesarEncrypt(const std::string& text) {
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

// Lop cha xuat bao cao co ban (dang van ban thuong)
class TextReportExporter {
public:
    virtual ~TextReportExporter() = default;
    virtual std::string exportReport(const std::string& content) const {
        return content;
    }
};

// lop con 1: Xuat van ban co them tieu de
class TextWithHeaderExporter : public TextReportExporter {
public:
    std::string exportReport(const std::string& content) const override {
        return "[HEADER] Bao cao tong hop\n" + TextReportExporter::exportReport(content);
    }
};

// lop con 2: Xuat van ban co ma hoa
class TextEncryptedExporter : public TextReportExporter {
public:
    std::string exportReport(const std::string& content) const override {
        return simpleCaesarEncrypt(TextReportExporter::exportReport(content));
    }
};

// Lop con 3: vua co tieu de vua ma hoa => phai tao them lop con ket hop
// (neu them CSV + 3 tinh nang Header/Encrypt/Footer, so lop se la 2 x 2^3 = 16 lop)
class TextWithHeaderAndEncryptedExporter : public TextReportExporter {
public:
    std::string exportReport(const std::string& content) const override {
        //viet lai logic ghep thu cong va bi co dinh thu tu (them header roi moi ma hoa)
        std::string withHeader = "[HEADER] Bao cao tong hop\n" + content;
        return simpleCaesarEncrypt(withHeader);
    }
};

int main() {
    std::cout << "==========================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 2 - Vi du 3: Xuat bao cao (Ke thua)\n";
    std::cout << "==========================================\n\n";

    std::string data = "Doanh thu: 500 trieu";

    TextReportExporter basic;
    std::cout << "1. Van ban thuong:\n" << basic.exportReport(data) << "\n\n";

    TextWithHeaderExporter withHeader;
    std::cout << "2. Co tieu de:\n" << withHeader.exportReport(data) << "\n\n";

    TextWithHeaderAndEncryptedExporter headerAndEnc;
    std::cout << "3. Co tieu de + ma hoa:\n" << headerAndEnc.exportReport(data) << "\n";

    return 0;
}
