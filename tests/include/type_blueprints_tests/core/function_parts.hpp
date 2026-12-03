#pragma once
/*!
 * @file
 * @brief Tests for stable_names/core/function_parts.hpp: taking member
 * pointers and function types apart, for every combination of cv and ref
 * qualifiers, noexcept and C variadics. All static_asserts.
 */
#include "type_blueprints/core.hpp"

#include <concepts>
#include <cstddef>

namespace stable_names_tests::core::function_parts_tests
{
    using TYPE_BLUEPRINTS_NS::type_list;
    using TYPE_BLUEPRINTS_NS::function_parts;
    using TYPE_BLUEPRINTS_NS::function_ref;
    using TYPE_BLUEPRINTS_NS::member_pointer_parts;

    struct owner
    {
    };

    /*!
     * @brief Whether function_parts<F> found everything expected: the result,
     * parameters, qualifiers, noexcept and variadic flag.
     */
    template <
        typename F,
        typename Result,
        typename Parameters,
        bool         Const,
        bool         Volatile,
        function_ref Ref,
        bool         Noexcept,
        bool         Variadic>
    constexpr bool
        parts_are()
    {
        using parts = function_parts<F>;
        return std::same_as<typename parts::result, Result>
            && std::same_as<typename parts::parameters, Parameters>
            && parts::is_const == Const && parts::is_volatile == Volatile
            && parts::ref == Ref && parts::is_noexcept == Noexcept
            && parts::is_variadic == Variadic;
    }

    // ------------------------------------------------------------ member pointers
    static_assert(std::same_as<member_pointer_parts<int owner::*>::member, int>);
    static_assert(std::same_as<member_pointer_parts<int owner::*>::owner, owner>);
    static_assert(
        std::same_as<member_pointer_parts<const char* owner::*>::member, const char*>
        );
    static_assert(
        std::same_as<member_pointer_parts<void (owner::*)(int) const>::member, void(int) const>
        );
    static_assert(
        std::same_as<member_pointer_parts<void (owner::*)(int) const>::owner, owner>
        );

    // ------------------------------------------------------------ plain functions
    static_assert(parts_are<void(), void, type_list<>, false, false, function_ref::none, false, false>());
    static_assert(parts_are<int(double, char), int, type_list<double, char>, false, false, function_ref::none, false, false>());
    static_assert(parts_are<int& (const int*), int&, type_list<const int*>, false, false, function_ref::none, false, false>());
    static_assert(parts_are<void() noexcept, void, type_list<>, false, false, function_ref::none, true, false>());
    static_assert(function_parts<int(double, char)>::parameter_count == 2);
    static_assert(function_parts<void()>::parameter_count == 0);

    // ------------------------------------------------------------ qualifiers
    // Every cv and ref combination, with and without noexcept.
    static_assert(parts_are<void() const, void, type_list<>, true, false, function_ref::none, false, false>());
    static_assert(parts_are<void() volatile, void, type_list<>, false, true, function_ref::none, false, false>());
    static_assert(parts_are<void() const volatile, void, type_list<>, true, true, function_ref::none, false, false>());
    static_assert(parts_are<void()&, void, type_list<>, false, false, function_ref::lvalue, false, false>());
    static_assert(parts_are<void()&&, void, type_list<>, false, false, function_ref::rvalue, false, false>());
    static_assert(parts_are<void() const&, void, type_list<>, true, false, function_ref::lvalue, false, false>());
    static_assert(parts_are<void() const&&, void, type_list<>, true, false, function_ref::rvalue, false, false>());
    static_assert(parts_are<void() volatile&, void, type_list<>, false, true, function_ref::lvalue, false, false>());
    static_assert(parts_are<void() volatile&&, void, type_list<>, false, true, function_ref::rvalue, false, false>());
    static_assert(parts_are<void() const volatile&, void, type_list<>, true, true, function_ref::lvalue, false, false>());
    static_assert(parts_are<void() const volatile&&, void, type_list<>, true, true, function_ref::rvalue, false, false>());
    static_assert(parts_are<void() const noexcept, void, type_list<>, true, false, function_ref::none, true, false>());
    static_assert(parts_are<void() && noexcept, void, type_list<>, false, false, function_ref::rvalue, true, false>());
    static_assert(parts_are<int(char) const volatile&& noexcept, int, type_list<char>, true, true, function_ref::rvalue, true, false>());

    // ------------------------------------------------------------ C variadics
    static_assert(parts_are<void(...), void, type_list<>, false, false, function_ref::none, false, true>());
    static_assert(parts_are<int(const char*, ...), int, type_list<const char*>, false, false, function_ref::none, false, true>());
    static_assert(parts_are<int(int, ...) noexcept, int, type_list<int>, false, false, function_ref::none, true, true>());
    static_assert(parts_are<void(int, ...) const&, void, type_list<int>, true, false, function_ref::lvalue, false, true>());
    static_assert(parts_are<void(...) const volatile&& noexcept, void, type_list<>, true, true, function_ref::rvalue, true, true>());
    static_assert(function_parts<int(const char*, ...)>::parameter_count == 1);
} // namespace stable_names_tests::core::function_parts_tests
