#include "HRPaySystem.h"
#include "common/ValidationException.h"
#include "ui/ConsoleMenu.h"
#include "../doubles/SalesInputDoubles.h"

#include <iostream>
#include <sstream>
#include <string>

namespace {

int gPassed = 0;
int gFailed = 0;

void report(const std::string& name, bool ok, const std::string& detail = "") {
    if (ok) {
        ++gPassed;
        std::cout << "[PASS] " << name << "\n";
    } else {
        ++gFailed;
        std::cout << "[FAIL] " << name;
        if (!detail.empty()) {
            std::cout << " -> " << detail;
        }
        std::cout << "\n";
    }
}

class StdStreamRedirect {
private:
    std::streambuf* oldCin;
    std::streambuf* oldCout;
    std::istringstream inStream;
    std::ostringstream outStream;

public:
    explicit StdStreamRedirect(const std::string& inputText)
        : oldCin(std::cin.rdbuf()),
          oldCout(std::cout.rdbuf()),
          inStream(inputText) {
        std::cin.rdbuf(inStream.rdbuf());
        std::cout.rdbuf(outStream.rdbuf());
    }

    ~StdStreamRedirect() {
        std::cin.rdbuf(oldCin);
        std::cout.rdbuf(oldCout);
    }

    std::string output() const {
        return outStream.str();
    }
};

struct RunOutcome {
    bool threwValidation = false;
    std::string errorCode;
    std::string errorMessage;
    std::string stdoutText;
    bool hasResult = false;
    hr::Sales result;
};

RunOutcome runAskSales(
    const hr::Ids& requiredIds,
    const hr::Sales& savedSales,
    const std::string& stdinText) {
    hr::test_doubles::resetSalesInputHarness();
    auto& h = hr::test_doubles::salesInputHarness();
    h.requiredIds = requiredIds;
    h.savedByPeriod = savedSales;
    h.period = hr::PayPeriod(12, 2026);
    h.filterId = "";

    hr::HRPaySystem app("data/local/test.db");
    hr::ConsoleMenu menu(app);

    RunOutcome out;
    {
        StdStreamRedirect redirect(stdinText);
        try {
            menu.run();
        } catch (const hr::ValidationException& ex) {
            out.threwValidation = true;
            out.errorCode = ex.getErrorCode();
            out.errorMessage = ex.what();
        }
        out.stdoutText = redirect.output();
    }

    out.hasResult = h.hasResult;
    out.result = h.lastResult;
    return out;
}

} // namespace

