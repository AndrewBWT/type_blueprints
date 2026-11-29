/*!
 * @file
 * @brief Tests for fixed_string.hpp: fixed_string and store. All
 * static_asserts: the file only compiles if they hold.
 */
#include "type_blueprints/core/fixed_string.hpp"

#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace stable_names_tests::fixed_strings
{
    using namespace TYPE_BLUEPRINTS_NAMESPACE;

    // A template parameter of type fixed_string, to check it's a structural type.
    template <fixed_string String>
    struct holder
    {
        static constexpr auto value = String;
    };

    // ------------------------------------------------------------ fixed_string
    // The deduction guide drops the terminating null from the size.
    static_assert(std::is_same_v<decltype(fixed_string{ u8"geo" }), fixed_string<char8_t, 3 >> );
    static_assert(fixed_string{ u8"geo" }.view() == u8"geo");
    static_assert(fixed_string{ u8"geo" }.size() == 3);
    static_assert(fixed_string<char8_t, 3>::size() == 3);
    static_assert(fixed_string{ u8"" }.view().empty());
    static_assert(fixed_string{ u8"" }.size() == 0);
    // Default constructed: N null characters.
    static_assert(fixed_string<char8_t, 2>{}.view() == std::u8string_view(u8"\0\0", 2));
    // The terminating null is kept after the characters.
    static_assert(fixed_string{ u8"geo" }.chars[3] == u8'\0');
    // Embedded nulls are characters like any other.
    static_assert(fixed_string{ u8"a\0b" }.size() == 3);
    static_assert(fixed_string{ u8"a\0b" }.view() == std::u8string_view(u8"a\0b", 3));

    // Comparison.
    static_assert(fixed_string{ u8"geo" } == fixed_string{ u8"geo" });
    static_assert(fixed_string{ u8"geo" } != fixed_string{ u8"gem" });

    // As a template argument: equal strings are the same argument.
    static_assert(holder<u8"geo">::value.view() == u8"geo");
    static_assert(std::is_same_v < holder<u8"geo">, holder < fixed_string{ u8"geo" } >> );
    static_assert(not std::is_same_v<holder<u8"geo">, holder<u8"gem">>);
    static_assert(not std::is_same_v<holder<u8"geo">, holder<u8"geom">>);

    // Every character type.
    static_assert(std::is_same_v<decltype(fixed_string{ "ab" }), fixed_string<char, 2 >> );
    static_assert(std::is_same_v<decltype(fixed_string{ L"ab" }), fixed_string<wchar_t, 2 >> );
    static_assert(std::is_same_v<decltype(fixed_string{ u"ab" }), fixed_string<char16_t, 2 >> );
    static_assert(std::is_same_v<decltype(fixed_string{ U"ab" }), fixed_string<char32_t, 2 >> );
    static_assert(std::is_same_v<decltype(fixed_string{ "ab" })::value_type, char > );
    static_assert(fixed_string{ "ab" }.view() == "ab");
    static_assert(fixed_string{ L"ab" }.view() == L"ab");
    static_assert(fixed_string{ u"ab" }.view() == u"ab");
    static_assert(fixed_string{ U"ab" }.view() == U"ab");
    static_assert(holder < fixed_string{ u"ab" } > ::value.view() == u"ab");
    // The same characters in different types are different arguments.
    static_assert(not std::is_same_v < holder<u8"ab">, holder < fixed_string{ u"ab" } >> );
    static_assert(not std::is_same_v<holder<"ab">, holder<u8"ab">>);

    // ------------------------------------------------------------ store
    constexpr std::u8string
        make_text()
    {
        std::u8string rv{ u8"built" };
        rv.append(u8" at compile time");
        return rv;
    }

    constexpr auto stored = store<make_text>();
    static_assert(std::is_same_v<decltype(stored), const fixed_string<char8_t, 21>>);
    static_assert(stored.view() == u8"built at compile time");
    static_assert(store < [] { return std::u8string{}; } > ().size() == 0);
    // The character type comes from what Make returns.
    constexpr auto stored_utf16 = store < [] { return std::u16string{ u"wide" }; } > ();
    static_assert(std::is_same_v<decltype(stored_utf16), const fixed_string<char16_t, 4>>);
    static_assert(stored_utf16.view() == u"wide");
    static_assert(store < [] { return std::string{ "narrow" }; } > ().view() == "narrow");
    static_assert(store < [] { return std::u32string{ U"\U0001F600" }; } > ().view() == U"\U0001F600");
    // Any string type with a size and indexing: a view works too.
    static_assert(store < [] { return std::u8string_view{ u8"view" }; } > ().view() == u8"view");
    // Make must return a string of a character type.
    static_assert(string_maker_c<decltype([] { return std::u8string{}; }) > );
    static_assert(string_maker_c<decltype([] { return std::string_view{}; }) > );
    static_assert(not string_maker_c<decltype([] { return 42; }) > );
    static_assert(not string_maker_c<decltype([] { return std::vector<int>{}; }) > );
    static_assert(not string_maker_c<decltype([](int) { return std::u8string{}; }) > );
    // The result can be a template argument.
    static_assert(holder<stored>::value.view() == u8"built at compile time");
    static_assert(std::is_same_v<holder<stored>, holder<u8"built at compile time">>);
} // namespace stable_names_tests::fixed_strings