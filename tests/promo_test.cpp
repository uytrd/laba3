#include <gtest/gtest.h>

#include "promo.hpp"

TEST(PromoCodeTest, NormalizesCodeToUpperCase) {
    PromoCode p("sale10", 10);
    EXPECT_EQ(p.getCode(), "SALE10");
    EXPECT_EQ(p.getDiscountPercent(), 10);
    EXPECT_TRUE(p.isActive());
}

TEST(PromoCodeTest, RejectsBlankCode) {
    EXPECT_THROW(PromoCode("", 10), std::invalid_argument);
    EXPECT_THROW(PromoCode("   ", 10), std::invalid_argument);
}

TEST(PromoCodeTest, RejectsInvalidDiscount) {
    EXPECT_THROW(PromoCode("SALE", 0), std::invalid_argument);
    EXPECT_THROW(PromoCode("SALE", -5), std::invalid_argument);
    EXPECT_THROW(PromoCode("SALE", 101), std::invalid_argument);
}

TEST(PromoCodeTest, AppliesDiscount) {
    PromoCode p("SALE10", 10);
    EXPECT_NEAR(p.apply(1000.0), 900.0, 1e-6);
}

TEST(PromoCodeTest, AppliesFullDiscount) {
    PromoCode p("FREE", 100);
    EXPECT_NEAR(p.apply(500.0), 0.0, 1e-6);
}

TEST(PromoCodeTest, InactiveDoesNotDiscount) {
    PromoCode p("OLD", 10, false);
    EXPECT_NEAR(p.apply(1000.0), 1000.0, 1e-6);
}

TEST(PromoCodeTest, RejectsNegativeAmount) {
    PromoCode p("SALE10", 10);
    EXPECT_THROW(p.apply(-100.0), std::invalid_argument);
}

TEST(PromoCodeTest, DeactivateAndReactivate) {
    PromoCode p("SALE10", 10);
    p.setActive(false);
    EXPECT_FALSE(p.isActive());
    EXPECT_NEAR(p.apply(1000.0), 1000.0, 1e-6);
    p.setActive(true);
    EXPECT_TRUE(p.isActive());
    EXPECT_NEAR(p.apply(1000.0), 900.0, 1e-6);
}