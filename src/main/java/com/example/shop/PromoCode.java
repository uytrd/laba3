package com.example.shop;

/**
 * Промокод на скидку.
 */
public class PromoCode {

    private final String code;
    private final int discountPercent;
    private boolean active;

    public PromoCode(String code, int discountPercent, boolean active) {
        if (code == null || code.isBlank()) {
            throw new IllegalArgumentException("Код промокода должен быть непустой строкой");
        }
        if (discountPercent <= 0 || discountPercent > 100) {
            throw new IllegalArgumentException("Процент скидки должен быть в диапазоне (0, 100]");
        }

        this.code = code.trim().toUpperCase();
        this.discountPercent = discountPercent;
        this.active = active;
    }

    public PromoCode(String code, int discountPercent) {
        this(code, discountPercent, true);
    }

    public String getCode() {
        return code;
    }

    public int getDiscountPercent() {
        return discountPercent;
    }

    public boolean isActive() {
        return active;
    }

    public void setActive(boolean active) {
        this.active = active;
    }

    /**
     * Применяет скидку к сумме.
     */
    public double apply(double amount) {
        if (amount < 0) {
            throw new IllegalArgumentException("Сумма не может быть отрицательной");
        }
        if (!active) {
            return amount;
        }
        return amount * (100 - discountPercent) / 100.0;
    }

    @Override
    public String toString() {
        return "PromoCode{code='" + code + "', discountPercent=" + discountPercent +
                ", active=" + active + "}";
    }
}