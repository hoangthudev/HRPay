#include "employee/Employee.h"

#include <string_view>

namespace hr
{
    namespace
    {

        constexpr char digits[] = "0123456789";

        // [x] D3-01 isBlank nhận ra cả chuỗi rỗng lẫn chuỗi chỉ có khoảng trắng, tab hoặc xuống dòng.
        bool isBlank(const Text &value)
        {
            return value.find_first_not_of(" \t\r\n\f\v") == Text::npos;
        }

        // [x] D3-01 checkId báo MA1 nếu bỏ trống, MA2 nếu mã không theo mẫu NV và ba chữ số.
        void checkId(const Text &id)
        {
            if (isBlank(id))
                throw ValidationException("MA1", "Ma nhan vien khong duoc trong.");
            if (id.size() != 5 || id.compare(0, 2, "NV") != 0 ||
                id.find_first_not_of(digits, 2) != Text::npos)
                throw ValidationException("MA2", "Ma nhan vien phai gom NV va 3 chu so.");
        }

        // [x] D3-01 checkName yêu cầu ít nhất hai từ, chỉ dùng chữ A–Z, a–z và dấu cách.
        void checkName(const Text &name)
        {
            if (isBlank(name))
                throw ValidationException("HT1", "Ho ten khong duoc trong.");
            if (name.find_first_of(digits) != Text::npos)
                throw ValidationException("HT2", "Ho ten khong duoc chua so.");

            // Chỉ đếm chữ cái đầu mỗi từ để nhiều dấu cách liên tiếp không làm tăng số từ.
            std::size_t words = 0;
            bool inWord = false;
            for (char ch : name)
            {
                if (ch == ' ')
                {
                    inWord = false;
                    continue;
                }
                if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')))
                    throw ValidationException("HT3", "Ho ten chi gom chu cai A-Z, a-z va khoang trang.");
                if (!inWord)
                    ++words;
                inWord = true;
            }
            if (words < 2)
                throw ValidationException("HT4", "Ho ten phai co it nhat hai tu.");
        }

        // [x] D3-01 checkCitizenId yêu cầu đúng 12 chữ số và phân biệt thiếu số (CC3) với thừa số (CC4).
        void checkCitizenId(const Text &cid)
        {
            if (isBlank(cid))
                throw ValidationException("CC1", "CCCD khong duoc trong.");
            if (cid.find_first_not_of(digits) != Text::npos)
                throw ValidationException("CC2", "CCCD chi duoc chua chu so.");
            if (cid.size() < 12)
                throw ValidationException("CC3", "CCCD thieu chu so, can du 12 so.");
            if (cid.size() > 12)
                throw ValidationException("CC4", "CCCD vuot qua 12 chu so.");
        }

        // [x] D3-01 checkPhone kiểm tra đủ 10 chữ số trước khi đọc hai ký tự đầu để xét đầu số.
        void checkPhone(const Text &phone)
        {
            if (isBlank(phone))
                throw ValidationException("DT1", "So dien thoai khong duoc trong.");
            if (phone.find_first_not_of(digits) != Text::npos)
                throw ValidationException("DT2", "So dien thoai chi duoc chua chu so.");
            if (phone.size() < 10)
                throw ValidationException("DT3", "So dien thoai thieu chu so, can du 10 so.");
            if (phone.size() > 10)
                throw ValidationException("DT4", "So dien thoai vuot qua 10 chu so.");
            if (phone[0] != '0' || std::string_view("35789").find(phone[1]) == Text::npos)
                throw ValidationException("DT5", "Dau so phai la 03, 05, 07, 08 hoac 09.");
        }

        // [x] D3-01 checkPersonalFields kiểm tra lần lượt họ tên, CCCD và điện thoại. Lỗi đầu tiên sẽ dừng kiểm tra.
        void checkPersonalFields(const Text &name, const Text &cid, const Text &phone)
        {
            checkName(name);
            checkCitizenId(cid);
            checkPhone(phone);
        }

    } // namespace

    // [x] D3-01 Employee kiểm tra mã, thông tin cá nhân và trạng thái ngay khi tạo hoặc nạp hồ sơ.
    Employee::Employee(const Text &id, const Text &name, const Text &cid,
                       const Text &phone, EmploymentStatus state)
        : employeeId(id), fullName(name), citizenId(cid), phoneNumber(phone), status(state)
    {
        checkId(id);
        // Khi khôi phục hồ sơ đã nghỉ, vẫn kiểm tra dữ liệu nhưng không yêu cầu Active.
        checkPersonalFields(name, cid, phone);
        if (state != EmploymentStatus::Active && state != EmploymentStatus::Resigned)
            throw ValidationException("E_STATUS", "Trang thai nhan vien khong hop le.");
    }

    // [x] D3-01 ~Employee là hàm hủy ảo để khi xóa qua con trỏ Employee*, hàm hủy lớp con cũng chạy.
    Employee::~Employee() noexcept = default;

    // [x] D3-01 getEmployeeId trả về tham chiếu chỉ đọc để tra cứu mã mà không sao chép chuỗi.
    const Text &Employee::getEmployeeId() const { return employeeId; }
    // [x] D3-01 getFullName cho phép đọc tên. Muốn đổi tên phải qua updatePersonalInfo.
    const Text &Employee::getFullName() const { return fullName; }
    // [x] D3-01 getCitizenId trả CCCD dạng chuỗi để giữ các số 0 ở đầu.
    const Text &Employee::getCitizenId() const { return citizenId; }
    // [x] D3-01 getPhoneNumber trả số điện thoại đã lưu, kể cả số 0 đầu tiên.
    const Text &Employee::getPhoneNumber() const { return phoneNumber; }
    // [x] D3-01 getStatus trả về trạng thái Active hoặc Resigned.
    EmploymentStatus Employee::getStatus() const { return status; }
    // [x] D3-01 isActive trả về true khi nhân viên còn làm việc.
    bool Employee::isActive() const { return status == EmploymentStatus::Active; }
    // [x] D3-01 needsSalesAmount mặc định trả về false. Lớp bán hàng có thể ghi đè để yêu cầu doanh số.
    bool Employee::needsSalesAmount() const { return false; }

    // [x] D3-01 markAsResigned chuyển sang trạng thái nghỉ việc và giữ lại hồ sơ cho các kỳ cũ.
    void Employee::markAsResigned()
    {
        status = EmploymentStatus::Resigned;
    }

    // [x] D3-01 ensureActive báo MA5 nếu có yêu cầu sửa hồ sơ đã nghỉ việc.
    void Employee::ensureActive() const
    {
        if (!isActive())
            throw ValidationException("MA5", "Khong the sua ho so nhan vien da nghi viec.");
    }

    // [x] D3-01 validatePersonalInfo kiểm tra quyền sửa và dữ liệu mới mà chưa ghi vào hồ sơ.
    void Employee::validatePersonalInfo(const Text &name, const Text &cid, const Text &phone) const
    {
        ensureActive();
        checkPersonalFields(name, cid, phone);
    }

    // [x] D3-01 updatePersonalInfo chỉ thay cả ba trường sau khi mọi kiểm tra đều thành công.
    void Employee::updatePersonalInfo(const Text &name, const Text &cid, const Text &phone)
    {
        validatePersonalInfo(name, cid, phone);
        // Chuẩn bị đủ ba bản sao trước khi đổi để giữ nguyên hồ sơ nếu cấp phát thất bại.
        Text newName(name), newCid(cid), newPhone(phone);
        fullName.swap(newName);
        citizenId.swap(newCid);
        phoneNumber.swap(newPhone);
    }

} // namespace hr
