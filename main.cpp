#include <print>
#include "reflect.hpp"

struct User {
    std::int32_t id;
    float score;
    std::string name;
};

int main() {
    constexpr auto user = ^^User;
    std::println("schema {}", reflect::name(user));
    template for (constexpr auto field : reflect::fields(user)) {
        std::println("  {}: {} ({})",
            reflect::key(field),
            reflect::scalar<reflect::type(field)>(), //formatted reflection
            reflect::name(reflect::type(field)) //raw reflection
        );
    }
}
