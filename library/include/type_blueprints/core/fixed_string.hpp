#pragma once
#include "type_blueprints/core/internal/macros.hpp"

#include <concepts>
#include <cstddef>
#include <string_view>
#include <type_traits>
#include <unicode_bridge.hpp>

/*!
 * @file
 * @brief fixed_string, a string that can be a template argument, and store,
 * which keeps a string built in constant evaluation as one.
 *
 * Self-contained: its stable_names specialisations (type_name and
 * value_name) live elsewhere.
 */
TYPE_BLUEPRINTS_NS_BEGIN

/*!
 * @brief A string that can be a template argument, of any character type.
 * @tparam CharT The character type.
 * @tparam N The number of characters, not counting the terminating null.
 */
    template <typename CharT, std::size_t N>
    requires UNICODE_BRIDGE_NAMESPACE::is_char_type_c<CharT>
struct fixed_string
{
    CharT chars[N + 1]{};
    using value_type = CharT;
    constexpr fixed_string() noexcept = default;
    /*!
     * @brief Constructor. Constructs type-level string from a string literal
     * argument.
     * @param literal_arg The string literal argument.
     */
    constexpr fixed_string(const CharT(&literal_arg)[N + 1]) noexcept;
    /*!
     * @brief Gets a string_view version of the character array.
     * @return A string view of the internal character array.
     */
    [[nodiscard]]
    constexpr std::basic_string_view<CharT>
        view() const noexcept;
    /*!
     * @brief The number of characters, not counting the terminating null.
     */
    [[nodiscard]]
    static constexpr std::size_t
        size() noexcept;
    /*!
     * @brief Compares the characters of two fixed_strings of the same size.
     */
    friend constexpr bool
        operator==(const fixed_string&, const fixed_string&) noexcept
        = default;
};

template <typename CharT, std::size_t N>
fixed_string(const CharT(&)[N]) -> fixed_string<CharT, N - 1>;

//! Something store can call to make a string: callable with no arguments,
//! returning something indexable with a size, of a character type.
template <typename Make>
concept string_maker_c
= std::invocable<const Make&> && requires (const Make & make_arg) {
    typename std::remove_cvref_t<
        std::invoke_result_t<const Make&>>::value_type;
        requires UNICODE_BRIDGE_NAMESPACE::is_char_type_c<
            typename std::remove_cvref_t<
                std::invoke_result_t<const Make&>>::value_type>;
            { make_arg().size() } -> std::convertible_to<std::size_t>;
            { make_arg()[std::size_t{ 0 }] };
};

/*!
 * @brief Keeps the string Make returns as a fixed_string, so that a string
 * built in constant evaluation (a std::u8string, which can't outlive it) can
 * be kept in a constexpr variable or used as a template argument.
 * @tparam Make Makes the string. Called twice: once for the size, once for
 * the characters.
 */
template <auto Make>
    requires string_maker_c<decltype(Make)>
consteval auto
store()
{
    using char_type = typename std::remove_cvref_t<decltype(Make())>::value_type;
    constexpr std::size_t size{ Make().size() };
    fixed_string<char_type, size> rv; // size from a call made right here
    // Whatever string type Make returns (a std::u8string, a std::u16string,
    // ...): its characters are char_type.
    const auto text{ Make() };
    for (std::size_t idx = 0; idx < size; ++idx)
    {
        rv.chars[idx] = text[idx];
    }
    return rv;
}

TYPE_BLUEPRINTS_NS_END

// Implementation.
TYPE_BLUEPRINTS_NS_BEGIN
template <typename CharT, std::size_t N>
    requires UNICODE_BRIDGE_NAMESPACE::is_char_type_c<CharT>
constexpr fixed_string<CharT, N>::fixed_string(
    const CharT(&literal_arg)[N + 1]
) noexcept
{
    for (std::size_t idx = 0; idx < N; ++idx)
    {
        chars[idx] = literal_arg[idx];
    }
}

template <typename CharT, std::size_t N>
    requires UNICODE_BRIDGE_NAMESPACE::is_char_type_c<CharT>
constexpr std::basic_string_view<CharT>
fixed_string<CharT, N>::view() const noexcept
{
    return { chars, N };
}

template <typename CharT, std::size_t N>
    requires UNICODE_BRIDGE_NAMESPACE::is_char_type_c<CharT>
constexpr std::size_t
fixed_string<CharT, N>::size() noexcept
{
    return N;
}

TYPE_BLUEPRINTS_NS_END