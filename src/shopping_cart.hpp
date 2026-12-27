#pragma once

#include <map>
#include <optional>
#include <string>

#include "product.hpp"
#include "promo.hpp"

class ShoppingCart {
public:
    const std::map<std::string, int>& getItems() const { return items_; }
    const std::optional<PromoCode>& getPromo() const { return promo_; }

    void addProduct(const Product& product, int quantity);
    void removeProduct(const std::string& productId);
    void removeProduct(const std::string& productId, int quantity);

    void applyPromo(const PromoCode& promo);
    void removePromo();

    double calculateTotal(const std::map<std::string, Product>& catalog) const;

    void clear();
    int size() const;

private:
    double subtotal(const std::map<std::string, Product>& catalog) const;

    std::map<std::string, int> items_;
    std::optional<PromoCode> promo_;
};