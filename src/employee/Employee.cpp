#include "employee/Employee.h"

#include <string_view>

namespace hr
{
    namespace
    {

        constexpr char digits[] = "0123456789";

        bool isBlank(const Text &value)
        {
            return value.find_first_not_of(" \t\r\n\f\v") == Text::npos;
        }

        void checkId(const Text &id)
        {
            if (isBlank(id))
                throw ValidationException("MA1", "Ma nhan vien khong duoc trong.");
            if (id.size() != 5 || id.compare(0, 2, "NV") != 0 ||
                id.find_first_not_of(digits, 2) != Text::npos)
                throw ValidationException("MA2", "Ma nhan vien phai gom NV va 3 chu so.");
        }

        void checkName(const Text &name)
        {
            if (isBlank(name))
                throw ValidationException("HT1", "Ho ten khong duoc trong.");
            if (name.find_first_of(digits) != Text::npos)
                throw ValidationException("HT2", "Ho ten khong duoc chua so.");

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

        void checkPersonalFields(const Text &name, const Text &cid, const Text &phone)
        {
            checkName(name);
            checkCitizenId(cid);
            checkPhone(phone);
        }

    } // namespace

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

    Employee::~Employee() noexcept = default;

    const Text &Employee::getEmployeeId() const { return employeeId; }
    const Text &Employee::getFullName() const { return fullName; }
    const Text &Employee::getCitizenId() const { return citizenId; }
    const Text &Employee::getPhoneNumber() const { return phoneNumber; }
    EmploymentStatus Employee::getStatus() const { return status; }
    bool Employee::isActive() const { return status == EmploymentStatus::Active; }
    bool Employee::needsSalesAmount() const { return false; }

    void Employee::markAsResigned()
    {
        status = EmploymentStatus::Resigned;
    }

    void Employee::ensureActive() const
    {
        if (!isActive())
            throw ValidationException("MA5", "Khong the sua ho so nhan vien da nghi viec.");
    }

    void Employee::validatePersonalInfo(const Text &name, const Text &cid, const Text &phone) const
    {
        ensureActive();
        checkPersonalFields(name, cid, phone);
    }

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
