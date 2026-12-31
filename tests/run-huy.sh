#!/bin/bash
# Build và chạy test phần của Huy trên Mac hoặc Linux.
#   bash tests/run-huy.sh        chạy toàn bộ test
#   bash tests/run-huy.sh menu   mở menu để gõ thử, dữ liệu giả
# Phần nào của đồng đội đã có trong src/ thì dùng bản thật, chưa có thì dùng tests/doubles/.

cd "$(dirname "$0")/.." || exit 1
OUT=build/huy
rm -rf "$OUT" && mkdir -p "$OUT" || exit 1
FLAGS="-std=c++17 -Wall -Wextra -Wpedantic -Iinclude"
SQLITE="-lsqlite3"
case "$(uname -s)" in MINGW*|MSYS*) SQLITE="" ;; esac

compile() { g++ $FLAGS -c "$1" -o "$OUT/$2.o" || { echo "LỖI BIÊN DỊCH: $1"; exit 1; }; }

if grep -q "HRPaySystem::log" src/HRPaySystem.cpp; then
    echo "HRPaySystem thật đã có. Hãy xóa các bản tạm và chạy cả chương trình."
    exit 1
fi

# Code của Huy.
for f in attendance/CalendarUtils attendance/PayPeriod attendance/WorkDate attendance/AttendanceRecord \
         attendance/AttendanceManager employee/PartTimeEmployee \
         ui/ConsoleMenu ui/EmployeeMenu ui/AttendanceMenu; do
    compile "src/$f.cpp" "$(basename "$f")"
done
compile src/storage/SQLiteDataStore.cpp SQLiteDataStore
compile tests/doubles/HRPaySystem.cpp HRPaySystem

# Phần của đồng đội: ưu tiên bản thật.
for f in common/ValidationException employee/Employee payroll/SalaryInput \
         employee/EmployeeManager common/InputNormalizer; do
    name=$(basename "$f")
    if [ -f "src/$f.cpp" ]; then
        echo "Bản thật: $name"
        compile "src/$f.cpp" "$name"
    else
        echo "Bản tạm:  $name"
        compile "tests/doubles/$name.cpp" "$name"
    fi
done
# EmployeeManager thật cần thêm hai loại nhân viên còn lại.
for name in FullTimeEmployee SalesEmployee; do
    if [ -f "src/employee/$name.cpp" ]; then compile "src/employee/$name.cpp" "$name"; fi
done

if [ "$1" = "menu" ]; then
    g++ $FLAGS src/main.cpp "$OUT"/*.o $SQLITE -o "$OUT/menu" && "$OUT/menu"
    exit
fi

status=0
for test in attendance/test_payperiod attendance/test_workdate attendance/test_calendar \
            employee/test_parttime \
            attendance/test_attendance ui/test_menu ui/test_employee_menu; do
    echo; echo "===== $test ====="
    g++ $FLAGS "tests/$test.cpp" "$OUT"/*.o $SQLITE -o "$OUT/$(basename "$test")" &&
        "$OUT/$(basename "$test")" || status=1
done
echo
if [ $status -eq 0 ]; then echo "KẾT QUẢ CHUNG: PASS"; else echo "KẾT QUẢ CHUNG: CÓ LỖI"; fi
exit $status
