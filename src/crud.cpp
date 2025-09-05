#include "crud.hpp"
#include <iostream>

CRUD::CRUD(const std::string& host,
           const std::string& user,
           const std::string& password,
           const std::string& db)
    : host(host), user(user), password(password), db(db) {
    conn = mysql_init(nullptr);
}

CRUD::~CRUD() {
    if (conn) mysql_close(conn);
}

bool CRUD::connect() {
    if (!mysql_real_connect(conn, host.c_str(), user.c_str(), password.c_str(),
                            db.c_str(), 0, nullptr, 0)) {
        std::cerr << "MySQL connection error: " << mysql_error(conn) << std::endl;
        return false;
    }
    return true;
}

void CRUD::testQuery() {
    if (mysql_query(conn, "SELECT VERSION()")) {
        std::cerr << "Query failed: " << mysql_error(conn) << std::endl;
        return;
    }
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(res);
    std::cout << "MySQL version: " << row[0] << std::endl;
    mysql_free_result(res);
}
