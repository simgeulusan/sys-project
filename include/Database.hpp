#pragma once
#include "Student.hpp"
#include <pqxx/pqxx>
#include <optional>
#include <string>
#include <vector>

class Database {
public:
    explicit Database(std::string connStr);
    void initSchema();
    void addStudent(const Student& student);
    std::vector<Student> listStudents();
    bool updateStudent(int id,
                       const std::optional<std::string>& name,
                       const std::optional<std::string>& surname,
                       const std::optional<std::string>& department,
                       const std::optional<std::string>& email);
    bool deleteStudent(int id);

    static std::string buildConnectionStringFromEnv();

private:
    std::string connStr_;
    pqxx::connection connect();
};
