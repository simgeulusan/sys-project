#include "Database.hpp"
#include "Logger.hpp"
#include "Validator.hpp"
#include <iomanip>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>

static void printHelp() {
    std::cout << "Student Information System (SIS) CLI\n"
              << "Usage:\n"
              << "  sis add --id <ID> --name <NAME> --surname <SURNAME> --dept <DEPT> --email <EMAIL>\n"
              << "  sis list\n"
              << "  sis update --id <ID> [--name <NAME>] [--surname <SURNAME>] [--dept <DEPT>] [--email <EMAIL>]\n"
              << "  sis delete --id <ID>\n";
}

static std::unordered_map<std::string, std::string> parseFlags(int argc, char* argv[], int startIdx) {
    std::unordered_map<std::string, std::string> flags;
    for (int i = startIdx; i < argc; ++i) {
        std::string key = argv[i];
        if (key.rfind("--", 0) == 0 && i + 1 < argc) {
            flags[key] = argv[++i];
        } else {
            throw std::invalid_argument("Invalid or incomplete argument: " + key);
        }
    }
    return flags;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printHelp();
        return 1;
    }

    std::string cmd = argv[1];
    if (cmd == "--help" || cmd == "-h") {
        printHelp();
        return 0;
    }

    try {
        Database db(Database::buildConnectionStringFromEnv());
        db.initSchema();

        if (cmd == "add") {
            auto flags = parseFlags(argc, argv, 2);
            int id = 0;
            if (!flags.count("--id") || !Validator::isValidId(flags["--id"], id)) {
                std::cerr << "Error: --id must be a positive integer.\n";
                return 1;
            }
            if (!flags.count("--name") || !Validator::isNonEmpty(flags["--name"]) ||
                !flags.count("--surname") || !Validator::isNonEmpty(flags["--surname"]) ||
                !flags.count("--dept") || !Validator::isNonEmpty(flags["--dept"])) {
                std::cerr << "Error: --name, --surname, and --dept are required and cannot be empty.\n";
                return 1;
            }
            if (!flags.count("--email") || !Validator::isValidEmail(flags["--email"])) {
                std::cerr << "Error: valid --email is required.\n";
                return 1;
            }

            Student s{id, flags["--name"], flags["--surname"], flags["--dept"], flags["--email"]};
            db.addStudent(s);
            std::cout << "Student added successfully (ID: " << id << ").\n";
        } else if (cmd == "list") {
            auto students = db.listStudents();
            if (students.empty()) {
                std::cout << "No students found.\n";
                return 0;
            }
            std::cout << std::left
                      << std::setw(8) << "ID"
                      << std::setw(15) << "NAME"
                      << std::setw(15) << "SURNAME"
                      << std::setw(12) << "DEPT"
                      << "EMAIL\n";
            std::cout << std::string(65, '-') << '\n';
            for (const auto& s : students) {
                std::cout << std::left
                          << std::setw(8) << s.id
                          << std::setw(15) << s.name
                          << std::setw(15) << s.surname
                          << std::setw(12) << s.department
                          << s.email << '\n';
            }
        } else if (cmd == "update") {
            auto flags = parseFlags(argc, argv, 2);
            int id = 0;
            if (!flags.count("--id") || !Validator::isValidId(flags["--id"], id)) {
                std::cerr << "Error: --id must be a positive integer.\n";
                return 1;
            }

            std::optional<std::string> name, surname, dept, email;
            if (flags.count("--name")) {
                if (!Validator::isNonEmpty(flags["--name"])) { std::cerr << "Error: --name cannot be empty.\n"; return 1; }
                name = flags["--name"];
            }
            if (flags.count("--surname")) {
                if (!Validator::isNonEmpty(flags["--surname"])) { std::cerr << "Error: --surname cannot be empty.\n"; return 1; }
                surname = flags["--surname"];
            }
            if (flags.count("--dept")) {
                if (!Validator::isNonEmpty(flags["--dept"])) { std::cerr << "Error: --dept cannot be empty.\n"; return 1; }
                dept = flags["--dept"];
            }
            if (flags.count("--email")) {
                if (!Validator::isValidEmail(flags["--email"])) { std::cerr << "Error: invalid --email.\n"; return 1; }
                email = flags["--email"];
            }

            if (!name && !surname && !dept && !email) {
                std::cerr << "Error: provide at least one field to update.\n";
                return 1;
            }

            if (db.updateStudent(id, name, surname, dept, email)) {
                std::cout << "Student updated successfully (ID: " << id << ").\n";
            } else {
                std::cerr << "Student not found (ID: " << id << ").\n";
                return 1;
            }
        } else if (cmd == "delete") {
            auto flags = parseFlags(argc, argv, 2);
            int id = 0;
            if (!flags.count("--id") || !Validator::isValidId(flags["--id"], id)) {
                std::cerr << "Error: --id must be a positive integer.\n";
                return 1;
            }
            if (db.deleteStudent(id)) {
                std::cout << "Student deleted successfully (ID: " << id << ").\n";
            } else {
                std::cerr << "Student not found (ID: " << id << ").\n";
                return 1;
            }
        } else {
            std::cerr << "Unknown command: " << cmd << '\n';
            printHelp();
            return 1;
        }
    } catch (const std::exception& e) {
        Logger::log(LogLevel::ERROR, std::string("Operation failed: ") + e.what());
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
