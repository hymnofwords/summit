#pragma once
#include <cstdint>
// [region fn]
// A "booth": it turns x into a*x+b, everything modulo P.
constexpr std::int64_t P = 998244353;

struct Fn {
    std::int64_t a = 1, b = 0;                       // the default booth changes nothing
    std::int64_t operator()(std::int64_t x) const { return (a * x + b) % P; }
};

// One booth that does the work of f first and g second.
inline Fn then(const Fn& f, const Fn& g) {
    return {g.a * f.a % P, (g.a * f.b + g.b) % P};
}
// [endregion]
