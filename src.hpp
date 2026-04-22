// Implementation for Problem 118 - Fraction
// The OJ will include this header as "src.hpp" alongside its own main.cpp.
// Only <iostream> and <stdexcept> are allowed to be included as per problem.

#include <iostream>
#include <stdexcept>

struct divided_by_zero final : std::exception {
public:
    divided_by_zero() = default;
    ~divided_by_zero() = default;
    const char *what() const noexcept override { return "Divided by zero!"; };
};

template <typename _Tp>
inline _Tp _abs_val(_Tp x) { return x < _Tp() ? -x : x; }

template <typename _Tp>
inline _Tp _gcd_nonneg(_Tp x, _Tp y) {
    // Euclidean algorithm assuming x, y >= 0
    while (y != _Tp()) {
        x %= y;
        _Tp t = x; x = y; y = t;
    }
    return x;
}

template <typename _Tp>
struct fraction {
public:
    _Tp num; // numerator
    _Tp den; // denominator, always positive after normalize

    // normalize to keep den > 0 and gcd(|num|, den) == 1
    void normalize() {
        if (den == _Tp()) throw divided_by_zero();
        if (num == _Tp()) { den = _Tp(1); return; }
        _Tp a = _abs_val(num);
        _Tp b = den < _Tp() ? -den : den; // ensure non-negative
        _Tp g = _gcd_nonneg(a, b);
        num /= g; den /= g;
        if (den < _Tp()) { den = -den; num = -num; }
    }

    fraction() : num(_Tp()), den(_Tp(1)) {}
    fraction(_Tp x) : num(x), den(_Tp(1)) {}
    fraction(_Tp x, _Tp y) : num(x), den(y) { normalize(); }

    fraction operator + (const fraction &rhs) const {
        fraction res;
        // (a/b) + (c/d) = (ad + bc) / bd
        res.num = num * rhs.den + rhs.num * den;
        res.den = den * rhs.den;
        res.normalize();
        return res;
    }
    fraction operator - (const fraction &rhs) const {
        fraction res;
        res.num = num * rhs.den - rhs.num * den;
        res.den = den * rhs.den;
        res.normalize();
        return res;
    }
    fraction operator * (const fraction &rhs) const {
        fraction res;
        res.num = num * rhs.num;
        res.den = den * rhs.den;
        res.normalize();
        return res;
    }
    fraction operator / (const fraction &rhs) const {
        if (rhs.num == _Tp()) throw divided_by_zero();
        fraction res;
        res.num = num * rhs.den;
        res.den = den * rhs.num;
        res.normalize();
        return res;
    }

    // fast exponentiation for fraction
    static _Tp ipow(_Tp base, long long exp) {
        _Tp res = _Tp(1);
        while (exp > 0) {
            if (exp & 1LL) res *= base;
            base *= base;
            exp >>= 1LL;
        }
        return res;
    }

    fraction operator ^ (long long e) const {
        if (e == 0) return fraction(_Tp(1));
        if (num == _Tp()) {
            if (e < 0) throw divided_by_zero();
            return fraction(_Tp());
        }
        fraction base = *this;
        if (e < 0) {
            // invert
            _Tp t = base.num; base.num = base.den; base.den = t;
            base.normalize();
            e = -e;
        }
        fraction res(_Tp(1));
        // exponentiate by powering numerator and denominator separately
        _Tp pnum = _Tp(1), pden = _Tp(1);
        _Tp bnum = base.num, bden = base.den;
        long long ee = e;
        while (ee > 0) {
            if (ee & 1LL) { pnum *= bnum; pden *= bden; }
            bnum *= bnum; bden *= bden; ee >>= 1LL;
        }
        res.num = pnum; res.den = pden; res.normalize();
        return res;
    }

    fraction &operator += (const fraction &rhs) { return *this = *this + rhs; }
    fraction &operator -= (const fraction &rhs) { return *this = *this - rhs; }
    fraction &operator *= (const fraction &rhs) { return *this = *this * rhs; }
    fraction &operator /= (const fraction &rhs) { return *this = *this / rhs; }
    fraction &operator ^= (long long e) { return *this = *this ^ e; }

    explicit operator double() const {
        double a = static_cast<double>(num);
        double b = static_cast<double>(den);
        return a / b;
    }
    explicit operator bool() const { return num != _Tp(); }

    friend bool operator == (const fraction &a, const fraction &b) {
        // Compare in normalized form
        return a.num == b.num && a.den == b.den;
    }
    friend bool operator < (const fraction &a, const fraction &b) {
        // Compare a.num/a.den < b.num/b.den as cross multiply
        // Given constraints guarantee no overflow in simplest form
        return a.num * b.den < b.num * a.den;
    }

    friend std::ostream & operator << (std::ostream &os, const fraction &x) {
        os << x.num << '/' << x.den;
        return os;
    }
};

