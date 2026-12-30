#include "common/InputNormalizer.h"
#include "common/ValidationException.h"

#include <cctype>
#include <cmath>
#include <charconv>
#include <limits>
#include <utility>
#include <vector>

namespace hr {
namespace {

bool isAsciiSpace(unsigned char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

Text trim(const Text& s) {
    std::size_t start = 0;
    while (start < s.size() && isAsciiSpace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && isAsciiSpace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

Text toAsciiLower(const Text& s) {
    Text out = s;
    for (char& ch : out) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return out;
}

Text toAsciiUpper(const Text& s) {
    Text out = s;
    for (char& ch : out) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return out;
}

// Bảng ánh xạ chữ tiếng Việt UTF-8: {chữ thường, chữ hoa, chữ ASCII không dấu}
struct ViCharMap {
    const char* lower;
    const char* upper;
    char ascii;
};

const ViCharMap kViMap[] = {
    {"\xC3\xA0", "\xC3\x80", 'a'}, {"\xC3\xA1", "\xC3\x81", 'a'},
    {"\xE1\xBA\xA3", "\xE1\xBA\xA2", 'a'}, {"\xC3\xA3", "\xC3\x83", 'a'},
    {"\xE1\xBA\xA1", "\xE1\xBA\xA0", 'a'}, {"\xC4\x83", "\xC4\x82", 'a'},
    {"\xE1\xBA\xB1", "\xE1\xBA\xB0", 'a'}, {"\xE1\xBA\xAF", "\xE1\xBA\xAE", 'a'},
    {"\xE1\xBA\xB3", "\xE1\xBA\xB2", 'a'}, {"\xE1\xBA\xB5", "\xE1\xBA\xB4", 'a'},
    {"\xE1\xBA\xB7", "\xE1\xBA\xB6", 'a'}, {"\xC3\xA2", "\xC3\x82", 'a'},
    {"\xE1\xBA\xA7", "\xE1\xBA\xA6", 'a'}, {"\xE1\xBA\xA5", "\xE1\xBA\xA4", 'a'},
    {"\xE1\xBA\xA9", "\xE1\xBA\xA8", 'a'}, {"\xE1\xBA\xAB", "\xE1\xBA\xAA", 'a'},
    {"\xE1\xBA\xAD", "\xE1\xBA\xAC", 'a'},
    {"\xC4\x91", "\xC4\x90", 'd'},
    {"\xC3\xA8", "\xC3\x88", 'e'}, {"\xC3\xA9", "\xC3\x89", 'e'},
    {"\xE1\xBA\xBB", "\xE1\xBA\xBA", 'e'}, {"\xE1\xBA\xBD", "\xE1\xBA\xBC", 'e'},
    {"\xE1\xBA\xB9", "\xE1\xBA\xB8", 'e'}, {"\xC3\xAA", "\xC3\x8A", 'e'},
    {"\xE1\xBB\x81", "\xE1\xBB\x80", 'e'}, {"\xE1\xBA\xBF", "\xE1\xBA\xBE", 'e'},
    {"\xE1\xBB\x83", "\xE1\xBB\x82", 'e'}, {"\xE1\xBB\x85", "\xE1\xBB\x84", 'e'},
    {"\xE1\xBB\x87", "\xE1\xBB\x86", 'e'},
    {"\xC3\xAC", "\xC3\x8C", 'i'}, {"\xC3\xAD", "\xC3\x8D", 'i'},
    {"\xE1\xBB\x89", "\xE1\xBB\x88", 'i'}, {"\xC4\xA9", "\xC4\xA8", 'i'},
    {"\xE1\xBB\x8B", "\xE1\xBB\x8A", 'i'},
    {"\xC3\xB2", "\xC3\x92", 'o'}, {"\xC3\xB3", "\xC3\x93", 'o'},
    {"\xE1\xBB\x8F", "\xE1\xBB\x8E", 'o'}, {"\xC3\xB5", "\xC3\x95", 'o'},
    {"\xE1\xBB\x8D", "\xE1\xBB\x8C", 'o'}, {"\xC3\xB4", "\xC3\x94", 'o'},
    {"\xE1\xBB\x93", "\xE1\xBB\x92", 'o'}, {"\xE1\xBB\x91", "\xE1\xBB\x90", 'o'},
    {"\xE1\xBB\x95", "\xE1\xBB\x94", 'o'}, {"\xE1\xBB\x97", "\xE1\xBB\x96", 'o'},
    {"\xE1\xBB\x99", "\xE1\xBB\x98", 'o'}, {"\xC6\xA1", "\xC6\xA0", 'o'},
    {"\xE1\xBB\x9D", "\xE1\xBB\x9C", 'o'}, {"\xE1\xBB\x9B", "\xE1\xBB\x9A", 'o'},
    {"\xE1\xBB\x9F", "\xE1\xBB\x9E", 'o'}, {"\xE1\xBB\xA1", "\xE1\xBB\xA0", 'o'},
    {"\xE1\xBB\xA3", "\xE1\xBB\xA2", 'o'},
    {"\xC3\xB9", "\xC3\x99", 'u'}, {"\xC3\xBA", "\xC3\x9A", 'u'},
    {"\xE1\xBB\xA7", "\xE1\xBB\xA6", 'u'}, {"\xC5\xA9", "\xC5\xA8", 'u'},
    {"\xE1\xBB\xA5", "\xE1\xBB\xA4", 'u'}, {"\xC6\xB0", "\xC6\xAF", 'u'},
    {"\xE1\xBB\xAB", "\xE1\xBB\xAA", 'u'}, {"\xE1\xBB\xA9", "\xE1\xBB\xA8", 'u'},
    {"\xE1\xBB\xAD", "\xE1\xBB\xAC", 'u'}, {"\xE1\xBB\xAF", "\xE1\xBB\xAE", 'u'},
    {"\xE1\xBB\xB1", "\xE1\xBB\xB0", 'u'},
    {"\xE1\xBB\xB3", "\xE1\xBB\xB2", 'y'}, {"\xC3\xBD", "\xC3\x9D", 'y'},
    {"\xE1\xBB\xB7", "\xE1\xBB\xB6", 'y'}, {"\xE1\xBB\xB9", "\xE1\xBB\xB8", 'y'},
    {"\xE1\xBB\xB5", "\xE1\xBB\xB4", 'y'}
};

std::size_t utf8CharLen(unsigned char lead) {
    if ((lead & 0x80U) == 0) return 1;
    if ((lead & 0xE0U) == 0xC0U) return 2;
    if ((lead & 0xF0U) == 0xE0U) return 3;
    if ((lead & 0xF8U) == 0xF0U) return 4;
    return 1;
}

Text convertUtf8Char(const Text& ch, bool toUpper, bool stripAccent) {
    if (ch.size() == 1) {
        char c = ch[0];
        if (stripAccent || !toUpper) {
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        } else {
            if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
        }
        return Text(1, c);
    }
    for (const auto& entry : kViMap) {
        if (ch == entry.lower || ch == entry.upper) {
            if (stripAccent) {
                return Text(1, entry.ascii);
            }
            return toUpper ? Text(entry.upper) : Text(entry.lower);
        }
    }
    return ch;
}

bool endsWithIgnoreCase(const Text& s, const Text& suffix) {
    if (s.size() < suffix.size()) return false;
    return toAsciiLower(s.substr(s.size() - suffix.size())) == toAsciiLower(suffix);
}

std::pair<Text, Text> moneyErrorCodes(const Text& field) {
    const Text f = toAsciiUpper(trim(field));
    if (f == "PC" || f == "ALLOWANCE" || f == "PHU_CAP") {
        return {"PC1", "PC2"};
    }
    if (f == "DG" || f == "HOURLY" || f == "HOURLYRATE" || f == "DON_GIA") {
        return {"DG1", "DG2"};
    }
    if (f == "DS" || f == "SALES" || f == "SALESAMOUNT" || f == "DOANH_SO" || f == "DOANHSO" || f == "DOANH SO") {
        return {"DS1", "DS2"};
    }
    return {"LC1", "LC2"};
}

std::pair<Text, Text> numberErrorCodes(const Text& field) {
    const Text f = toAsciiUpper(trim(field));
    if (f == "HH" || f == "COMMISSION" || f == "COMMISSIONRATE" || f == "HOA_HONG") {
        return {"HH1", "HH2"};
    }
    return {"SG1", "SG2"};
}

bool parseStrictDigitsInt(const Text& s, int& out) {
    if (s.empty()) return false;
    long long val = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
        val = val * 10 + (c - '0');
        if (val > std::numeric_limits<int>::max()) return false;
    }
    out = static_cast<int>(val);
    return true;
}

} // namespace

Text InputNormalizer::code(const Text& raw) {
    Text out;
    out.reserve(raw.size());
    for (char ch : raw) {
        if (!isAsciiSpace(static_cast<unsigned char>(ch))) {
            out.push_back(ch);
        }
    }
    if (out.empty()) {
        throw ValidationException("MA1", "Mã nhân viên không được để trống.");
    }
    return toAsciiUpper(out);
}

Text InputNormalizer::name(const Text& raw) {
    Text cleaned;
    cleaned.reserve(raw.size());
    bool prevSpace = true;
    for (std::size_t i = 0; i < raw.size();) {
        const unsigned char lead = static_cast<unsigned char>(raw[i]);
        if (lead < 0x80U) {
            const char c = raw[i];
            if (isAsciiSpace(lead) || c == '_' || c == '-' || c == '.') {
                if (!prevSpace) {
                    cleaned.push_back(' ');
                    prevSpace = true;
                }
            } else {
                cleaned.push_back(c);
                prevSpace = false;
            }
            ++i;
        } else {
            const std::size_t len = utf8CharLen(lead);
            const std::size_t take = (i + len <= raw.size()) ? len : 1;
            cleaned.append(raw, i, take);
            prevSpace = false;
            i += take;
        }
    }
    if (!cleaned.empty() && cleaned.back() == ' ') {
        cleaned.pop_back();
    }
    if (cleaned.empty()) {
        throw ValidationException("HT1", "Họ tên không được để trống.");
    }

    Text result;
    result.reserve(cleaned.size());
    bool startOfWord = true;
    for (std::size_t i = 0; i < cleaned.size();) {
        const unsigned char lead = static_cast<unsigned char>(cleaned[i]);
        const std::size_t len = utf8CharLen(lead);
        const std::size_t take = (i + len <= cleaned.size()) ? len : 1;
        const Text ch = cleaned.substr(i, take);
        if (ch == " ") {
            result.push_back(' ');
            startOfWord = true;
        } else {
            result.append(convertUtf8Char(ch, startOfWord, false));
            startOfWord = false;
        }
        i += take;
    }
    return result;
}

Text InputNormalizer::digits(const Text& raw, bool phone) {
    Text out;
    out.reserve(raw.size());
    for (char ch : raw) {
        const unsigned char uc = static_cast<unsigned char>(ch);
        if (isAsciiSpace(uc) || ch == '.' || ch == '-') {
            continue;
        }
        out.push_back(ch);
    }
    if (out.empty()) {
        if (phone) {
            throw ValidationException("DT1", "Số điện thoại không được để trống.");
        }
        throw ValidationException("CC1", "CCCD không được để trống.");
    }
    if (phone && out.size() >= 3 && out.compare(0, 3, "+84") == 0) {
        out = "0" + out.substr(3);
    }
    return out;
}

Text InputNormalizer::key(const Text& raw) {
    Text result;
    result.reserve(raw.size());
    bool prevSpace = true;
    for (std::size_t i = 0; i < raw.size();) {
        const unsigned char lead = static_cast<unsigned char>(raw[i]);
        const std::size_t len = utf8CharLen(lead);
        const std::size_t take = (i + len <= raw.size()) ? len : 1;
        const Text ch = raw.substr(i, take);
        if (take == 1 && (isAsciiSpace(lead) || ch[0] == '_' || ch[0] == '-' || ch[0] == '.')) {
            if (!prevSpace) {
                result.push_back(' ');
                prevSpace = true;
            }
        } else {
            result.append(convertUtf8Char(ch, false, true));
            prevSpace = false;
        }
        i += take;
    }
    if (!result.empty() && result.back() == ' ') {
        result.pop_back();
    }
    if (result.empty()) {
        throw ValidationException("TK1", "Hãy nhập mã, tên hoặc loại nhân viên.");
    }
    return result;
}

Text InputNormalizer::type(const Text& raw) {
    const Text trimmed = trim(raw);
    if (trimmed.empty()) {
        throw ValidationException("LN1", "Hãy chọn loại nhân viên.");
    }
    Text compact;
    for (char c : trimmed) {
        const unsigned char uc = static_cast<unsigned char>(c);
        if (isAsciiSpace(uc) || c == '-' || c == '_') continue;
        compact.push_back(c);
    }
    const Text low = toAsciiLower(compact);
    if (low == "fulltime" || low == "1") {
        return "Full-time";
    }
    if (low == "parttime" || low == "2") {
        return "Part-time";
    }
    if (low == "sales" || low == "sale" || low == "3") {
        return "Sales";
    }
    throw ValidationException("LN2", "Chỉ nhận Full-time, Part-time hoặc Sales.");
}

Money InputNormalizer::money(const Text& raw, const Text& field) {
    const auto codes = moneyErrorCodes(field);
    Text s = trim(raw);
    if (s.empty()) {
        throw ValidationException(codes.first, "Giá trị tiền không được để trống.");
    }

    // Bỏ hậu tố tiền tệ phổ biến (đ, Đ, VND, d)
    if (s.size() >= 2 && (s.compare(s.size() - 2, 2, "\xC4\x91") == 0 || s.compare(s.size() - 2, 2, "\xC4\x90") == 0)) {
        s = trim(s.substr(0, s.size() - 2));
    } else if (endsWithIgnoreCase(s, "vnd")) {
        s = trim(s.substr(0, s.size() - 3));
    } else if (!s.empty() && (s.back() == 'd' || s.back() == 'D')) {
        s = trim(s.substr(0, s.size() - 1));
    }

    if (s.empty()) {
        throw ValidationException(codes.second, "Giá trị tiền không hợp lệ.");
    }

    bool negative = false;
    std::size_t idx = 0;
    if (s[0] == '-' || s[0] == '+') {
        negative = (s[0] == '-');
        idx = 1;
    }
    const Text body = trim(s.substr(idx));
    if (body.empty()) {
        throw ValidationException(codes.second, "Giá trị tiền phải là số nguyên.");
    }

    // Kiểm tra dấu phân cách nghìn (. hoặc ,) nếu có
    char sep = '\0';
    for (char c : body) {
        if (c == '.' || c == ',') {
            if (sep == '\0') {
                sep = c;
            } else if (sep != c) {
                throw ValidationException(codes.second, "Dấu phân cách nghìn không hợp lệ.");
            }
        } else if (c < '0' || c > '9') {
            throw ValidationException(codes.second, "Giá trị tiền phải là số hợp lệ.");
        }
    }

    Text digitsOnly;
    if (sep != '\0') {
        std::vector<Text> groups;
        std::size_t pos = 0;
        while (pos <= body.size()) {
            const std::size_t next = body.find(sep, pos);
            if (next == Text::npos) {
                groups.push_back(body.substr(pos));
                break;
            }
            groups.push_back(body.substr(pos, next - pos));
            pos = next + 1;
        }
        if (groups.size() < 2 || groups[0].empty() || groups[0].size() > 3) {
            throw ValidationException(codes.second, "Dấu phân cách nghìn đặt sai vị trí.");
        }
        for (std::size_t g = 1; g < groups.size(); ++g) {
            if (groups[g].size() != 3) {
                throw ValidationException(codes.second, "Dấu phân cách nghìn đặt sai vị trí.");
            }
        }
        for (const auto& g : groups) {
            digitsOnly.append(g);
        }
    } else {
        digitsOnly = body;
    }

    if (digitsOnly.empty()) {
        throw ValidationException(codes.second, "Giá trị tiền phải là số.");
    }

    Money value = 0;
    for (char c : digitsOnly) {
        const int digit = c - '0';
        if (value > (std::numeric_limits<Money>::max() - digit) / 10) {
            throw ValidationException(codes.second, "Giá trị tiền vượt quá giới hạn lưu trữ.");
        }
        value = value * 10 + digit;
    }
    return negative ? -value : value;
}

double InputNormalizer::number(const Text& raw, const Text& field) {
    const auto codes = numberErrorCodes(field);
    Text s = trim(raw);
    if (s.empty()) {
        throw ValidationException(codes.first, "Giá trị số không được để trống.");
    }

    const bool isCommission = codes.first == "HH1";
    if (isCommission && s.back() == '%') {
        s = trim(s.substr(0, s.size() - 1));
    } else if (!isCommission) {
        if (endsWithIgnoreCase(s, "giờ")) {
            s = trim(s.substr(0, s.size() - Text("giờ").size()));
        } else if (endsWithIgnoreCase(s, "gio")) {
            s = trim(s.substr(0, s.size() - 3));
        } else if (s.back() == 'h' || s.back() == 'H') {
            s = trim(s.substr(0, s.size() - 1));
        }
    }

    // Chỉ nhận số thập phân. Không để trình chuyển đổi tự hiểu 0x10 hoặc 1e2.
    for (char& c : s) {
        if (c == ',') c = '.';
    }
    const char* first = s.data();
    const char* last = first + s.size();
    if (s.size() > 1 && s[0] == '+' && s[1] != '-') ++first;
    double value = 0;
    const auto parsed = std::from_chars(first, last, value, std::chars_format::fixed);
    if (parsed.ec != std::errc{} || parsed.ptr != last || !std::isfinite(value)) {
        throw ValidationException(codes.second, "Giá trị phải là số thập phân đúng đơn vị.");
    }
    return value;
}

WorkDate InputNormalizer::date(const Text& raw) {
    const Text s = trim(raw);
    if (s.empty()) {
        throw ValidationException("NG1", "Ngày chấm công không được để trống.");
    }
    char sep = '\0';
    if (s.find('/') != Text::npos) sep = '/';
    else if (s.find('-') != Text::npos) sep = '-';
    else throw ValidationException("NG2", "Ngày phải có dạng dd/mm/yyyy.");

    const std::size_t p1 = s.find(sep);
    const std::size_t p2 = (p1 == Text::npos) ? Text::npos : s.find(sep, p1 + 1);
    if (p1 == Text::npos || p2 == Text::npos || s.find(sep, p2 + 1) != Text::npos) {
        throw ValidationException("NG2", "Ngày phải có dạng dd/mm/yyyy.");
    }

    const Text ds = s.substr(0, p1);
    const Text ms = s.substr(p1 + 1, p2 - p1 - 1);
    const Text ys = s.substr(p2 + 1);
    int d = 0, m = 0, y = 0;
    if (ds.empty() || ds.size() > 2 || ms.empty() || ms.size() > 2 || ys.size() != 4 ||
        !parseStrictDigitsInt(ds, d) || !parseStrictDigitsInt(ms, m) || !parseStrictDigitsInt(ys, y)) {
        throw ValidationException("NG2", "Ngày phải có dạng dd/mm/yyyy.");
    }
    return WorkDate(d, m, y);
}

PayPeriod InputNormalizer::period(const Text& raw) {
    const Text s = trim(raw);
    if (s.empty()) {
        throw ValidationException("TH1", "Hãy nhập tháng và năm của kỳ lương.");
    }
    char sep = '\0';
    if (s.find('/') != Text::npos) sep = '/';
    else if (s.find('-') != Text::npos) sep = '-';
    else throw ValidationException("TH2", "Kỳ lương phải có dạng mm/yyyy.");

    const std::size_t p1 = s.find(sep);
    if (p1 == Text::npos || s.find(sep, p1 + 1) != Text::npos) {
        throw ValidationException("TH2", "Kỳ lương phải có dạng mm/yyyy.");
    }

    const Text part1 = trim(s.substr(0, p1));
    const Text part2 = trim(s.substr(p1 + 1));
    if (part1.empty()) {
        throw ValidationException("TH1", "Hãy nhập tháng.");
    }
    if (part2.empty()) {
        throw ValidationException("NM1", "Hãy nhập năm.");
    }

    int m = 0, y = 0;
    if (part1.size() > 2 || !parseStrictDigitsInt(part1, m)) {
        throw ValidationException("TH2", "Tháng phải là số nguyên từ 1 đến 12.");
    }
    if (part2.size() != 4 || !parseStrictDigitsInt(part2, y)) {
        throw ValidationException("NM2", "Năm phải có 4 chữ số, ví dụ 2026.");
    }
    return PayPeriod(m, y);
}

} // namespace hr
