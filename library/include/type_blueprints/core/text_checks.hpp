#pragma once
#include "type_blueprints/core/internal/macros.hpp"

// std::u8string_view.
#include <string_view>
// valid_utf8.
#include <unicode_bridge.hpp>

/*!
 * @file
 * @brief Checks on text that libraries apply to names and tokens: whether a
 * name could be a C++ identifier, whether text is valid UTF-8, and checks on
 * whitespace. Each library builds its own rules from these (enum_list_error
 * here, and others elsewhere).
 *
 * All are constexpr, so they work in concepts, static_asserts and at runtime.
 *
 * Identifiers and whitespace are ASCII-only for now. C++ identifiers may also
 * use non-ASCII characters (those with Unicode's XID_Start and XID_Continue
 * properties), and Unicode has more whitespace than ASCII; checking either
 * needs Unicode property tables that unicode_bridge doesn't have yet. When it
 * does, these widen to the full rules, without callers changing.
 */

TYPE_BLUEPRINTS_NS_BEGIN
/*!
 * @brief Checks that text could be an identifier in C++ source. For now, an
 * ASCII identifier: [A-Za-z_][A-Za-z0-9_]* (see the file comment).
 *
 * Doesn't reject keywords, which are spelled like identifiers. Whether a
 * keyword is acceptable depends on the use: an enumerator can't be one, but a
 * fundamental type's name (unsigned long long) is made of them.
 *
 * @param text_arg The text.
 * @return True if it could be. False for empty text.
 */
constexpr bool
    valid_identifier(const std::u8string_view text_arg) noexcept;
/*!
 * @brief Checks that text doesn't start or end with whitespace (for now,
 * ASCII whitespace: see the file comment).
 * @param text_arg The text.
 * @return True if it doesn't. True for empty text.
 */
constexpr bool
    no_surrounding_whitespace(const std::u8string_view text_arg) noexcept;
constexpr bool
only_whitespace(
    const std::u8string_view text_arg
) noexcept
{
    for (const char8_t char_arg : text_arg)
    {
        if (not UNICODE_BRIDGE_NAMESPACE::is_whitespace(char_arg))
        {
            return false;
        }
    }
    return true;
}
TYPE_BLUEPRINTS_NS_END

TYPE_BLUEPRINTS_NS_BEGIN
TYPE_BLUEPRINTS_INTERNAL_NS_BEGIN
/*!
 * @brief Checks that a character can start an identifier: for now, an ASCII
 * letter or an underscore.
 * @param char_arg The character.
 * @return True if it can.
 */
constexpr bool
    is_identifier_start(const char8_t char_arg) noexcept;

/*!
 * @brief Checks that a character can continue an identifier: for now, an
 * ASCII letter, digit or underscore.
 * @param char_arg The character.
 * @return True if it can.
 */
constexpr bool
    is_identifier_continue(const char8_t char_arg) noexcept;
TYPE_BLUEPRINTS_INTERNAL_NS_END
TYPE_BLUEPRINTS_NS_END

// Implementation.
TYPE_BLUEPRINTS_NS_BEGIN
constexpr bool
    valid_identifier(
        const std::u8string_view text_arg
    ) noexcept
{
    if (text_arg.empty() || not internal::is_identifier_start(text_arg.front()))
    {
        return false;
    }
    for (const char8_t char_arg : text_arg.substr(1))
    {
        if (not internal::is_identifier_continue(char_arg))
        {
            return false;
        }
    }
    return true;
}

constexpr bool
    no_surrounding_whitespace(
        const std::u8string_view text_arg
    ) noexcept
{
    return text_arg.empty()
           || (not UNICODE_BRIDGE_NAMESPACE::is_whitespace(text_arg.front())
               && not UNICODE_BRIDGE_NAMESPACE::is_whitespace(text_arg.back()));
}

TYPE_BLUEPRINTS_NS_END

TYPE_BLUEPRINTS_NS_BEGIN

TYPE_BLUEPRINTS_INTERNAL_NS_BEGIN
constexpr bool
    is_identifier_start(
        const char8_t char_arg
    ) noexcept
{
    return (char_arg >= u8'a' && char_arg <= u8'z')
           || (char_arg >= u8'A' && char_arg <= u8'Z') || char_arg == u8'_';
}

constexpr bool
    is_identifier_continue(
        const char8_t char_arg
    ) noexcept
{
    return is_identifier_start(char_arg)
           || (char_arg >= u8'0' && char_arg <= u8'9');
}

TYPE_BLUEPRINTS_INTERNAL_NS_END
TYPE_BLUEPRINTS_NS_END
