#pragma once

#include <string>

class PromoCode {
public:
    PromoCode(std::string code, int discountPercent, bool active = true);

    const std::string& getCode() const { return code_; }
    int getDiscountPercent() const { return discountPercent_; }
    bool isActive() const { return active_; }
    void setActive(bool active) { active_ = active; }

    double apply(double amount) const;

private:
    std::string code_;
    int discountPercent_;
    bool active_;
};