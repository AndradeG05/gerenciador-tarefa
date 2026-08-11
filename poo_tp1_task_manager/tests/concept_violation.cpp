#include "entity_registry.hpp"

int main() {
    entity_registry<int> invalid_registry;
    static_cast<void>(invalid_registry);
    return 0;
}
