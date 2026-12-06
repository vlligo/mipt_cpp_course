/*
 * Extra command: filter_priority k keeps requests with priority >= k
 * Functional classes and lambdas: IsCourse, comparator in sort_priority and
 * std::function argument to filter_requests in filter_priority
 */
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>

struct Request {
    int id;
    int course;
    int priority;
};

class IsCourse {
    int course;

public:
    explicit IsCourse(int course_) {
        course = course_;
    }

    bool operator()(const Request& request) const {
        return request.course == course;
    }
};

void filter_requests(std::vector<Request>& requests,
                     const std::function<bool(Request&)>& keep) {
    std::vector<Request> new_req;
    for (auto& request : requests) {
        if (keep(request)) {
            new_req.push_back(std::move(request));
        }
    }
    requests.swap(new_req);
}

bool read_and_execute(const std::string& command, std::istringstream& input,
                 std::vector<Request>& requests) {
    if (command == "add") {
        Request request{};
        if (input >> request.id >> request.course >> request.priority) {
            requests.push_back(request);
            return true;
        }
        return false;
    }
    if (command == "print") {
        if (requests.empty()) {
            std::cout << "(empty)" << std::endl;
            return true;
        }
        bool not_first = false;
        for (auto& request : requests) {
            if (not_first) {
                std::cout << ' ';
            } else {
                not_first = true;
            }
            std::cout << request.id << ':' << request.course << ':' << request.priority;
        }
        std::cout << std::endl;
        return true;
    }
    if (command == "filter_course") {
        int course;
        if (input >> course) {
            filter_requests(requests, IsCourse(course));
            return true;
        }
        return false;
    }
    if (command == "sort_priority") {
        std::sort(requests.begin(), requests.end(), [](Request& a, Request& b) {
            return a.priority > b.priority;
        });
        return true;
    }
    if (command == "filter_priority") {
        int min_priority;
        if (input >> min_priority) {
            filter_requests(requests, [min_priority](Request& request) {
                return request.priority >= min_priority;
            });
            return true;
        }
        return false;
    }
    return false;
}

int main() {
    std::vector<Request> requests;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        input >> command;
        if (command == "quit") {
            break;
        }
        if (!read_and_execute(command, input, requests)) {
            std::cout << "error" << std::endl;
        }
    }
    return 0;
}
