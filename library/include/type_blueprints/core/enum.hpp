#pragma once
#include "type_blueprints/core/extended_concepts.hpp"
#include "type_blueprints/core/internal/macros.hpp"
#include "type_blueprints/core/text_checks.hpp"

// std::size_t.
#include <cstddef>
// std::data, std::size.
#include <iterator>
// std::u8string_view.
#include <string_view>
// std::is_enum_v, std::is_same_v.
#include <type_traits>
// For std::invalid_argument.
#include <stdexcept>

TYPE_BLUEPRINTS_NS_BEGIN

/*!
 * @brief An enum_element; the enum value with its string name.
 * @tparam E The enum parameter. Must adhere to std::is_enum_v.
 */
    template <typename E>
    requires std::is_enum_v<E>
struct enum_element
{
    //! The internal type of the enum_element.
    using enum_type = E;
    //! The enum itself.
    E value;
    //! The string representing the enum.
    std::u8string_view name;
};

/*!
 * @brief Lists an enumeration's values and their names at compile time.
 *
 * Each specialisation provides values, a static constexpr built-in array or
 * std::array of enum_element<E>. The primary template is empty, so nothing is
 * listed until enum_list is specialised.
 *
 * The base list, enum_list<E> (Version is void), defines the values and
 * their order. Its names must be the enumerators' spellings in the source,
 * which are checked to be identifiers (valid_identifier, which for now accepts
 * ASCII ones only).
 *
 * A version, enum_list<E, Version> with a user-defined tag type, gives the
 * same values other names (symbols, translations). It must list every value
 * in the base list, in the same order, so an index means the same enumerator
 * in every version. Its names can be any UTF-8; they aren't validated.
 *
 * Every list must have at least one element, non-empty names, unique values
 * and unique names. A broken list doesn't satisfy valid_enum_list_c, so it
 * can't be used with enumerators_of; enum_list_error says why.
 *
 * Alias enumerators (two enumerators with the same value) can't both be
 * listed, as value to name must be a function. List one of them.
 *
 * @code
 * TYPE_BLUEPRINTS_NS_BEGIN
 * template <>
 * struct enum_list<result>
 * {
 *     static constexpr enum_element<result> values[] = {
 *         {result::pass, u8"pass"},
 *         {result::fail, u8"fail"},
 *     };
 * };
 *
 * struct symbols {};
 * template <>
 * struct enum_list<result, symbols>
 * {
 *     static constexpr enum_element<result> values[] = {
 *         {result::pass, u8"✓"},
 *         {result::fail, u8"✗"},
 *     };
 * };
 * TYPE_BLUEPRINTS_NS_END
 * @endcode
 *
 * @tparam E The enumeration.
 * @tparam Version void for the base list, or a tag type for a version.
 */
template <typename E, typename Version = void>
    requires std::is_enum_v<E>
struct enum_list
{
};

/*!
 * @brief A read-only view of an enumerator list, held elsewhere. Use cases are
 * the compile-time enum_list<E>::values, or a list built at runtime.
 *
 * It can be thought of as a span or string_view, in that it acts as an
 * interface to the underlying elements.
 *
 * The view doesn't own the list or the names inside it. Both must
 * outlive the view. A list whose names are built at runtime needs
 * somewhere to keep them (a std::vector<std::u8string>, for example).
 *
 * @code
 * std::vector<enum_element<colour>> runtime_list{{colour::red, u8"rouge"}};
 * const enum_list_view list(runtime_list);
 * list.find(u8"rouge");
 * @endcode
 *
 * @tparam E The enum class.
 */
template <typename E>
    requires std::is_enum_v<E>
