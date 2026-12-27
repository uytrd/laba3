#include <gtest/gtest.h>

#include "product.hpp"

TEST(ProductTest, CreatesSuccessfully) {
    Product p("prod_102", "Смартфон", 29999.99, 10);
    EXPECT_EQ(p.getId(), "prod_102");
    EXPECT_EQ(p.getName(), "Смартфон");
    EXPECT_DOUBLE_EQ(p.getPrice(), 29999.99);
    EXPECT_EQ(p.getStock(), 10);
}

TEST(ProductTest, RejectsBlankId) {
    EXPECT_THROW(Product("", "Товар", 100, 1), std::invalid_argument);
    EXPECT_THROW(Product("   ", "Товар", 100, 1), std::invalid_argument);
}

TEST(ProductTest, RejectsBlankName) {
    EXPECT_THROW(Product("id1", "", 100, 1), std::invalid_argument);
    EXPECT_THROW(Product("id1", "   ", 100, 1), std::invalid_argument);
}

TEST(ProductTest, RejectsNegativePrice) {
    EXPECT_THROW(Product("id1", "Товар", -1.0, 1), std::invalid_argument);
}

TEST(ProductTest, RejectsNegativeStock) {
    EXPECT_THROW(Product("id1", "Товар", 100, -1), std::invalid_argument);
}