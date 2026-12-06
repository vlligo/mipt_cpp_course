/* Element requires insertion into std::ostream.
 * Pair<std::vector<int>, int> is rejected because std::vector has no
 * standard << for the std::ostream
 *
 * Extra command: swap(other). It swaps self with other
 */
#include <concepts>
#include <iostream>
#include <sstream>
#include <utility>
#include <string>
#include <vector>

template<typename T>
concept Element = requires(std::ostream& out, const T& value) { out << value; };

template<Element First, Element Second>
class Pair {
public:
    First first;
    Second second;

    Pair(First fir, Second sec) {
        first = std::move(fir);
        second = std::move(sec);
    }

    bool operator==(const Pair& other) requires std::equality_comparable<First>
                    && std::equality_comparable<Second> {
        return first == other.first && second == other.second;
    }

    friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
        return out << '(' << pair.first << ", " << pair.second << ')';
    }

    void swap(Pair& other) requires std::swappable<First> && std::swappable<Second> {
        std::swap(first, other.first);
        std::swap(second, other.second);
    }
};

template<Element First, Element Second>
bool run_journal_command(std::string& command, std::istringstream& input,
                         std::vector<Pair<First, Second>>& journal) {
    if (command == "put") {
        First first;
        Second second;
        if (input >> first >> second) {
            journal.push_back(Pair<First, Second>(std::move(first), std::move(second)));
            return true;
        }
        return false;
    }
    if (command == "print") {
        if (journal.empty()) {
            std::cout << "empty journal" << std::endl;
        }
        bool not_first = false;
        for (auto& i : journal) {
            if (not_first) {
                std::cout << ' ';
            } else {
                not_first = true;
            }
            std::cout << i;
        }
        std::cout << std::endl;
        return true;
    }
    if (command == "eq") {
        int i, j;
        if (!(input >> i >> j) || 0 > std::min(i, j) || std::max(i, j) > journal.size()) {
            return false;
        }
        std::cout << (journal[i] == journal[j] ? "equal" : "not equal") << std::endl;
        return true;
    }
    return false;
}

bool find_room(std::istringstream& input,
    const std::vector<Pair<std::string, int>>& rooms) {
    std::string name;
    if (!(input >> name)) {
        return false;
    }
    for (auto& i : rooms) {
        if (i.first == name) {
            std::cout << i << std::endl;
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<Pair<std::string, int>> rooms;
    std::vector<Pair<int, std::string>> courses;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        std::string journal_name;
        input >> command;
        if (command == "quit") {
            break;
        }
        bool ok = false;
        if (input >> journal_name) {
            if (journal_name == "room" && command == "find") {
                ok = find_room(input, rooms);
            } else if (journal_name == "room") {
                ok = run_journal_command(command, input, rooms);
            } else if (journal_name == "course") {
                ok = run_journal_command(command, input, courses);
            }
        }
        if (!ok) {
            std::cout << "error" << std::endl;
        }
    }
    return 0;
}
