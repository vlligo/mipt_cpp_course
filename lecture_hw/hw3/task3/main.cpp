/*
 * Copy assignment(Draft& operator=(const Draft& other)) uses copy-and-swap
 * Move assignment(Draft& operator=(Draft&& other)) uses move-and-swap
 * move a a preserves the original text
 */
#include <cstddef>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>

class Draft {
public:
    Draft() = default;

    Draft(const Draft& other) {
        if (other.size != 0) {
            data = new char[other.size];
            size = other.size;
            capacity = size;
            for (std::size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
    }

    Draft(Draft&& other) {
        swap(other);
    }

    Draft& operator=(const Draft& other) {
        Draft copy = other;
        swap(copy);
        return *this;
    }

    Draft& operator=(Draft&& other) {
        if (this != &other) {
            Draft moved = std::move(other);
            swap(moved);
        }
        return *this;
    }

    void swap(Draft& other) {
        std::swap(data, other.data);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }

    void append(const std::string& text) {
        std::size_t needed = size + text.size();
        if (needed > capacity) {
            std::size_t new_capacity = needed;
            if (capacity * 2 > needed) {
                new_capacity = capacity * 2;
            }
            char* new_data = new char[new_capacity];
            for (std::size_t i = 0; i < size; ++i) {
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
            capacity = new_capacity;
        }
        for (char c : text) {
            data[size] = c;
            ++size;
        }
    }

    void clear() {
        size = 0;
    }

    friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
        if (draft.size == 0) {
            return out << "(empty)";
        }
        for (std::size_t i = 0; i < draft.size; ++i) {
            out << draft.data[i];
        }
        return out;
    }

    ~Draft() {
        delete[] data;
    }

private:
    char* data = nullptr;
    std::size_t size = 0;
    std::size_t capacity = 0;
};

bool read_and_execute(std::string& command, std::istringstream& input,
                 std::map<std::string, Draft>& drafts) {
    std::string name;
    if (!(input >> name)) {
        return false;
    }
    if (command == "new") {
        drafts[name] = {};
        return true;
    }
    auto draft_it = drafts.find(name);
    if (draft_it == drafts.end()) {
        return false;
    }
    if (command == "append") {
        std::string text;
        if (input >> text) {
            draft_it->second.append(text);
            return true;
        }
        return false;
    }
    if (command == "show") {
        std::cout << draft_it->second << std::endl;
        return true;
    }
    if (command == "copy" || command == "move") {
        std::string from;
        if (input >> from) {
            auto from_it = drafts.find(from);
            if (from_it == drafts.end()) {
                return false;
            }
            if (command == "copy") {
                draft_it->second = from_it->second;
            } else {
                draft_it->second = std::move(from_it->second);
            }
            return true;
        }
        return false;
    }
    return false;
}

int main() {
    std::map<std::string, Draft> drafts;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        input >> command;
        if (command == "quit") {
            break;
        }
        if (!read_and_execute(command, input, drafts)) {
            std::cout << "error\n";
        }
    }
    return 0;
}
