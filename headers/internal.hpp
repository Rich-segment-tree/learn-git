// upd:2026/04/05

#ifndef RICH_INTERNAL
#define RICH_INTERNAL

#include <type_traits>
#include <iostream>

namespace internal {
#ifdef __SIZEOF_INT128__
template <class T>
using is_integral = typename std::conditional <
                    std::is_integral<T>::value || std::is_same<T, __int128>::value || std::is_same<T, unsigned __int128>::value,
                    std::true_type,
                    std::false_type >
                    ::type;

template <class T> using is_floating_point = std::is_floating_point<T>;

template <class T>
using is_signed = typename std::conditional <
                  std::is_signed<T>::value || std::is_same<T, __int128>::value,
                  std::true_type,
                  std::false_type >
                  ::type;

template <class T>
using is_unsigned = typename std::conditional <
                    std::is_unsigned<T>::value || std::is_same<T, unsigned __int128>::value,
                    std::true_type,
                    std::false_type >
                    ::type;

template <class T>
using to_signed = typename std::conditional <
                  std::is_same<T, unsigned __int128>::value,
                  __int128,
                  typename std::conditional <
                  std::is_unsigned<T>::value,
                  std::make_signed<T>,
                  T >
                  ::type >
                  ::type;

template <class T>
using to_unsigned = typename std::conditional <
                    std::is_same<T, __int128>::value,
                    unsigned __int128,
                    typename std::conditional <
                    std::is_signed<T>::value,
                    std::make_unsigned<T>,
                    T >
                    ::type >
                    ::type;
#else
template <class T> using is_integral = std::is_integral<T>;
template <class T> using is_floating_point = std::is_floating_point<T>;
template <class T> using is_signed = std::is_signed<T>;
template <class T> using is_unsigned = std::is_unsigned<T>;
template <class T> using to_signed = std::make_signed<T>;
template <class T> using to_unsigned = std::make_unsigned<T>;
#endif  // __SIZEOF_INT128__

template <class T>
using is_signed_int = typename std::conditional <
                      is_signed<T>::value && is_integral<T>::value,
                      std::true_type,
                      std::false_type >
                      ::type;

template <class T>
using is_unsigned_int = typename std::conditional <
                        is_unsigned<T>::value && is_integral<T>::value,
                        std::true_type,
                        std::false_type >
                        ::type;

template <class T> constexpr bool is_integral_v = is_integral<T>::value;
template <class T> constexpr bool is_floating_point_v = is_floating_point<T>::value;
template <class T> constexpr bool is_signed_v = is_signed<T>::value;
template <class T> constexpr bool is_unsigned_v = is_unsigned<T>::value;
template <class T> using to_signed_t = typename to_signed<T>::type;
template <class T> using to_unsigned_t = typename to_unsigned<T>::type;
template <class T> constexpr bool is_signed_int_v = is_signed_int<T>::value;
template <class T> constexpr bool is_unsigned_int_v = is_unsigned_int<T>::value;
}  // namespace internal

#endif // RICH_INTERNAL
