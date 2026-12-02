/*!
 * @file
 * @brief Tests for text_checks.hpp: valid_identifier, valid_utf8,
 * no_surrounding_whitespace and only_whitespace. All static_asserts: the file
 * only compiles if they hold.
 */
#include "type_blueprints/core/text_checks.hpp"

#include <string_view>

namespace type_blueprints_tests::text_checks_tests
{
    using TYPE_BLUEPRINTS_NS::no_surrounding_whitespace;
    using TYPE_BLUEPRINTS_NS::only_whitespace;
    using TYPE_BLUEPRINTS_NS::valid_identifier;
    using UNICODE_BRIDGE_NAMESPACE::is_valid_unicode;

    // ============================================================ valid_identifier

    static_assert(valid_identifier(u8"red"));
    static_assert(valid_identifier(u8"_red"));
    static_assert(valid_identifier(u8"Red_2"));
    static_assert(valid_identifier(u8"_"));
    static_assert(valid_identifier(u8"x"));
    static_assert(valid_identifier(u8"ALL_CAPS"));
    static_assert(valid_identifier(u8"a1b2c3"));
    // Reserved names are still identifiers.
    static_assert(valid_identifier(u8"__reserved"));
    static_assert(valid_identifier(u8"_Reserved"));
    // Keywords are spelled like identifiers, and aren't rejected.
    static_assert(valid_identifier(u8"int"));
    static_assert(valid_identifier(u8"unsigned"));

    // Empty.
    static_assert(not valid_identifier(u8""));
    static_assert(not valid_identifier(std::u8string_view{}));
    // Starting with a digit.
    static_assert(not valid_identifier(u8"2red"));
    static_assert(not valid_identifier(u8"0"));
    // Whitespace anywhere.
    static_assert(not valid_identifier(u8"dark green"));
    static_assert(not valid_identifier(u8" red"));
    static_assert(not valid_identifier(u8"red "));
    static_assert(not valid_identifier(u8"red\t"));
    // Punctuation, including what a qualified or compound name would have.
    static_assert(not valid_identifier(u8"red-ish"));
    static_assert(not valid_identifier(u8"geo::red"));
    static_assert(not valid_identifier(u8"vector<int>"));
    static_assert(not valid_identifier(u8"int*"));
    static_assert(not valid_identifier(u8"int&"));
    static_assert(not valid_identifier(u8"a[3]"));
    static_assert(not valid_identifier(u8"f()"));
    static_assert(not valid_identifier(u8"a,b"));
    static_assert(not valid_identifier(u8"a.b"));
    static_assert(not valid_identifier(u8"$a"));
    // An embedded null; built with a length, as a literal would stop at it.
    static_assert(not valid_identifier(std::u8string_view(u8"red\0", 4)));
    static_assert(not valid_identifier(std::u8string_view(u8"\0", 1)));
    // C++ allows these, but only ASCII is accepted for now (see
    // text_checks.hpp). When valid_identifier widens, they move up.
    static_assert(not valid_identifier(u8"été"));
    static_assert(not valid_identifier(u8"café"));
    // Never identifiers, however far it widens: not letters.
    static_assert(not valid_identifier(u8"✓"));
    static_assert(not valid_identifier(u8"a b"));

    // ============================================================ valid_utf8

    static_assert(is_valid_unicode(u8""));
    static_assert(is_valid_unicode(u8"red"));
    static_assert(is_valid_unicode(u8"café"));
    static_assert(is_valid_unicode(u8"✓ ✗"));
    static_assert(is_valid_unicode(u8"\U0001F600"));
    // Invalid bytes are built as arrays: a \x escape in a u8 literal isn't
    // portable (MSVC encodes \xC0 as the code point U+00C0, two valid bytes).
    // A lone continuation byte, a truncated sequence, and an overlong one.
    constexpr char8_t lone_continuation[]{ char8_t{ 0x80 } };
    constexpr char8_t truncated[]{ u8'a', char8_t{ 0xC3 } };
    constexpr char8_t overlong[]{ char8_t{ 0xC0 }, char8_t{ 0xAF } };
    static_assert(not is_valid_unicode(std::u8string_view(lone_continuation, 1)));
    static_assert(not is_valid_unicode(std::u8string_view(truncated, 2)));
    static_assert(not is_valid_unicode(std::u8string_view(overlong, 2)));
    // A UTF-16 surrogate, encoded as if it were a code point.
    constexpr char8_t surrogate[]{
        char8_t{ 0xED }, char8_t{ 0xA0 }, char8_t{ 0x80 }
    };
    static_assert(not is_valid_unicode(std::u8string_view(surrogate, 3)));
    // The same bytes, whole, are valid: a two-byte and a three-byte sequence.
    constexpr char8_t two_byte[]{ char8_t{ 0xC3 }, char8_t{ 0xA9 } };
    constexpr char8_t three_byte[]{
        char8_t{ 0xE2 }, char8_t{ 0x9C }, char8_t{ 0x93 }
    };
    static_assert(is_valid_unicode(std::u8string_view(two_byte, 2)));
    static_assert(is_valid_unicode(std::u8string_view(three_byte, 3)));

    // ============================================================ no_surrounding_whitespace

    static_assert(no_surrounding_whitespace(u8""));
    static_assert(no_surrounding_whitespace(u8"x"));
    static_assert(no_surrounding_whitespace(u8"a b"));
    static_assert(no_surrounding_whitespace(u8"{1, 2}"));
    static_assert(not no_surrounding_whitespace(u8" "));
    static_assert(not no_surrounding_whitespace(u8" x"));
    static_assert(not no_surrounding_whitespace(u8"x "));
    static_assert(not no_surrounding_whitespace(u8"\tx"));
    static_assert(not no_surrounding_whitespace(u8"x\n"));
    static_assert(not no_surrounding_whitespace(u8"\rx"));
    static_assert(not no_surrounding_whitespace(u8"x\v"));
    static_assert(not no_surrounding_whitespace(u8"\fx"));
    // Only ASCII whitespace, for now.
    static_assert(no_surrounding_whitespace(u8" x"));

    // ============================================================ only_whitespace

    static_assert(only_whitespace(u8""));
    static_assert(only_whitespace(u8" "));
    static_assert(only_whitespace(u8" \t\n\v\f\r"));
    static_assert(not only_whitespace(u8"x"));
    static_assert(not only_whitespace(u8" x "));
    static_assert(not only_whitespace(std::u8string_view(u8" \0", 2)));
    // Only ASCII whitespace, for now.
    static_assert(not only_whitespace(u8" "));

    // All usable where nothing can throw.
    static_assert(noexcept(valid_identifier(std::u8string_view{})));
    static_assert(noexcept(is_valid_unicode(std::u8string_view{})));
    static_assert(noexcept(no_surrounding_whitespace(std::u8string_view{})));
    static_assert(noexcept(only_whitespace(std::u8string_view{})));
} // namespace type_blueprints_tests::text_checks_tests