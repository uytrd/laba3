#include "product.hpp"

#include <stdexcept>

namespace {
bool isBlank(const std::string& s) {
    return s.find_first_not_of(" \t\n\r") == std::string::npos;
}
} // namespace

Product::Product(std::string id, std::string name, double price, int stock)
    : id_(std::move(id)), name_(std::move(name)), price_(price), stock_(stock) {
    if (id_.empty() || isBlank(id_)) {
        throw std::invalid_argument("Идентификатор товара должен быть непустой строкой");
    }
    if (name_.empty() || isBlank(name_)) {
        throw std::invalid_argument("Название товара должно быть непустой строкой");
    }
    if (price_ < 0) {
        throw std::invalid_argument("Цена товара не может быть отрицательной");
    }
    if (stock_ < 0) {
        throw std::invalid_argument("Количество на складе не может быть отрицательным");
    }
}