#pragma once

/*
 * Helpers that reproduce the exact behaviour of the Java standard library
 * pieces the original project depends on, so the C++ port produces
 * bit-identical simulation results and identically formatted output:
 *
 *   - java.util.Random (48-bit LCG) -> JavaRandom
 *   - Double.toString(double)       -> javaToString
 *   - String.format("%.Nf", double) -> javaFixed
 */

#include <charconv>
#include <cstdint>
#include <string>

class JavaRandom {

private:
    static constexpr std::uint64_t MULTIPLIER = 0x5DEECE66DULL;
    static constexpr std::uint64_t ADDEND = 0xBULL;
    static constexpr std::uint64_t MASK = (1ULL << 48) - 1;

    std::uint64_t seed;

    int next(int bits) {

        seed = (seed * MULTIPLIER + ADDEND) & MASK;

        return (int) (std::int32_t) (seed >> (48 - bits));
    }

public:
    explicit JavaRandom(long long initialSeed) {

        seed = ((std::uint64_t) initialSeed ^ MULTIPLIER) & MASK;
    }

    double nextDouble() {

        long long high = (long long) next(26);
        long long low = (long long) next(27);

        return (double) ((high << 27) + low) * (1.0 / (double) (1LL << 53));
    }
};

namespace javacompat_detail {

/*
 * Shortest round-trip decimal digits of a non-negative double.
 * value = 0.D1D2D3... x 10^pointPos
 */
inline void shortestDigits(double v, std::string& digits, int& pointPos) {

    char buf[64];

    auto res = std::to_chars(buf, buf + sizeof(buf), v,
                             std::chars_format::scientific);

    std::string s(buf, res.ptr);

    std::size_t e = s.find('e');

    std::string mantissa = s.substr(0, e);
    int exp10 = std::stoi(s.substr(e + 1));

    digits.clear();

    for (char c : mantissa) {
        if (c != '.') {
            digits.push_back(c);
        }
    }

    pointPos = exp10 + 1;
}

} // namespace javacompat_detail

/* Equivalent of Java's Double.toString(double). */
inline std::string javaToString(double v) {

    if (v == 0.0) {
        return "0.0";
    }

    std::string sign;

    if (v < 0) {
        sign = "-";
        v = -v;
    }

    std::string digits;
    int pointPos;

    javacompat_detail::shortestDigits(v, digits, pointPos);

    if (v >= 1e-3 && v < 1e7) {

        std::string intPart;
        std::string fracPart;

        if (pointPos <= 0) {

            intPart = "0";
            fracPart = std::string(-pointPos, '0') + digits;

        } else if ((std::size_t) pointPos >= digits.size()) {

            intPart = digits + std::string(pointPos - digits.size(), '0');
            fracPart = "0";

        } else {

            intPart = digits.substr(0, pointPos);
            fracPart = digits.substr(pointPos);
        }

        return sign + intPart + "." + fracPart;
    }

    std::string rest = digits.size() > 1 ? digits.substr(1) : "0";

    return sign + digits.substr(0, 1) + "." + rest + "E"
            + std::to_string(pointPos - 1);
}

/* Equivalent of Java's String.format("%.<prec>f", v) (HALF_UP rounding). */
inline std::string javaFixed(double v, int prec) {

    std::string sign;

    if (v < 0) {
        sign = "-";
        v = -v;
    }

    std::string digits;
    int pointPos;

    javacompat_detail::shortestDigits(v, digits, pointPos);

    std::string intPart;
    std::string fracPart;

    if (pointPos <= 0) {

        intPart = "0";
        fracPart = std::string(-pointPos, '0') + digits;

    } else if ((std::size_t) pointPos >= digits.size()) {

        intPart = digits + std::string(pointPos - digits.size(), '0');

    } else {

        intPart = digits.substr(0, pointPos);
        fracPart = digits.substr(pointPos);
    }

    if (v == 0.0) {
        intPart = "0";
        fracPart.clear();
    }

    bool roundUp = false;

    if ((int) fracPart.size() > prec) {

        roundUp = fracPart[prec] >= '5';
        fracPart = fracPart.substr(0, prec);

    } else {

        fracPart += std::string(prec - fracPart.size(), '0');
    }

    std::string all = intPart + fracPart;

    if (roundUp) {

        int i = (int) all.size() - 1;

        while (i >= 0) {

            if (all[i] == '9') {
                all[i] = '0';
                i--;
            } else {
                all[i]++;
                break;
            }
        }

        if (i < 0) {
            all = "1" + all;
        }
    }

    std::size_t intLen = all.size() - prec;

    std::string out = all.substr(0, intLen);

    if (prec > 0) {
        out += "." + all.substr(intLen);
    }

    return sign + out;
}
