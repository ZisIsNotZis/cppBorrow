#include "borrow.hpp"

#include <cassert>
#include <iostream>

struct resource {
    int value;
    int& destructions;

    resource(int value, int& destructions) : value(value), destructions(destructions) {}
    resource(const resource&) = default;
    resource(resource&& other) : value(other.value), destructions(other.destructions) {
        other.value = -1;
    }
    ~resource() { ++destructions; }
};

int main() {
    int destructions = 0;
    {
        box<resource> default_empty;
        assert(default_empty.a == nullptr);
        box<resource> explicit_empty(static_cast<resource*>(nullptr));
        assert(explicit_empty.a == nullptr);
        auto still_empty = default_empty.move();
        assert(default_empty.a == nullptr && still_empty.a == nullptr);
    }
    assert(destructions == 0);  // Empty owners can be destroyed safely.
    resource input(42, destructions);
    {
        box<resource> owner(input);
        assert(input.value == -1);  // This resource's move constructor ran.
        {
            auto view = owner.borrow();
            assert(&*view == &*owner);
            (*view).value = 43;
            assert((*owner).value == 43);
        }
        assert(destructions == 0);  // Dropping a view did not delete the object.
        {
            auto copy = owner.copy();  // Copy before the transfer, not after.
            assert(&*copy != &*owner);
            assert((*copy).value == 43);
            (*copy).value = 7;
            assert((*owner).value == 43);
        }
        assert(destructions == 1);
        auto view = owner.borrow();
        auto* address = &*owner;
        auto recipient = owner.move();
        assert(owner.a == nullptr);  // Inspect only; never dereference moved-from owner.
        assert(&*recipient == address && &*view == address);
        assert((*recipient).value == 43);
        assert(destructions == 1);
    }
    assert(destructions == 2);  // The former owner did not delete it a second time.
    std::cout << "PASS: borrowing, distinct copy, transfer, null states, destruction\n";
}
