#pragma once

// D3-01 • Leader
// Tập hợp các khai báo để dùng với bộ kiểm thử D3. Không cần định nghĩa api.cpp.

#include "common/Types.h"
#include "payroll/SalaryUpdateInput.h"
#include "common/ValidationException.h"
#include "attendance/PayPeriod.h"
#include "attendance/WorkDate.h"
#include "payroll/SalaryInput.h"
#include "employee/Employee.h"
#include "employee/FullTimeEmployee.h"
#include "employee/PartTimeEmployee.h"
#include "employee/SalesEmployee.h"
#include "attendance/AttendanceRecord.h"
#include "payroll/PayrollRecord.h"
#include "payroll/PayrollCsvExporter.h"
#include "employee/EmployeeManager.h"
#include "attendance/AttendanceManager.h"
#include "storage/SQLiteDataStore.h"
#include "payroll/PayrollManager.h"
#include "common/InputNormalizer.h"
#include "HRPaySystem.h"
#include "ui/ConsoleMenu.h"
