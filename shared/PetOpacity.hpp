#pragma once
// Shared whole-pet opacity setting (Windows / Linux).
// Mirrors the Swift PetOpacity helper in Sources/CatPhysics.swift.
//
// Persisted as an integer percentage 20..100. 100 = fully opaque (default).
// The lower bound is deliberately above zero so the pet never disappears entirely.

#include <algorithm>

namespace kuro_opacity {

inline constexpr int kMinPct = 20;
inline constexpr int kMaxPct = 100;
inline constexpr int kDefaultPct = 100;

// Clamps an arbitrary stored value into the valid percentage range.
inline constexpr int clampPct(int v) {
    return v < kMinPct ? kMinPct : (v > kMaxPct ? kMaxPct : v);
}

// Converts the percentage into the 0..1 alpha used by renderers.
inline constexpr float toAlpha(int pct) {
    return static_cast<float>(clampPct(pct)) / static_cast<float>(kMaxPct);
}

// Converts the percentage into a 0..255 alpha byte used by GDI+ / layered windows.
inline constexpr int toAlphaByte(int pct) {
    return (clampPct(pct) * 255 + kMaxPct / 2) / kMaxPct; // rounded, 100 -> 255
}

} // namespace kuro_opacity
