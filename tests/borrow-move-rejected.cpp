#include "borrow.hpp"

void rejected() {
    box<int> owner(42);
    auto view = owner.borrow();
    auto recipient = view.move();
}
