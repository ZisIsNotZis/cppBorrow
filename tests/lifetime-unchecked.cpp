// Compile only. Do not call these functions: the returned views have no live resource.
#include "borrow.hpp"

box<int, false> escape_owner() {
    box<int> owner(42);
    return owner.borrow();
}

box<int, false> borrow_temporary() {
    return box<int>(42).borrow();
}
