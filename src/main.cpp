#include "crud.hpp"
#include <iostream>

int main() {
    CRUD db("localhost", "pablo", "password", "demo");

    if (!db.connect()) {
        return 1;
    }

    db.testQuery();
    return 0;
}
