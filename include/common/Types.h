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

// [x] D3-01 Money lưu số tiền nguyên theo đồng bằng số nguyên 64 bit.
using Money = std::int64_t;
// [x] D3-01 Text dùng chuỗi để mã, CCCD và điện thoại giữ được số 0 đầu tiên.
using Text = std::string;
// [x] D3-01 Ids lưu danh sách mã. Sales ghép mỗi khóa dạng chuỗi với một số tiền doanh số.
using Ids = std::vector<Text>;
using Sales = std::map<Text, Money>;
// [x] D3-01 Row chứa các ô văn bản, Rows gom nhiều dòng và Image tra cứu từng nhóm dòng theo khóa.
using Row = std::vector<Text>;
using Rows = std::vector<Row>;
using Image = std::map<Text, Rows>;
// [x] D3-01 EmploymentStatus phân biệt nhân viên đang làm việc (Active) và đã nghỉ (Resigned).
enum class EmploymentStatus { Active, Resigned };

} // namespace hr

#endif
