#include "payroll/PayrollCsvExporter.h"
#include "payroll/PayrollFormat.h"

#include <filesystem>
#include <fstream>
#include <locale>

namespace hr {
namespace fs = std::filesystem;

namespace {
Text escape(const Text& field) {
    if (field.find_first_of(",\"\r\n") == Text::npos) return field;
    Text result = "\"";
    for (char c : field) {
        if (c == '"') result += '"';
        result += c;
    }
    return result + '"';
}
} // namespace

Text PayrollCsvExporter::filename(const PayPeriod& period) {
    auto key = period.key();
    return "BangLuong_" + key.substr(5) + "_" + key.substr(0, 4) + ".csv";
}

void PayrollCsvExporter::write(const Text& folder, const PayPeriod& period,
                               const Sheet& rows, Money total, bool stale) const {
    fs::create_directories(fs::u8path(folder));
    const auto path = fs::u8path(folder) / filename(period);
    auto temp = path;
    temp += ".tmp";
    if (fs::exists(temp)) throw std::runtime_error("Tệp tạm đã tồn tại. Kiểm tra thư mục xuất.");
    std::ofstream out(temp, std::ios::binary);
    if (!out) throw std::runtime_error("Không tạo được tệp CSV. Kiểm tra quyền ghi.");
    try {
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out.imbue(std::locale::classic());
        out << "Ky,MaNV,HoTen,Loai,Gio,GioChuan,DoanhSo,Luong,CanTinhLai\r\n";
        const auto key = period.key();
        for (const auto& row : rows) {
            const auto& in = row.getInput();
            out << key << ',' << escape(row.employee()) << ',' << escape(row.getName()) << ','
                << row.getTypeName() << ',' << payroll::decimal(in.getTotalHours())
                << ',' << in.getStandardHours() << ',';
            if (in.hasSales()) out << in.getSalesAmount();
            out << ',' << row.pay() << ',' << stale << "\r\n";
        }
        out << key << ",TONG,,,,,," << total << ',' << stale << "\r\n";
        out.close();
        fs::rename(temp, path);
    } catch (...) {
        out.exceptions(std::ios::goodbit);
        if (out.is_open()) out.close();
        std::error_code ignored;
        fs::remove(temp, ignored);
        throw;
    }
}
} // namespace hr
