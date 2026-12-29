#ifndef HRPAY_COMMON_TYPES_H
#define HRPAY_COMMON_TYPES_H

// D3-01 • Leader
// Các kiểu dữ liệu dùng chung. Money tính bằng đồng, CCCD và số điện thoại giữ dạng chuỗi.

#include <cstdint>
#include <string>
#include <stdexcept>
#include <memory>
#include <map>
#include <vector>
struct sqlite3;

namespace hr {

using Money = std::int64_t;
using Text = std::string;
using Ids = std::vector<Text>;
using Sales = std::map<Text, Money>;
using Row = std::vector<Text>;
using Rows = std::vector<Row>;
using Image = std::map<Text, Rows>;
enum class EmploymentStatus { Active, Resigned };

} // namespace hr

#endif
