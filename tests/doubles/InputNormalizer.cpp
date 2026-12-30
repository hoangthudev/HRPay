// BẢN TẠM của Huy để chạy test khi chưa có bản thật. Không phải bản nộp.
// tests/run-huy.sh tự bỏ tệp này khi bản thật có trong src/.

#include "common/InputNormalizer.h"
#include "common/ValidationException.h"

#include <cctype>
#include <cstdio>
#include <sstream>

namespace hr {

Text InputNormalizer::code(const Text& raw) {
    if (raw.empty()) throw ValidationException("MA1", "Mã nhân viên không được trống.");
    Text id = raw;
    for (char& c : id) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if (id.size() != 5 || id.compare(0, 2, "NV") != 0) {
        throw ValidationException("MA2", "Mã phải gồm NV và 3 chữ số.");
    }
    return id;
}

double InputNormalizer::number(const Text& raw, const Text& field) {
    if (raw.empty()) throw ValidationException(field + "1", "Không được để trống.");
    Text text = raw;
    for (char& c : text) if (c == ',') c = '.';
    std::istringstream in(text);
    double value = 0;
    if (!(in >> value) || in.peek() != EOF) {
        throw ValidationException(field + "2", "Phải nhập một con số.");
    }
    return value;
}

WorkDate InputNormalizer::date(const Text& raw) {
    int d = 0, m = 0, y = 0;
    char extra = 0;
    if (raw.empty()) throw ValidationException("NG1", "Ngày không được trống.");
    if (std::sscanf(raw.c_str(), "%2d/%2d/%4d%c", &d, &m, &y, &extra) != 3) {
        throw ValidationException("NG2", "Nhập ngày theo mẫu DD/MM/YYYY.");
    }
    return WorkDate(d, m, y);
}

PayPeriod InputNormalizer::period(const Text& raw) {
    int m = 0, y = 0;
    char extra = 0;
    if (raw.empty()) throw ValidationException("TH1", "Kỳ không được trống.");
    if (std::sscanf(raw.c_str(), "%2d/%4d%c", &m, &y, &extra) != 2) {
        throw ValidationException("TH2", "Nhập kỳ theo mẫu MM/YYYY.");
    }
    return PayPeriod(m, y);
}

} // namespace hr