class enum_list_view
{
public:
    //! Member type for the enum_element contained in the view.
    using element_type = enum_element<E>;
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);
    /*!
     * @brief Constructor using pointer and size.
     * @param elements_arg Pointer to memory containing elements.
     *
     * Checks the elements with enum_elements_error, and throws its message if
     * it finds a problem. Exceptions thrown during constant evaluation will
     * result in compilation failures.
     * -   Must be at least one element_type in elements_arg.
     * -   None of the element_type's names are empty.
     * -   Each of the element type's name and value are unique.
     *
     * @param size_arg Number of elements to take.
     * @throws invalid_argument If any of the above criteria are false.
     */
    constexpr enum_list_view(
        const element_type* const elements_arg,
        const std::size_t         size_arg
    );
    /*!
     * @brief Constructor for C array of elements.
     *
     * See the (element_type* const, size_t) constructor for conditions that
     * throw an exception.
     *
     * @tparam N The size of the array argument.
     * @param elements_arg The array argument.
     * @throws invalid_argument If any of the checks on the input fail.
     */
    template <std::size_t N>
    constexpr enum_list_view(const element_type(&elements_arg)[N]);
    /*!
     * @brief Constructor taking an object that adheres to the
     * contiguous_container_of_c concept.
     *
     * See the (element_type* const, size_t) constructor for conditions that
     * throw an exception.
     * @tparam Container The type container_arg.
     * @param container_arg The container holding the elements.
     * @throws invalid_argument If any of the checks on the input fail.
     */
    template <typename Container>
        requires contiguous_container_of_c<Container, enum_element<E>>
    constexpr enum_list_view(const Container& container_arg);
    // Deleted as enum_list_view does not own its elements. This constructor
    // would make the object invalid.
    template <typename Container>
        requires (not std::is_same_v<Container, enum_list_view>)
    enum_list_view(const Container&&) = delete;
    /*!
     * @brief Gets the size of the enum_list_view.
     * @return The number of elements in the enum_list_view.
     */
    [[nodiscard]]
    constexpr std::size_t
        size() const noexcept;
    /*!
     * @brief Gets a pointer to the beginning of the contiguous memory
     * containing the set of element_types.
     * @return A pointer to the start of the memory.
     */
    [[nodiscard]]
    constexpr const element_type*
        begin() const noexcept;
    /*!
     * @brief Gets a pointer to one past the end of the contiguous memory
     * containing the set of element_types.
     * @return A pointer to one past the end of the memory.
     */
    [[nodiscard]]
    constexpr const element_type*
        end() const noexcept;
    /*!
     * @brief Access operator for indexing into the contiguous memory containing
     * the element_types.
     * @param index_arg The index to get the element_type for.
     * @return The element_type at index_arg.
     */
    [[nodiscard]]
    constexpr const element_type&
        operator[](const std::size_t index_arg) const noexcept;
    /*!
     * @brief Finds a pointer to the element_type of the given value_arg.
     *
     * Takes value_arg as a value, as E is always enum, so it should be cheap
     * to copy.
     *
     * @param value_arg The enum to check for.
     * @return The element_type representing value_arg, or nullptr if there is
     * none.
     */
    [[nodiscard]]
    constexpr const element_type*
        find(const E value_arg) const noexcept;
    /*!
     * @brief Finds a pointer to the element_type of the given name name_arg.
     *
     * @param name_arg The name to check for
     * @return The element_type containing name_arg, or nullptr if there is
     * none.
     */
    [[nodiscard]]
    constexpr const element_type*
        find(const std::u8string_view name_arg) const noexcept;
    /*!
     * @brief Finds the index of the element with a value.
     * @param value_arg The value to look for.
     * @return The index of the element with value_arg, or npos if there is
     * none.
     */
    [[nodiscard]]
    constexpr std::size_t
        index_of(const E value_arg) const noexcept;
    /*!
     * @brief Finds the index of the element with a name.
     * @param name_arg The name to look for.
     * @return The index of the element with name_arg, or npos if there is
     * none.
     */
    [[nodiscard]]
    constexpr std::size_t
        index_of(const std::u8string_view name_arg) const noexcept;
    /*!
     * @brief Finds the name of a value.
     *
     * Names are never empty, so an empty result can only mean the value isn't
     * listed.
     *
     * @param value_arg The value to look for.
     * @return The name of value_arg, or an empty string_view if there is none.
     */
    [[nodiscard]]
    constexpr std::u8string_view
        name_of(const E value_arg) const noexcept;
