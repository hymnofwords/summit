#pragma once
#include "generic.hpp"
struct FlipPolicy {
    struct S { int on = 0; int len = 0; };
    using F = bool;  // true: flip every lamp
    static S leaf(int bit) { return {bit, 1}; }
    static S op(S a, S b) { return {a.on + b.on, a.len + b.len}; }
    static S e() { return {}; }
    static S mapping(F flip, S x) { return flip ? S{x.len - x.on, x.len} : x; }
    static F composition(F newer, F older) { return newer != older; }
    static F id() { return false; }
};
