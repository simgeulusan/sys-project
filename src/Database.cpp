#include "Database.hpp"
#include "Logger.hpp"
#include <cstdlib>
#include <stdexcept>
#include <utility>

Database::Database(std::string connStr) : connStr_(std::move(connStr)) {}

std::string Database::buildConnectionStringFromEnv() {
    auto getEnv = [](const char* key, const char* fallback) -> std::string {
        const char* val = std::getenv(key);
        return (val && *val) ? std::string(val) : std::string(fallback);
    };

    return "host=" + getEnv("POSTGRES_HOST", "sis-postgres") +
           " port=" + getEnv("POSTGRES_PORT", "5432") +
           " dbname=" + getEnv("POSTGRES_DB", "sis_db") +
           " user=" + getEnv("POSTGRES_USER", "sis_user") +
           " password=" + getEnv("POSTGRES_PASSWORD", "sis_password");
}

pqxx::connection Database::connect() {
    return pqxx::connection(connStr_);
}

void Database::initSchema() {
    pqxx::connection conn(connStr_);
    pqxx::work tx(conn);
    tx.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "  id INTEGER PRIMARY KEY,"
        "  name VARCHAR(100) NOT NULL,"
        "  surname VARCHAR(100) NOT NULL,"
        "  department VARCHAR(100) NOT NULL,"
        "  email VARCHAR(150) UNIQUE NOT NULL,"
        "  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
        ");"
    );
    tx.commit();
    Logger::log(LogLevel::INFO, "Database schema verified.");
}

void Database::addStudent(const Student& s) {
    pqxx::connection conn(connStr_);
    pqxx::work tx(conn);

    pqxx::result existing = tx.exec_params("SELECT 1 FROM students WHERE id = $1", s.id);
    if (!existing.empty()) {
        Logger::log(LogLevel::ERROR, "addStudent failed: duplicate ID " + std::to_string(s.id));
        throw std::runtime_error("Student with ID " + std::to_string(s.id) + " already exists.");
    }

    pqxx::result existingEmail = tx.exec_params("SELECT 1 FROM students WHERE email = $1", s.email);
    if (!existingEmail.empty()) {
        Logger::log(LogLevel::ERROR, "addStudent failed: duplicate email " + s.email);
        throw std::runtime_error("Student with email " + s.email + " already exists.");
    }

    tx.exec_params(
        "INSERT INTO students (id, name, surname, department, email) VALUES ($1, $2, $3, $4, $5)",
        s.id, s.name, s.surname, s.department, s.email
    );
    tx.commit();
    Logger::log(LogLevel::INFO, "Added student id=" + std::to_string(s.id));
}

std::vector<Student> Database::listStudents() {
    pqxx::connection conn(connStr_);
    pqxx::work tx(conn);
    pqxx::result res = tx.exec("SELECT id, name, surname, department, email FROM students ORDER BY id ASC");
    std::vector<Student> list;
    list.reserve(res.size());
    for (const auto& row : res) {
        list.push_back(Student{
            row["id"].as<int>(),
            row["name"].as<std::string>(),
            row["surname"].as<std::string>(),
            row["department"].as<std::string>(),
            row["email"].as<std::string>()
        });
    }
    tx.commit();
    Logger::log(LogLevel::INFO, "Listed " + std::to_string(list.size()) + " students.");
    return list;
}

bool Database::updateStudent(int id,
                             const std::optional<std::string>& name,
                             const std::optio




cd ~/Desktop/sys-project
git checkout -b feature/fix-duplicate-check

cat << 'EOF' > src/Database.cpp
#include "Database.hpp"
#include "Logger.hpp"
#include <cstdlib>
#include <stdexcept>
#include <utility>

Database::Database(std::string connStr) : connStr_(std::move(connStr)) {}

std::string Database::buildConnectionStringFromEnv() {
    auto getEnv = [](const char* key, const char* fallback) -> std::string {
        const char* val = std::getenv(key);
        return (val && *val) ? std::string(val) : std::string(fallback);
    };

    return "host=" + getEnv("POSTGRES_HOST", "sis-postgres") +
           " port=" + getEnv("POSTGRES_PORT", "5432") +
           " dbname=" + getEnv("POSTGRES_DB", "sis_db") +
           " user=" + getEnv("POSTGRES_USER", "sis_user") +
           " password=" + getEnv("POSTGRES_PASSWORD", "sis_password");
}

pqxx::connection Database::connect() {
    return pqxx::connection(connStr_);
}

void Database::initSchema() {
    pqxx::connection conn(connStr_);
    pqxx::work tx(conn);
    tx.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "  id INTEGER PRIMARY KEY,"
        "  name VARCHAR(100) NOT NULL,"
        "  surname VARCHAR(100) NOT NULL,"
        "  department VARCHAR(100) NOT NULL,"
        "  email VARCHAR(150) UNIQUE NOT NULL,"
        "  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
        ");"
    );
    tx.commit();
    Logger::log(LogLevel::INFO, "Database schema verified.");
}

