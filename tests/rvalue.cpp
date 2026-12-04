#include "borrow.hpp"

#include <iostream>
#include <utility>

struct tracked {
    int& drops;
    ~tracked() { ++drops; }
};

int main() {
    int drops = 0;
    bool source_retained_pointer;
    {
        auto* original = new tracked{drops};
        box<tracked> source(original);
        box<tracked> recipient(std::move(source));
        source_retained_pointer = source.a != nullptr;
        // Keep the public baseline control safe: repair its known alias before
        // either destructor runs. Never dereference the moved-from owner.
        if (source.a == recipient.a) source.a = nullptr;
        if (recipient.a != original || drops != 0) {
            std::cerr << "FAIL: rvalue construction did not preserve the live pointee\n";
            return 1;
        }
    }
    if (drops != 1) {
        std::cerr << "FAIL: expected exactly one destruction\n";
        return 1;
    }
    if (source_retained_pointer) {
        std::cerr << "FAIL: rvalue source retained its pointer (alias disarmed)\n";
        return 42;
    }
    std::cout << "PASS: rvalue recipient preserves address, clears source, and deletes once\n";
}
