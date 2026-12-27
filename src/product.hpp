#pragma once

#include <string>

class Product {
public:
    Product(std::string id, std::string name, double price, int stock);

    const std::string& getId() const { return id_; }
    const std::string& getName() const { return name_; }
    double getPrice() const { return price_; }
    int getStock() const { return stock_; }

private:
    std::string id_;
    std::string name_;
    double price_;
    int stock_;
};