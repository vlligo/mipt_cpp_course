/*
 * PrinterGuard reserves one shared lab printer.
 * Added method: rename
 * In the output release line is shown before the error line. Also, printer is
 * free after an exception. RAII works correctly
 */
#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
    std::string name;
    static bool busy;

public:
    explicit PrinterGuard(const std::string& name_) {
        name = name_;
        if (busy) {
            throw std::runtime_error("printer is busy");
        }
        std::cout << "acquired " << name << std::endl;
        busy = true;
    }

    ~PrinterGuard() {
        busy = false;
        std::cout << "released " << name << std::endl;
    }

    PrinterGuard(const PrinterGuard&) = delete;
    PrinterGuard& operator=(const PrinterGuard&) = delete;

    void use() const {
        if (busy) {
            std::cout << "using " << name << std::endl;
        }
    }

    void rename(const std::string& new_name) {
        name = new_name;
    }

    static bool is_busy() {
        return busy;
    }
};

bool PrinterGuard::busy = false;

int main() {
    {
        PrinterGuard printer("lab-printer");
        printer.use();
    }
    std::cout << (PrinterGuard::is_busy() ? "busy" : "free") << std::endl;

    try {
        PrinterGuard printer("lab-printer");
        throw std::runtime_error("simulated failure");
    } catch (const std::runtime_error& error) {
        std::cout << "error: " << error.what() << std::endl;
    }
    std::cout << (PrinterGuard::is_busy() ? "busy" : "free") << std::endl;
    return 0;
}
