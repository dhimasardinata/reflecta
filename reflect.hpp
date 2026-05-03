#pragma once
#include <meta>
#include <stdfloat>

namespace reflect {
    consteval auto name(std::meta::info x) {
        return std::meta::display_string_of(x);
    }
    consteval auto key(std::meta::info x) {
        return std::meta::identifier_of(x);
    }
    consteval auto type(std::meta::info x) {
        return std::meta::type_of(x);
    }
    consteval auto fields(std::meta::info x) {
        return std::define_static_array(
            std::meta::nonstatic_data_members_of(
                x,
                std::meta::access_context::current()
            )
        );
    }
    template <class T>
    consteval std::string_view scalar_type() {
        using unknown = std::remove_cv_t<T>;
        constexpr auto bits = sizeof(unknown) * std::numeric_limits<unsigned char>::digits;
        if constexpr (std::same_as<unknown, std::string>) return "string";
        else if constexpr (std::same_as<unknown, bool>) return "bool";
        else if constexpr (std::signed_integral<unknown>) {
            if constexpr (bits == 8) return "int8";
            else if constexpr (bits == 16) return "int16";
            else if constexpr (bits == 32) return "int32";
            else if constexpr (bits == 64) return "int64";
        } else if constexpr (std::unsigned_integral<unknown>) {
            if constexpr (bits == 8) return "uint8";
            else if constexpr (bits == 16) return "uint16";
            else if constexpr (bits == 32) return "uint32";
            else if constexpr (bits == 64) return "uint64";
        } else if constexpr (std::floating_point<unknown>) {
            if constexpr (bits == 16) return "float16";
            else if constexpr (bits == 32) return "float32";
            else if constexpr (bits == 64) return "float64";
            else if constexpr (bits == 80) return "float80";
            else if constexpr (bits == 128) return "float128";
        }
        return std::meta::display_string_of(^^unknown);
    }
    template <std::meta::info X>
    consteval std::string_view scalar() {
        return scalar_type<typename[: X :]>();
    }
}