void Database::addStudent(const Student& s) {
    pqxx::connection conn(connStr_);
    pqxx::work tx(conn);

    pqxx::result existing = tx.exec_params("SELECT 1 FROM students WHERE id = $1", s.id);
    if (!existing.empty()) {
        Logger::log(LogLevel::ERROR, "addStudent failed: duplicate ID " + std::to_string(s.id));
        throw std::runtime_error("Student with ID " + std::to_string(s.id) + " already exists.");
    }

    pqxx::result existingEmail = tx.exec_params("SELECT 1 FROM students WHERE email = $1", s.email);
    if (!existingEmail.empty()) {
        Logger::log(LogLevel::ERROR, "addStudent failed: duplicate email " + s.email);
        throw std::runtime_error("Student with email " + s.email + " already exists.");
    }

    tx.exec_params(
        "INSERT INTO students (id, name, surname, department, email) VALUES ($1, $2, $3, $4, $5)",
        s.id, s.name, s.surname, s.department, s.email
    );
    tx.commit();
    Logger::log(LogLevel::INFO, "Added student id=" + std::to_string(s.id));
}

std::vector<Student> Database::listStudents() {
    pqxx::connection conn(connStr_);
    pqxx::work tx(conn);
    pqxx::result res = tx.exec("SELECT id, name, surname, department, email FROM students ORDER BY id ASC");
    std::vector<Student> list;
    list.reserve(res.size());
    for (const auto& row : res) {
        list.push_back(Student{
            row["id"].as<int>(),
            row["name"].as<std::string>(),
            row["surname"].as<std::string>(),
            row["department"].as<std::string>(),
            row["email"].as<std::string>()
        });
    }
    tx.commit();
    Logger::log(LogLevel::INFO, "Listed " + std::to_string(list.size()) + " students.");
    return list;
}

bool Database::updateStudent(int id,
                             const std::optional<std::string>& name,
                             const std::optional<std::string>& surname,
                             const std::optional<std::string>& department,
                             const std::optional<std::string>& email) {
    pqxx::connection conn(connStr_);
    pqxx::work tx(conn);
    pqxx::result cur = tx.exec_params(
        "SELECT name, surname, department, email FROM students WHERE id = $1",
        id
    );
    if (cur.empty()) {
        return false;
    }

    std::string newName = name.value_or(cur[0]["name"].as<std::string>());
    std::string newSurname = surname.value_or(cur[0]["surname"].as<std::string>());
    std::string newDept = department.value_or(cur[0]["department"].as<std::string>());
    std::string newEmail = email.value_or(cur[0]["email"].as<std::string>());

    tx.exec_params(
        "UPDATE students SET name=$1, surname=$2, department=$3, email=$4 WHERE id=$5",
        newName, newSurname, newDept, newEmail, id
    );
    tx.commit();
    Logger::log(LogLevel::INFO, "Updated student id=" + std::to_string(id));
    return true;
}

bool Database::deleteStudent(int id) {
    pqxx::connection conn(connStr_);
    pqxx::work tx(conn);
    pqxx::result res = tx.exec_params("DELETE FROM students WHERE id = $1", id);
    bool deleted = res.affected_rows() > 0;
    tx.commit();
    if (deleted) {
        Logger::log(LogLevel::INFO, "Deleted student id=" + std::to_string(id));
    }
    return deleted;
}
