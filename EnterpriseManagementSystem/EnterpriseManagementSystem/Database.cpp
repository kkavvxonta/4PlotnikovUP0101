#include "Database.h"
#include <sql.h>
#include <sqlext.h>
#include <vector>
#include <string>
#include <iostream>

using namespace std;

// Константы ODBC
#define SQL_HANDLE_ENV 1
#define SQL_HANDLE_DBC 2
#define SQL_HANDLE_STMT 3
#define SQL_ATTR_ODBC_VERSION 200
#define SQL_OV_ODBC3 3
#define SQL_NTS -3
#define SQL_DRIVER_NOPROMPT 0
#define SQL_SUCCESS 0
#define SQL_SUCCESS_WITH_INFO 1
#define SQL_C_CHAR 1

Database::Database() : hOdbcLib(nullptr), hEnv(nullptr), hDbc(nullptr), connected(false) {
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);
}

Database::~Database() {
    disconnect();
    if (hDbc) SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    if (hEnv) SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
}

bool Database::connect(const std::string& server, const std::string& database,
    const std::string& user, const std::string& password) {
    if (connected) disconnect();

    std::string connStr;
    if (user.empty()) {
        connStr = "DRIVER={SQL Server};SERVER=" + server + ";DATABASE=" + database + ";Trusted_Connection=yes;";
    }
    else {
        connStr = "DRIVER={SQL Server};SERVER=" + server + ";DATABASE=" + database + ";UID=" + user + ";PWD=" + password + ";";
    }

    SQLRETURN ret = SQLDriverConnectA(hDbc, NULL, (SQLCHAR*)connStr.c_str(), SQL_NTS,
        NULL, 0, NULL, SQL_DRIVER_NOPROMPT);

    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        connected = true;
        return true;
    }
    return false;
}

void Database::disconnect() {
    if (connected) {
        SQLDisconnect(hDbc);
        connected = false;
    }
}

bool Database::exec(const std::string& sql) {
    if (!connected) return false;

    SQLHSTMT hStmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    SQLRETURN ret = SQLExecDirectA(hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

    if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
        // Получаем ошибку
        SQLCHAR sqlState[6];
        SQLINTEGER nativeError;
        SQLCHAR message[256];
        SQLSMALLINT textLen;
        SQLGetDiagRecA(SQL_HANDLE_STMT, hStmt, 1, sqlState, &nativeError, message, sizeof(message), &textLen);
        cout << "\n=== ОШИБКА SQL ===\n";
        cout << "Сообщение: " << message << "\n";
        cout << "Код ошибки: " << nativeError << "\n";
        cout << "SQL State: " << sqlState << "\n";
        cout << "Запрос: " << sql << "\n";
        cout << "=================\n";
        SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
        return false;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    return true;
}

bool Database::query(const std::string& sql, std::vector<std::vector<std::string>>& result) {
    cout << "=== QUERY ===\n";
    cout << "SQL: " << sql << "\n";

    if (!connected) return false;

    SQLHSTMT hStmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

    SQLRETURN ret = SQLExecDirectA(hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);
    if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
        cout << "SQLExecDirect failed: " << ret << "\n";
        SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
        return false;
    }

    // Получаем количество столбцов
    SQLSMALLINT numCols;
    SQLNumResultCols(hStmt, &numCols);
    cout << "Number of columns: " << numCols << "\n";

    // Читаем данные
    int rowCount = 0;
    while (true) {
        ret = SQLFetch(hStmt);
        if (ret != SQL_SUCCESS) break;

        rowCount++;
        std::vector<std::string> row;
        for (int i = 1; i <= numCols; i++) {
            char data[256] = { 0 };
            SQLGetData(hStmt, i, SQL_C_CHAR, data, sizeof(data), NULL);
            row.push_back(std::string(data));
            cout << "Row " << rowCount << ", Col " << i << ": " << data << "\n";
        }
        result.push_back(row);
    }

    cout << "Total rows: " << rowCount << "\n";
    cout << "============\n";

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    return true;
}

std::string Database::scalar(const std::string& sql) {
    std::vector<std::vector<std::string>> result;
    if (query(sql, result) && !result.empty() && !result[0].empty()) {
        return result[0][0];
    }
    return "";
}