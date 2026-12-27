#include "promo.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
bool isBlank(const std::string& s) {
    return s.find_first_not_of(" \t\n\r") == std::string::npos;
}

std::string toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return s;
}
} // namespace

PromoCode::PromoCode(std::string code, int discountPercent, bool active)
    : code_(std::move(code)), discountPercent_(discountPercent), active_(active) {
    if (code_.empty() || isBlank(code_)) {
        throw std::invalid_argument("Код промокода должен быть непустой строкой");
    }
    if (discountPercent_ <= 0 || discountPercent_ > 100) {
        throw std::invalid_argument("Процент скидки должен быть в диапазоне (0, 100]");
    }
    code_ = toUpper(code_);
}

double PromoCode::apply(double amount) const {
    if (amount < 0) {
        throw std::invalid_argument("Сумма не может быть отрицательной");
    }
    if (!active_) {
        return amount;
    }
    return amount * (100 - discountPercent_) / 100.0;
}