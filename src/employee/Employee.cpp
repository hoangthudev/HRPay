#include "employee/Employee.h"

#include <string_view>

namespace hr {
namespace {

constexpr char digits[] = "0123456789";

bool isBlank(const Text& value) {
    return value.find_first_not_of(" \t\r\n\f\v") == Text::npos;
}

void checkId(const Text& id) {
    if (isBlank(id))
        throw ValidationException("MA1", "Mã nhân viên không được trống.");
    if (id.size() != 5 || id.compare(0, 2, "NV") != 0 ||
        id.find_first_not_of(digits, 2) != Text::npos)
        throw ValidationException("MA2", "Mã nhân viên phải gồm NV và 3 chữ số.");
}

// So khớp trọn một chữ UTF-8. Chữ tiếng Việt dựng sẵn dài tối đa 3 byte.
std::size_t nameLetterSize(std::string_view text) {
    constexpr std::string_view accented =
        u8"ÀÁẢÃẠĂẰẮẲẴẶÂẦẤẨẪẬĐÈÉẺẼẸÊỀẾỂỄỆÌÍỈĨỊ"
        u8"ÒÓỎÕỌÔỒỐỔỖỘƠỜỚỞỠỢÙÚỦŨỤƯỪỨỬỮỰỲÝỶỸỴ"
        u8"àáảãạăằắẳẵặâầấẩẫậđèéẻẽẹêềếểễệìíỉĩị"
        u8"òóỏõọôồốổỗộơờớởỡợùúủũụưừứửữựỳýỷỹỵ";
    const unsigned char first = text.front();
    if ((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))
        return 1;
    if (first < 0xC2 || first >= 0xF0) return 0;
    const std::size_t size = first < 0xE0 ? 2 : 3;
    if (text.size() < size || accented.find(text.substr(0, size)) == Text::npos)
        return 0;
    return size;
}

void checkName(const Text& name) {
    if (isBlank(name))
        throw ValidationException("HT1", "Họ tên không được trống.");
    if (name.find_first_of(digits) != Text::npos)
        throw ValidationException("HT2", "Họ tên không được chứa số.");

    std::string_view remaining(name);
    std::size_t words = 0;
    bool inWord = false;
    while (!remaining.empty()) {
        if (remaining.front() == ' ') {
            inWord = false;
            remaining.remove_prefix(1);
        } else {
            const auto size = nameLetterSize(remaining);
            if (size == 0)
                throw ValidationException("HT3", "Họ tên chỉ gồm chữ cái và khoảng trắng.");
            remaining.remove_prefix(size);
            if (!inWord) ++words;
            inWord = true;
        }
    }
    if (words < 2)
        throw ValidationException("HT4", "Họ tên phải có ít nhất hai từ.");
}

void checkCitizenId(const Text& cid) {
    if (isBlank(cid))
        throw ValidationException("CC1", "CCCD không được trống.");
    if (cid.find_first_not_of(digits) != Text::npos)
        throw ValidationException("CC2", "CCCD chỉ được chứa chữ số.");
    if (cid.size() < 12)
        throw ValidationException("CC3", "CCCD thiếu chữ số, cần đủ 12 số.");
    if (cid.size() > 12)
        throw ValidationException("CC4", "CCCD vượt quá 12 chữ số.");
}

void checkPhone(const Text& phone) {
    if (isBlank(phone))
        throw ValidationException("DT1", "Số điện thoại không được trống.");
    if (phone.find_first_not_of(digits) != Text::npos)
        throw ValidationException("DT2", "Số điện thoại chỉ được chứa chữ số.");
    if (phone.size() < 10)
        throw ValidationException("DT3", "Số điện thoại thiếu chữ số, cần đủ 10 số.");
    if (phone.size() > 10)
        throw ValidationException("DT4", "Số điện thoại vượt quá 10 chữ số.");
    if (phone[0] != '0' || std::string_view("35789").find(phone[1]) == Text::npos)
        throw ValidationException("DT5", "Đầu số phải là 03, 05, 07, 08 hoặc 09.");
}

void checkPersonalFields(const Text& name, const Text& cid, const Text& phone) {
    checkName(name);
    checkCitizenId(cid);
    checkPhone(phone);
}

} // namespace

Employee::Employee(const Text& id, const Text& name, const Text& cid,
                   const Text& phone, EmploymentStatus state)
    : employeeId(id), fullName(name), citizenId(cid), phoneNumber(phone), status(state) {
    checkId(id);
    // Khi khôi phục hồ sơ đã nghỉ, vẫn kiểm tra dữ liệu nhưng không yêu cầu Active.
    checkPersonalFields(name, cid, phone);
    if (state != EmploymentStatus::Active && state != EmploymentStatus::Resigned)
        throw ValidationException("E_STATUS", "Trạng thái nhân viên không hợp lệ.");
}

Employee::~Employee() noexcept = default;

const Text& Employee::getEmployeeId() const { return employeeId; }
const Text& Employee::getFullName() const { return fullName; }
const Text& Employee::getCitizenId() const { return citizenId; }
const Text& Employee::getPhoneNumber() const { return phoneNumber; }
EmploymentStatus Employee::getStatus() const { return status; }
bool Employee::isActive() const { return status == EmploymentStatus::Active; }
bool Employee::needsSalesAmount() const { return false; }

void Employee::markAsResigned() {
    status = EmploymentStatus::Resigned;
}

void Employee::ensureActive() const {
    if (!isActive())
        throw ValidationException("MA5", "Không thể sửa hồ sơ nhân viên đã nghỉ việc.");
}

void Employee::validatePersonalInfo(const Text& name, const Text& cid, const Text& phone) const {
    ensureActive();
    checkPersonalFields(name, cid, phone);
}

void Employee::updatePersonalInfo(const Text& name, const Text& cid, const Text& phone) {
    validatePersonalInfo(name, cid, phone);
    // Chuẩn bị đủ ba bản sao trước khi đổi để giữ nguyên hồ sơ nếu cấp phát thất bại.
    Text newName(name), newCid(cid), newPhone(phone);
    fullName.swap(newName);
    citizenId.swap(newCid);
    phoneNumber.swap(newPhone);
}

} // namespace hr