int main() {
    // M03 phần 1: Chưa có doanh số cũ -> Enter báo DS1, hỏi lại, nhập 0 -> nhận 0.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "\n0\n");
        const bool hasDs1 =
            out.stdoutText.find("[DS1] Hãy nhập doanh số, không có thì nhập 0.") !=
            std::string::npos;
        report(
            "M03a: Enter khi chưa có DS -> hiện DS1, nhập 0 -> nhận 0",
            !out.threwValidation && out.hasResult && hasDs1 &&
                out.result.size() == 1 && out.result.at("NV003") == 0);
    }

    // M03 phần 2: Đã có doanh số cũ bằng 0 -> Enter giữ nguyên 0.
    {
        const RunOutcome out = runAskSales({"NV003"}, {{"NV003", 0}}, "\n");
        report(
            "M03b: Lần sau đã có DS = 0, bấm Enter -> vẫn giữ 0",
            !out.threwValidation && out.hasResult &&
                out.result.size() == 1 && out.result.at("NV003") == 0);
    }

    // Nhập 0 thay được giá trị cũ khác 0.
    {
        const RunOutcome out = runAskSales({"NV003"}, {{"NV003", 70000000}}, "0\r\n");
        report(
            "Nhập 0 thay được giá trị cũ khác 0",
            !out.threwValidation && out.hasResult &&
                out.result.size() == 1 && out.result.at("NV003") == 0);
    }

    // Bỏ trống (kèm khoảng trắng và \r) khi đã có giá trị cũ khác 0 -> giữ giá trị cũ.
    {
        const RunOutcome out = runAskSales({"NV003"}, {{"NV003", 70000000}}, "   \r\n");
        report(
            "Bỏ trống với giá trị cũ khác 0 -> giữ nguyên giá trị cũ",
            !out.threwValidation && out.hasResult &&
                out.result.size() == 1 && out.result.at("NV003") == 70000000);
    }

    // Nhập sai định dạng "abc" -> hiện DS2, hỏi lại đúng người đó, nhập hợp lệ -> thành công.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "abc\n70000000\n");
        const bool hasDs2 = out.stdoutText.find("[DS2]") != std::string::npos;
        report(
            "Nhập \"abc\" -> hiện DS2, hỏi lại và nhận 70.000.000",
            !out.threwValidation && out.hasResult && hasDs2 &&
                out.result.size() == 1 && out.result.at("NV003") == 70000000);
    }

    // Nhập số âm "-5" -> hiện DS3, hỏi lại đúng người đó, nhập hợp lệ -> thành công.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "-5\n50000000\n");
        const bool hasDs3 = out.stdoutText.find("[DS3]") != std::string::npos;
        report(
            "Nhập \"-5\" -> hiện DS3, hỏi lại và nhận 50.000.000",
            !out.threwValidation && out.hasResult && hasDs3 &&
                out.result.size() == 1 && out.result.at("NV003") == 50000000);
    }

    // Hủy bằng "H" -> E_CANCEL, không có kết quả.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "H\n");
        report(
            "Hủy bằng \"H\" -> E_CANCEL và không có kết quả",
            out.threwValidation && out.errorCode == "E_CANCEL" && !out.hasResult);
    }

    // Hủy bằng "h" (có khoảng trắng và \r) -> E_CANCEL, không có kết quả.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "  h \r\n");
        report(
            "Hủy bằng \"h\" -> E_CANCEL và không có kết quả",
            out.threwValidation && out.errorCode == "E_CANCEL" && !out.hasResult);
    }

    // Hủy khi EOF -> E_CANCEL, không lặp vô hạn.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "");
        report(
            "EOF -> E_CANCEL, không lặp vô hạn",
            out.threwValidation && out.errorCode == "E_CANCEL" && !out.hasResult);
    }

    // Hai người, hủy ở người thứ hai -> E_CANCEL và không trả map dở dang.
    {
        const RunOutcome out = runAskSales({"NV003", "NV004"}, {}, "70000000\nH\n");
        report(
            "Hai người, hủy ở người thứ hai -> E_CANCEL và không có kết quả",
            out.threwValidation && out.errorCode == "E_CANCEL" &&
                !out.hasResult && out.result.empty());
    }

    // Hai người, người đầu giữ giá trị cũ, người hai nhập mới -> kết quả đủ cả hai.
    {
        const RunOutcome out = runAskSales(
            {"NV003", "NV004"},
            {{"NV003", 70000000}},
            "\n25000000\n");
        report(
            "Hai người (giữ cũ + nhập mới) -> kết quả đúng đủ 2 mã",
            !out.threwValidation && out.hasResult &&
                out.result.size() == 2 &&
                out.result.at("NV003") == 70000000 &&
                out.result.at("NV004") == 25000000);
    }

    // Danh sách rỗng -> trả map rỗng, không hỏi.
    {
        const RunOutcome out = runAskSales({}, {{"NV003", 70000000}}, "");
        report(
            "Danh sách rỗng -> trả map rỗng, không hỏi",
            !out.threwValidation && out.hasResult &&
                out.result.empty() && out.stdoutText.empty());
    }

    // Nhập "-5" rồi "12" -> hiện [DS3], kết quả cuối là 12, không lọt giá trị âm.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "-5\n12\n");
        const bool hasDs3 = out.stdoutText.find("[DS3]") != std::string::npos;
        report(
            "Nhập \"-5\" rồi \"12\" -> hiện DS3 và kết quả cuối là 12",
            !out.threwValidation && out.hasResult && hasDs3 &&
                out.result.size() == 1 && out.result.at("NV003") == 12);
    }

    // Nhập "-5" rồi "H" -> E_CANCEL, không có kết quả.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "-5\nH\n");
        const bool hasDs3 = out.stdoutText.find("[DS3]") != std::string::npos;
        report(
            "Nhập \"-5\" rồi \"H\" -> hiện DS3, ném E_CANCEL và không có kết quả",
            out.threwValidation && out.errorCode == "E_CANCEL" && hasDs3 &&
                !out.hasResult && out.result.empty());
    }

    // Nhập "-0" -> chấp nhận như 0.
    {
        const RunOutcome out = runAskSales({"NV003"}, {}, "-0\n");
        report(
            "Nhập \"-0\" -> chấp nhận như 0",
            !out.threwValidation && out.hasResult &&
                out.result.size() == 1 && out.result.at("NV003") == 0);
    }

    // Có doanh số cũ 70.000.000, nhập "-1" rồi Enter -> báo DS3, rồi giữ 70.000.000.
    {
        const RunOutcome out = runAskSales({"NV003"}, {{"NV003", 70000000}}, "-1\n\n");
        const bool hasDs3 = out.stdoutText.find("[DS3]") != std::string::npos;
        report(
            "DS cũ 70.000.000, nhập \"-1\" rồi Enter -> báo DS3 và giữ 70.000.000",
            !out.threwValidation && out.hasResult && hasDs3 &&
                out.result.size() == 1 && out.result.at("NV003") == 70000000);
    }

    std::cout << "\nTổng kết SalesInputTest: " << gPassed << " PASS, " << gFailed << " FAIL.\n";
    return gFailed == 0 ? 0 : 1;
}