private:
    //! The beginning of the memory containing the element_types.
    const element_type* _elements;
    //! The size of the memory containing the element_types.
    std::size_t _size;
};

/*!
 * @brief Deduction rule for containers, allows the constructor to deduce the
 * created type.
 */
template <typename Container>
enum_list_view(const Container&)
-> enum_list_view<typename Container::value_type::enum_type>;
TYPE_BLUEPRINTS_INTERNAL_NS_BEGIN
/*!
 * @brief Checks that enum_list<E, Version> has a values member that an
 * enum_list_view can be built from.
 */
    template <typename E, typename Version>
concept has_values_c = std::is_enum_v<E> && requires {
    enum_list_view<E>(enum_list<E, Version>::values);
};
TYPE_BLUEPRINTS_INTERNAL_NS_END
/*!
 * @brief Checks that an enum_list is defined for an enumeration, and that an
 * enum_list_view can be built from its values.
 *
 * For a version, the base list must be defined too.
 *
 * Only the list's shape is checked here, not its contents; valid_enum_list_c
 * checks those.
 *
 * @tparam E The enumeration.
 * @tparam Version void for the base list, or a version's tag type.
 */
    template <typename E, typename Version = void>
concept has_enum_list_c
= internal::has_values_c<E, Version>
&& (std::is_void_v<Version> || TYPE_BLUEPRINTS_INTERNAL_NS::has_values_c<E, void>);

/*!
 * @brief Why a list of elements breaks the rules every list follows, or
 * nullptr if it doesn't. Usable on lists built at runtime as well as at
 * compile time.
 *
 * -   There is at least one element.
 * -   No name is empty.
 * -   No two elements share a value.
 * -   No two elements share a name.
 *
 * The value and name checks compare every pair, so are O(n^2).
 *
 * @param elements_arg The first element.
 * @param size_arg The number of elements.
 * @return The first problem found, or nullptr.
 */
template <typename E>
constexpr const char*
enum_elements_error(
    const enum_element<E>* const elements_arg,
    const std::size_t            size_arg
) noexcept;

/*!
 * @brief Why enum_list<E, Version> is broken, or nullptr if it isn't: the
 * rules every list follows (enum_elements_error), then the extra rule for its
 * kind of list.
 *
 * -   A base list: every name is an identifier (valid_identifier), so it can
 *     be the enumerator's spelling in the source.
 * -   A version: the base list is valid, and the version lists its values,
 *     all of them, in the same order. As the base list's values are unique,
 *     this also makes the version's values unique.
 *
 * @return The first problem found, or nullptr.
 */
template <typename E, typename Version = void>
    requires has_enum_list_c<E, Version>
constexpr const char*
enum_list_error() noexcept;

/*!
 * @brief Checks that enum_list<E, Version> is defined (has_enum_list_c) and
 * follows the rules (enum_list_error returns nullptr). Where it doesn't, the
 * compiler names the failing requirement; call enum_list_error to see why.
 *
 * @tparam E The enumeration.
 * @tparam Version void for the base list, or a version's tag type.
 */
template <typename E, typename Version = void>
concept valid_enum_list_c = has_enum_list_c<E, Version>&& requires {
    requires enum_list_error<E, Version>() == nullptr;
};

/*!
 * @brief A view of an enum_list, usable at compile time and at runtime.
 *
 * The view is made once per translation unit, not on every call. A broken
 * list doesn't satisfy valid_enum_list_c, so can't be used here.
 *
 * @tparam E The enumeration.
 * @tparam Version void for the base list, or a version's tag type.
 * @return The view of enum_list<E, Version>::values.
 */
template <typename E, typename Version = void>
    requires valid_enum_list_c<E, Version>
consteval enum_list_view<E>
enumerators_of();
TYPE_BLUEPRINTS_INTERNAL_NS_BEGIN

/*!
 * @brief Builds the view of enum_list<E, Version>::values. Only used for lists
 * that satisfy valid_enum_list_c, so it never throws.
 *
 * @return The view.
 */
    template <typename E, typename Version>
    requires valid_enum_list_c<E, Version>
