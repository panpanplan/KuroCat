// Regression test for shared/PetOpacity.hpp (whole-pet opacity setting).
#include "PetOpacity.hpp"

#include <cstdio>
#include <cstdlib>

static int gFailures = 0;

#define CHECK(cond) do { \
    if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++gFailures; } \
} while (0)

int main() {
    // Range & default
    CHECK(kuro_opacity::kMinPct < kuro_opacity::kMaxPct);
    CHECK(kuro_opacity::kDefaultPct == kuro_opacity::kMaxPct);

    // clampPct: out-of-range, negative and boundary values
    CHECK(kuro_opacity::clampPct(-5) == kuro_opacity::kMinPct);
    CHECK(kuro_opacity::clampPct(0) == kuro_opacity::kMinPct);
    CHECK(kuro_opacity::clampPct(19) == kuro_opacity::kMinPct);
    CHECK(kuro_opacity::clampPct(20) == 20);
    CHECK(kuro_opacity::clampPct(55) == 55);
    CHECK(kuro_opacity::clampPct(100) == 100);
    CHECK(kuro_opacity::clampPct(101) == kuro_opacity::kMaxPct);
    CHECK(kuro_opacity::clampPct(1000000) == kuro_opacity::kMaxPct);

    // toAlpha: monotonic, clamped, 100% -> 1.0
    float prev = -1.0f;
    for (int p = 0; p <= 120; ++p) {
        float a = kuro_opacity::toAlpha(p);
        CHECK(a >= 0.0f && a <= 1.0f);
        CHECK(a >= prev - 1e-6f);
        prev = a;
    }
    CHECK(kuro_opacity::toAlpha(kuro_opacity::kMaxPct) == 1.0f);
    CHECK(kuro_opacity::toAlpha(kuro_opacity::kMinPct) > 0.0f);
    CHECK(kuro_opacity::toAlpha(kuro_opacity::kMinPct) < 0.25f);

    // toAlphaByte: 100% -> 255, monotonic, lower bound stays visible
    prev = -1.0f;
    for (int p = 0; p <= 120; ++p) {
        int b = kuro_opacity::toAlphaByte(p);
        CHECK(b >= 0 && b <= 255);
        CHECK(static_cast<float>(b) >= prev);
        prev = static_cast<float>(b);
    }
    CHECK(kuro_opacity::toAlphaByte(kuro_opacity::kMaxPct) == 255);
    CHECK(kuro_opacity::toAlphaByte(kuro_opacity::kMinPct) > 0);

    if (gFailures == 0) {
        std::printf("pet_opacity_test: all checks passed\n");
        return EXIT_SUCCESS;
    }
    std::fprintf(stderr, "pet_opacity_test: %d check(s) failed\n", gFailures);
    return EXIT_FAILURE;
}
