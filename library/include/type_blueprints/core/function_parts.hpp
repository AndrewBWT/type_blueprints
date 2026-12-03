#pragma once
#include "type_blueprints/core/internal/macros.hpp"
#include "type_blueprints/core/type_list.hpp"

#include <cstddef>


/*!
 * @file Objects for deconstructing functions and pointer member functions.
 *
 * - member_pointer_parts specialises a member function, giving the user member
 * types.
 * - function_info specialises on all functions, providing member types for the
 * various function parts.
 */

TYPE_BLUEPRINTS_NS_BEGIN
template <typename T>
struct member_pointer_parts;

template <typename Member, typename Owner>
struct member_pointer_parts<Member Owner::*>
{
    using member = Member;
    using owner  = Owner;
};

//! A function type's reference qualifier.
enum class function_ref
{
    none,
    lvalue,
    rvalue
};

/*!
 * @brief Everything in a function type: int(double, ...) const & noexcept.
 *
 * The cv and ref qualifiers are those of member functions (the type of
 * &geo::point::length is double (geo::point::*)() const); only member
 * pointers, or such a type on its own, can have them.
 */
template <
    typename Result,
    bool         Const,
    bool         Volatile,
    function_ref Ref,
    bool         Noexcept,
    bool         Variadic,
    typename... Parameters>
struct function_info
{
    using result     = Result;
    using parameters = TYPE_BLUEPRINTS_NS::type_list<Parameters...>;
    static constexpr std::size_t  parameter_count = sizeof...(Parameters);
    static constexpr bool         is_const        = Const;
    static constexpr bool         is_volatile     = Volatile;
    static constexpr function_ref ref             = Ref;
    static constexpr bool         is_noexcept     = Noexcept;
    //! Ends in a C variadic: int(const char*, ...).
    static constexpr bool is_variadic             = Variadic;
};

/*!
 * @brief The parts of a function type T, as a function_info.
 *
 * noexcept is deduced, but cv and ref qualifiers can't be, so there's one
 * specialisation for each combination of them, with and without a C variadic:
 * 24 in all, covering every function type.
 */
template <typename T>
struct function_parts;

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          false,
          function_ref::none,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) & noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          false,
          function_ref::lvalue,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) && noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          false,
          function_ref::rvalue,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) const noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          false,
          function_ref::none,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) const & noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          false,
          function_ref::lvalue,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) const && noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          false,
          function_ref::rvalue,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) volatile noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          true,
          function_ref::none,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) volatile & noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          true,
          function_ref::lvalue,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) volatile && noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          true,
          function_ref::rvalue,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) const volatile noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          true,
          function_ref::none,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters...) const volatile & noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          true,
          function_ref::lvalue,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<
    Result(Parameters...) const volatile && noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          true,
          function_ref::rvalue,
          Noexcept,
          false,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          false,
          function_ref::none,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) & noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          false,
          function_ref::lvalue,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) && noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          false,
          function_ref::rvalue,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) const noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          false,
          function_ref::none,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) const & noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          false,
          function_ref::lvalue,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) const && noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          false,
          function_ref::rvalue,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) volatile noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          true,
          function_ref::none,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) volatile & noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          true,
          function_ref::lvalue,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...) volatile && noexcept(Noexcept)>
    : function_info<
          Result,
          false,
          true,
          function_ref::rvalue,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<Result(Parameters..., ...)
                          const volatile noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          true,
          function_ref::none,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<
    Result(Parameters..., ...) const volatile & noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          true,
          function_ref::lvalue,
          Noexcept,
          true,
          Parameters...>
{};

template <typename Result, typename... Parameters, bool Noexcept>
struct function_parts<
    Result(Parameters..., ...) const volatile && noexcept(Noexcept)>
    : function_info<
          Result,
          true,
          true,
          function_ref::rvalue,
          Noexcept,
          true,
          Parameters...>
{};

TYPE_BLUEPRINTS_NS_END