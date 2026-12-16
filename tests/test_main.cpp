#include "Database.hpp"
#include "Validator.hpp"
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

static int passed = 0;

#define RUN_TEST(fn) do { \
    fn(); \
    ++passed; \
    std::cout << "[PASS] " << #fn << '\n'; \
} while (0)

void test_valid_id_positive() {
    int id = 0;
    assert(Validator::isValidId("1001", id));
    assert(id == 1001);
    assert(Validator::isValidId("1", id));
    assert(id == 1);
}

void test_invalid_id_rejected() {
    int id = 0;
    assert(!Validator::isValidId("0", id));
    assert(!Validator::isValidId("-5", id));
    assert(!Validator::isValidId("abc", id));
    assert(!Validator::isValidId("", id));
}

void test_non_empty_strings() {
    assert(Validator::isNonEmpty("Ali"));
    assert(Validator::isNonEmpty(" Computer Science "));
    assert(!Validator::isNonEmpty(""));
    assert(!Validator::isNonEmpty("   \t\n"));
}

void test_valid_emails() {
    assert(Validator::isValidEmail("ali@school.edu"));
    assert(Validator::isValidEmail("simge.ulusan@stu.fbu.edu.tr"));
    assert(Validator::isValidEmail("user_1+test@domain.com"));
}

void test_invalid_emails() {
    assert(!Validator::isValidEmail("alischool.edu"));
    assert(!Validator::isValidEmail("ali@"));
    assert(!Validator::isValidEmail("@school.edu"));
    assert(!Validator::isValidEmail("ali@school"));
}

void test_connection_string_builder() {
    std::string conn = Database::buildConnectionStringFromEnv();
    assert(conn.find("dbname=") != std::string::npos);
    assert(conn.find("user=") != std::string::npos);
}

void test_db_add_and_list(Database& db) {
    db.deleteStudent(9001);
    Student s{9001, "Test", "User", "CSE", "test9001@school.edu"};
    db.addStudent(s);

    auto list = db.listStudents();
    bool found = false;
    for (const auto& item : list) {
        if (item.id == 9001 && item.name == "Test" && item.email == "test9001@school.edu") {
            found = true;
        }
    }
    assert(found);
}

void test_db_update(Database& db) {
    bool updated = db.updateStudent(9001, std::nullopt, std::nullopt, std::string("ECE"), std::string("updated9001@school.edu"));
    assert(updated);

    auto list = db.listStudents();
    bool found = false;
    for (const auto& item : list) {
        if (item.id == 9001 && item.department == "ECE" && item.email == "updated9001@school.edu") {
            found = true;
        }
    }
    assert(found);
}

void test_db_duplicate_id_rollback(Database& db) {
    bool threw = false;
    try {
        Student dup{9001, "Dup", "User", "CSE", "dup9001@school.edu"};
        db.addStudent(dup);
    } catch (const std::exception&) {
        threw = true;
    }
    assert(threw);
}

void test_db_delete(Database& db) {
    assert(db.deleteStudent(9001));
    assert(!db.deleteStudent(9001));
}

int main() {
    RUN_TEST(test_valid_id_positive);
    RUN_TEST(test_invalid_id_rejected);
    RUN_TEST(test_non_empty_strings);
    RUN_TEST(test_valid_emails);
    RUN_TEST(test_invalid_emails);
    RUN_TEST(test_connection_string_builder);

    const char* runInt = std::getenv("SIS_RUN_INTEGRATION_TESTS");
    if (runInt && std::string(runInt) == "1") {
        Database db(Database::buildConnectionStringFromEnv());
        db.initSchema();
        test_db_add_and_list(db); ++passed; std::cout << "[PASS] test_db_add_and_list\n";
        test_db_update(db); ++passed; std::cout << "[PASS] test_db_update\n";
        test_db_duplicate_id_rollback(db); ++passed; std::cout << "[PASS] test_db_duplicate_id_rollback\n";
        test_db_delete(db); ++passed; std::cout << "[PASS] test_db_delete\n";
    } else {
        std::cout << "[SKIP] Integration tests skipped (set SIS_RUN_INTEGRATION_TESTS=1 to run).\n";
    }

    std::cout << "Total passed tests: " << passed << '\n';
    return 0;
}
