#include <gtest/gtest.h>

#include <map>
#include <string>

#include "product.hpp"
#include "promo.hpp"
#include "shopping_cart.hpp"

class ShoppingCartTest : public ::testing::Test {
protected:
    void SetUp() override {
        phone = std::make_unique<Product>("prod_102", "Смартфон", 30000.0, 5);
        book  = std::make_unique<Product>("prod_200", "Книга", 500.0, 10);
        catalog = {{phone->getId(), *phone}, {book->getId(), *book}};
    }

    std::unique_ptr<Product> phone;
    std::unique_ptr<Product> book;
    ShoppingCart cart;
    std::map<std::string, Product> catalog;
};

TEST_F(ShoppingCartTest, AddProductSuccess) {
    cart.addProduct(*phone, 2);
    EXPECT_EQ(cart.getItems().at("prod_102"), 2);
}

TEST_F(ShoppingCartTest, AddProductIncreasesQuantity) {
    cart.addProduct(*phone, 2);
    cart.addProduct(*phone, 3);
    EXPECT_EQ(cart.getItems().at("prod_102"), 5);
}

TEST_F(ShoppingCartTest, AddProductRejectsNonPositive) {
    EXPECT_THROW(cart.addProduct(*phone, 0), std::invalid_argument);
    EXPECT_THROW(cart.addProduct(*phone, -1), std::invalid_argument);
}

TEST_F(ShoppingCartTest, AddProductExceedsStock) {
    EXPECT_THROW(cart.addProduct(*phone, 6), std::invalid_argument);
}

TEST_F(ShoppingCartTest, AddProductExceedsStockWithExisting) {
    cart.addProduct(*phone, 3);
    EXPECT_THROW(cart.addProduct(*phone, 3), std::invalid_argument);
}

TEST_F(ShoppingCartTest, RemoveFullWithoutQuantity) {
    cart.addProduct(*phone, 3);
    cart.removeProduct("prod_102");
    EXPECT_TRUE(cart.getItems().empty());
}

TEST_F(ShoppingCartTest, RemovePartialQuantity) {
    cart.addProduct(*phone, 3);
    cart.removeProduct("prod_102", 2);
    EXPECT_EQ(cart.getItems().at("prod_102"), 1);
}

TEST_F(ShoppingCartTest, RemoveExactQuantityDeletes) {
    cart.addProduct(*phone, 3);
    cart.removeProduct("prod_102", 3);
    EXPECT_TRUE(cart.getItems().empty());
}

TEST_F(ShoppingCartTest, RemoveMoreThanInCart) {
    cart.addProduct(*phone, 2);
    EXPECT_THROW(cart.removeProduct("prod_102", 3), std::invalid_argument);
}

TEST_F(ShoppingCartTest, RemoveNonPositiveQuantity) {
    cart.addProduct(*phone, 2);
    EXPECT_THROW(cart.removeProduct("prod_102", 0), std::invalid_argument);
}

TEST_F(ShoppingCartTest, RemoveMissingProduct) {
    EXPECT_THROW(cart.removeProduct("unknown"), std::invalid_argument);
}

TEST_F(ShoppingCartTest, CalculateTotal) {
    cart.addProduct(*phone, 2); // 60000
    cart.addProduct(*book, 3);  // 1500
    EXPECT_NEAR(cart.calculateTotal(catalog), 61500.0, 1e-6);
}

TEST_F(ShoppingCartTest, CalculateTotalEmpty) {
    EXPECT_NEAR(cart.calculateTotal({}), 0.0, 1e-6);
}

TEST_F(ShoppingCartTest, CalculateTotalUnknownProduct) {
    cart.addProduct(*phone, 1);
    EXPECT_THROW(cart.calculateTotal({}), std::invalid_argument);
}

TEST_F(ShoppingCartTest, ApplyPromoDiscountsTotal) {
    cart.addProduct(*phone, 2);
    cart.addProduct(*book, 3);
    cart.applyPromo(PromoCode("SALE10", 10));
    EXPECT_NEAR(cart.calculateTotal(catalog), 55350.0, 1e-6);
}

TEST_F(ShoppingCartTest, ApplyPromoStoresPromo) {
    PromoCode promo("SALE10", 10);
    cart.applyPromo(promo);
    ASSERT_TRUE(cart.getPromo().has_value());
    EXPECT_EQ(cart.getPromo()->getCode(), "SALE10");
}

TEST_F(ShoppingCartTest, ApplyPromoReplacesPrevious) {
    cart.applyPromo(PromoCode("A", 5));
    cart.applyPromo(PromoCode("B", 20));
    ASSERT_TRUE(cart.getPromo().has_value());
    EXPECT_EQ(cart.getPromo()->getCode(), "B");
}

TEST_F(ShoppingCartTest, ApplyInactivePromoRejected) {
    PromoCode inactive("OLD", 10, false);
    EXPECT_THROW(cart.applyPromo(inactive), std::invalid_argument);
}

TEST_F(ShoppingCartTest, DeactivatedPromoDoesNotDiscount) {
    PromoCode promo("SALE10", 10);
    cart.addProduct(*phone, 1);
    cart.applyPromo(promo);
    // Меняем копию в корзине
    const_cast<PromoCode&>(*cart.getPromo()).setActive(false);
    EXPECT_NEAR(cart.calculateTotal(catalog), 30000.0, 1e-6);
}

TEST_F(ShoppingCartTest, RemovePromo) {
    cart.addProduct(*phone, 1);
    cart.applyPromo(PromoCode("SALE10", 10));
    cart.removePromo();
    EXPECT_FALSE(cart.getPromo().has_value());
    EXPECT_NEAR(cart.calculateTotal(catalog), 30000.0, 1e-6);
}

TEST_F(ShoppingCartTest, ClearResetsCartAndPromo) {
    cart.addProduct(*phone, 1);
    cart.applyPromo(PromoCode("SALE10", 10));
    cart.clear();
    EXPECT_FALSE(cart.getPromo().has_value());
    EXPECT_TRUE(cart.getItems().empty());
    EXPECT_EQ(cart.size(), 0);
}

TEST_F(ShoppingCartTest, SizeReturnsTotalQuantity) {
    cart.addProduct(*phone, 2);
    cart.addProduct(*book, 3);
    EXPECT_EQ(cart.size(), 5);
}