constexpr enum_list_view<E>
make_checked_view();

/*!
 * @brief The view of each valid list, made once per translation unit, however
 * often enumerators_of is called.
 */
template <typename E, typename Version>
    requires valid_enum_list_c<E, Version>
// Initialised with =, not braces: when the list is broken, braces make GCC
// add a misleading "no matching function" error after the real one.
inline constexpr enum_list_view<E> checked_view_v
= make_checked_view<E, Version>();
/*!
 * @brief Why a base list's names aren't all identifiers, or nullptr if they
 * are.
 * @param elements_arg The first element.
 * @param size_arg The number of elements.
 * @return The problem, or nullptr.
 */
template <typename E>
constexpr const char*
identifier_names_error(
    const enum_element<E>* const elements_arg,
    const std::size_t            size_arg
) noexcept;

/*!
 * @brief Why a version doesn't list the base list's values, all of them, in
 * the same order, or nullptr if it does. Comparing in order is O(n).
 *
 * @param version_arg The version's first element.
 * @param version_size_arg The version's number of elements.
 * @param base_arg The base list's first element.
 * @param base_size_arg The base list's number of elements.
 * @return The problem, or nullptr.
 */
template <typename E>
constexpr const char*
matches_base_error(
    const enum_element<E>* const version_arg,
    const std::size_t            version_size_arg,
    const enum_element<E>* const base_arg,
    const std::size_t            base_size_arg
) noexcept;
template <typename E>
constexpr const char*
identifier_names_error(
    const enum_element<E>* const elements_arg,
    const std::size_t            size_arg
) noexcept
{
    for (std::size_t idx{ 0 }; idx < size_arg; ++idx)
    {
        if (not valid_identifier(elements_arg[idx].name))
        {
            return "enum_list base names must be identifiers";
        }
    }
    return nullptr;
}

template <typename E>
constexpr const char*
matches_base_error(
    const enum_element<E>* const version_arg,
    const std::size_t            version_size_arg,
    const enum_element<E>* const base_arg,
    const std::size_t            base_size_arg
) noexcept
{
    if (version_size_arg != base_size_arg)
    {
        return "enum_list version must list every value in the base list";
    }
    for (std::size_t idx{ 0 }; idx < version_size_arg; ++idx)
    {
        if (version_arg[idx].value != base_arg[idx].value)
        {
            return "enum_list version must list values in the base list's order";
        }
    }
    return nullptr;
}
TYPE_BLUEPRINTS_INTERNAL_NS_END
TYPE_BLUEPRINTS_NS_END

TYPE_BLUEPRINTS_NS_BEGIN
template <typename E>
    requires std::is_enum_v<E>
constexpr enum_list_view<E>::enum_list_view(
    const element_type* const elements_arg,
    const std::size_t         size_arg
)
    : _elements(elements_arg), _size(size_arg)
{
    if (const char* const error{ enum_elements_error(_elements, _size) })
    {
        throw std::invalid_argument(error);
    }
}

template <typename E>
    requires std::is_enum_v<E>
template <std::size_t N>
constexpr enum_list_view<E>::enum_list_view(
    const element_type(&elements_arg)[N]
)
    : enum_list_view(elements_arg, N)
{
}

template <typename E>
    requires std::is_enum_v<E>
template <typename Container>
    requires contiguous_container_of_c<Container, enum_element<E>>
constexpr enum_list_view<E>::enum_list_view(
    const Container& container_arg
)
    : enum_list_view(container_arg.data(), container_arg.size())
{
}

template <typename E>
    requires std::is_enum_v<E>
constexpr std::size_t
enum_list_view<E>::size() const noexcept
{
    return _size;
}

template <typename E>
    requires std::is_enum_v<E>
constexpr const enum_list_view<E>::element_type*
enum_list_view<E>::begin() const noexcept
{
    return _elements;
}

template <typename E>
    requires std::is_enum_v<E>
constexpr const enum_list_view<E>::element_type*
enum_list_view<E>::end() const noexcept
{
    return _elements + _size;
}

template <typename E>
    requires std::is_enum_v<E>
