#pragma once
#include <windows.h>
#include <string>
#include <vector>

class Database {
private:
    HINSTANCE hOdbcLib;
    void* hEnv;
    void* hDbc;
    bool connected;
    std::string lastError;

public:
    Database();
    ~Database();

    bool connect(const std::string& server, const std::string& database,
        const std::string& user = "", const std::string& password = "");
    void disconnect();
    bool isConnected() const { return connected; }
    std::string getLastError() const { return lastError; }

    bool exec(const std::string& sql);
    bool query(const std::string& sql, std::vector<std::vector<std::string>>& result);
    std::string scalar(const std::string& sql);
};