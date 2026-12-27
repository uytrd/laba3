#include "shopping_cart.hpp"

#include <stdexcept>

void ShoppingCart::addProduct(const Product& product, int quantity) {
    if (quantity <= 0) {
        throw std::invalid_argument("Нельзя добавить 0 или отрицательное количество товаров");
    }

    int current = 0;
    auto it = items_.find(product.getId());
    if (it != items_.end()) {
        current = it->second;
    }

    int newTotal = current + quantity;
    if (newTotal > product.getStock()) {
        throw std::invalid_argument(
            "Недостаточно товара '" + product.getName() + "' на складе: доступно " +
            std::to_string(product.getStock()) + ", запрошено " + std::to_string(newTotal));
    }

    items_[product.getId()] = newTotal;
}

void ShoppingCart::removeProduct(const std::string& productId) {
    auto it = items_.find(productId);
    if (it == items_.end()) {
        throw std::invalid_argument("Товар с id='" + productId + "' отсутствует в корзине");
    }
    items_.erase(it);
}

void ShoppingCart::removeProduct(const std::string& productId, int quantity) {
    auto it = items_.find(productId);
    if (it == items_.end()) {
        throw std::invalid_argument("Товар с id='" + productId + "' отсутствует в корзине");
    }
    if (quantity <= 0) {
        throw std::invalid_argument("Количество для удаления должно быть положительным");
    }
    if (quantity > it->second) {
        throw std::invalid_argument(
            "Нельзя удалить " + std::to_string(quantity) + " шт. товара '" + productId +
            "': в корзине только " + std::to_string(it->second));
    }
    if (quantity == it->second) {
        items_.erase(it);
    } else {
        it->second -= quantity;
    }
}

void ShoppingCart::applyPromo(const PromoCode& promo) {
    if (!promo.isActive()) {
        throw std::invalid_argument("Промокод '" + promo.getCode() + "' неактивен");
    }
    promo_ = promo;
}

void ShoppingCart::removePromo() {
    promo_.reset();
}

double ShoppingCart::subtotal(const std::map<std::string, Product>& catalog) const {
    double total = 0.0;
    for (const auto& [productId, qty] : items_) {
        auto it = catalog.find(productId);
        if (it == catalog.end()) {
            throw std::invalid_argument("Товар с id='" + productId + "' не найден в каталоге");
        }
        total += it->second.getPrice() * qty;
    }
    return total;
}

double ShoppingCart::calculateTotal(const std::map<std::string, Product>& catalog) const {
    double total = subtotal(catalog);
    if (promo_.has_value() && promo_->isActive()) {
        return promo_->apply(total);
    }
    return total;
}

void ShoppingCart::clear() {
    items_.clear();
    promo_.reset();
}

int ShoppingCart::size() const {
    int total = 0;
    for (const auto& [id, qty] : items_) {
        total += qty;
    }
    return total;
}