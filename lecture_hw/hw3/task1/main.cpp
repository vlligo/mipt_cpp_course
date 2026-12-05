/*
 * Custom command added: best
 * prints the entry with the highest score, in case of equal score returns the first entry
 * raises StateError for an empty journal
 */

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct LabError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct ParseError : LabError {
    using LabError::LabError;
};

struct RangeError : LabError {
    using LabError::LabError;
};

struct StateError : LabError {
    using LabError::LabError;
};

struct Entry {
    int id;
    int score;
};

void check_for_end(std::istringstream& input) {
    std::string extra;
    if (input >> extra) {
        throw ParseError("extra argument passed");
    }
}

void add_entry(std::vector<Entry>& journal, std::istringstream& input) {
    Entry entry{};
    if (!(input >> entry.id >> entry.score)) {
        throw ParseError("invalid arguments for add command");
    }
    check_for_end(input);
    if (entry.score < 0 || entry.score > 10) {
        throw RangeError("score out of range");
    }
    journal.push_back(entry);
}

void undo_entry(std::vector<Entry>& journal) {
    if (journal.empty()) {
        throw StateError("nothing to undo");
    }
    journal.pop_back();
}

void list_entries(const std::vector<Entry>& journal) {
    if (journal.empty()) {
        std::cout << "(empty)" << std::endl;
        return;
    }
    bool not_first = false;
    for (const Entry& entry : journal) {
        if (not_first) {
            std::cout << " ";
        } else {
          not_first = true;
        }
        std::cout << entry.id << ':' << entry.score;
    }
    std::cout << '\n';
}

void print_best(const std::vector<Entry>& journal) {
    if (journal.empty()) {
        throw StateError("empty journal");
    }
    auto best = journal.begin();
    for (auto it = journal.begin(); it != journal.end(); ++it) {
        if (it->score > best->score) {
            best = it;
        }
    }
    std::cout << best->id << ':' << best->score << std::endl;
}


int main() {
    std::vector<Entry> journal;
    std::string line;
    while (std::getline(std::cin, line)) {
        try {
            std::istringstream input(line);
            std::string command;
            if (!(input >> command)) {
                throw ParseError("no command entered");
            }
            if (command == "add") {
                add_entry(journal, input);
            } else if (command == "undo") {
                check_for_end(input);
                undo_entry(journal);
            } else if (command == "list") {
                check_for_end(input);
                list_entries(journal);
            } else if (command == "best") {
                check_for_end(input);
                print_best(journal);
            } else if (command == "stop") {
                check_for_end(input);
                break;
            } else {
                throw ParseError("unknown command");
            }
        } catch (const LabError& error) {
            std::cout << "error: " << error.what() << '\n';
        }
    }
    return 0;
}