constexpr const enum_list_view<E>::element_type&
enum_list_view<E>::operator[](
    const std::size_t index_arg
    ) const noexcept
{
    return _elements[index_arg];
}

template <typename E>
    requires std::is_enum_v<E>
constexpr const enum_list_view<E>::element_type*
enum_list_view<E>::find(
    const E value_arg
) const noexcept
{
    for (const element_type& element : *this)
    {
        if (element.value == value_arg)
        {
            return &element;
        }
    }
    return nullptr;
}

template <typename E>
    requires std::is_enum_v<E>
constexpr const enum_list_view<E>::element_type*
enum_list_view<E>::find(
    const std::u8string_view name_arg
) const noexcept
{
    for (const element_type& element : *this)
    {
        if (element.name == name_arg)
        {
            return &element;
        }
    }
    return nullptr;
}

template <typename E>
    requires std::is_enum_v<E>
constexpr std::size_t
enum_list_view<E>::index_of(
    const E value_arg
) const noexcept
{
    for (std::size_t idx{ 0 }; idx < _size; ++idx)
    {
        if (_elements[idx].value == value_arg)
        {
            return idx;
        }
    }
    return npos;
}

template <typename E>
    requires std::is_enum_v<E>
constexpr std::size_t
enum_list_view<E>::index_of(
    const std::u8string_view name_arg
) const noexcept
{
    for (std::size_t idx{ 0 }; idx < _size; ++idx)
    {
        if (_elements[idx].name == name_arg)
        {
            return idx;
        }
    }
    return npos;
}

template <typename E>
    requires std::is_enum_v<E>
constexpr std::u8string_view
enum_list_view<E>::name_of(
    const E value_arg
) const noexcept
{
    const element_type* const element{ find(value_arg) };
    if (element == nullptr)
    {
        return {};
    }
    return element->name;
}

template <typename E>
constexpr const char*
enum_elements_error(
    const enum_element<E>* const elements_arg,
    const std::size_t            size_arg
) noexcept
{
    if (size_arg == 0)
    {
        return "enum_list must contain at least one entry";
    }
    for (std::size_t idx{ 0 }; idx < size_arg; ++idx)
    {
        const enum_element<E>& element_idx{ elements_arg[idx] };
        if (element_idx.name.empty())
        {
            return "enum_list names must be non-empty";
        }
        for (std::size_t jdx{ idx + 1 }; jdx < size_arg; ++jdx)
        {
            const enum_element<E>& element_jdx{ elements_arg[jdx] };
            if (element_idx.value == element_jdx.value)
            {
                return "enum_list values must be unique";
            }
            if (element_idx.name == element_jdx.name)
            {
                return "enum_list names must be unique";
            }
        }
    }
    return nullptr;
}

template <typename E, typename Version>
    requires has_enum_list_c<E, Version>
constexpr const char*
enum_list_error() noexcept
{
    const auto& values{ enum_list<E, Version>::values };
    const enum_element<E>* const elements{ std::data(values) };
    const std::size_t size{ std::size(values) };
    if (const char* const error{ enum_elements_error(elements, size) })
    {
        return error;
    }
    if constexpr (std::is_void_v<Version>)
    {
        return internal::identifier_names_error(elements, size);
    }
    else
    {
        if (const char* const error{ enum_list_error<E, void>() })
        {
            return error;
        }
        const auto& base{ enum_list<E, void>::values };
        return internal::matches_base_error(
            elements, size, std::data(base), std::size(base)
        );
    }
}

template <typename E, typename Version>
    requires valid_enum_list_c<E, Version>
consteval enum_list_view<E>
enumerators_of()
{
    return internal::checked_view_v<E, Version>;
}

TYPE_BLUEPRINTS_INTERNAL_NS_BEGIN
template <typename E, typename Version>
    requires valid_enum_list_c<E, Version>
constexpr enum_list_view<E>
make_checked_view()
{
    return enum_list_view<E>(enum_list<E, Version>::values);
}
TYPE_BLUEPRINTS_INTERNAL_NS_END

TYPE_BLUEPRINTS_NS_END