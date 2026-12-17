#pragma once

#include <cstdio>
#include <cstdlib>
#include <format>
#include <print>
#include <source_location>
#include <utility>

namespace chess::assert_detail {

[[noreturn]]
constexpr void assertion_failed(const char *expr, std::source_location loc) {
  std::println(stderr, "{}:{}: {}: {}", loc.file_name(), static_cast<unsigned>(loc.line()),
               loc.function_name(), expr);

  std::abort();
}

template <typename... Args>
[[noreturn]]
void assertion_failed(const char *expr, std::source_location loc, std::format_string<Args...> fmt,
                      Args &&...args) {

  std::println(stderr, "{}:{}: {}: {}: {}", loc.file_name(), static_cast<unsigned>(loc.line()),
               loc.function_name(), expr, std::format(fmt, std::forward<Args>(args)...));

  std::abort();
}
} // namespace chess::assert_detail

#define CHESS_ASSERT_CHECK_(cond, ...)                                                        \
  do {                                                                                        \
    if (!(cond))                                                                              \
      ::chess::assert_detail::assertion_failed("chess_assert(" #cond ") failed",              \
                                               std::source_location::current() __VA_OPT__(, ) \
                                                   __VA_ARGS__);                              \
  } while (false)

#ifdef CHESS_NO_ASSERT
#define chess_assert(cond, ...)                             \
  do {                                                      \
    if consteval {                                          \
      CHESS_ASSERT_CHECK_(cond __VA_OPT__(, ) __VA_ARGS__); \
    }                                                       \
  } while (false)
#else
#define chess_assert(cond, ...) CHESS_ASSERT_CHECK_(cond __VA_OPT__(, ) __VA_ARGS__)
#endif
