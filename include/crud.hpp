#pragma once
#include <mysql/mysql.h>
#include <string>

class CRUD {
public:
    CRUD(const std::string& host,
         const std::string& user,
         const std::string& password,
         const std::string& db);

    ~CRUD();

    bool connect();
    void testQuery();

private:
    MYSQL* conn;
    std::string host, user, password, db;
};
