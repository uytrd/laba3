package main.java.com.example.shop;

import java.util.Collections;
import java.util.HashMap;
import java.util.Map;

/**
 * Корзина покупок.
 */
public class ShoppingCart {

    private final Map<String, Integer> items = new HashMap<>();
    private PromoCode promo;

    public Map<String, Integer> getItems() {
        return Collections.unmodifiableMap(items);
    }

    public PromoCode getPromo() {
        return promo;
    }

    /**
     * Добавляет товар в корзину или изменяет его количество.
     */
    public void addProduct(Product product, int quantity) {
        if (product == null) {
            throw new IllegalArgumentException("Товар не может быть null");
        }
        if (quantity <= 0) {
            throw new IllegalArgumentException("Нельзя добавить 0 или отрицательное количество товаров");
        }

        int current = items.getOrDefault(product.getId(), 0);
        int newTotal = current + quantity;

        if (newTotal > product.getStock()) {
            throw new IllegalArgumentException(
                    "Недостаточно товара '" + product.getName() + "' на складе: " +
                    "доступно " + product.getStock() + ", запрошено " + newTotal);
        }

        items.put(product.getId(), newTotal);
    }

    /**
     * Уменьшает количество товара или удаляет его полностью.
     */
    public void removeProduct(String productId) {
        removeProduct(productId, null);
    }

    public void removeProduct(String productId, Integer quantity) {
        if (!items.containsKey(productId)) {
            throw new IllegalArgumentException("Товар с id='" + productId + "' отсутствует в корзине");
        }

        if (quantity == null) {
            items.remove(productId);
            return;
        }

        if (quantity <= 0) {
            throw new IllegalArgumentException("Количество для удаления должно быть положительным");
        }

        int current = items.get(productId);
        if (quantity > current) {
            throw new IllegalArgumentException(
                    "Нельзя удалить " + quantity + " шт. товара '" + productId +
                    "': в корзине только " + current);
        }

        if (quantity == current) {
            items.remove(productId);
        } else {
            items.put(productId, current - quantity);
        }
    }

    /**
     * Применяет промокод.
     */
    public void applyPromo(PromoCode promo) {
        if (promo == null) {
            throw new IllegalArgumentException("Промокод не может быть null");
        }
        if (!promo.isActive()) {
            throw new IllegalArgumentException("Промокод '" + promo.getCode() + "' неактивен");
        }
        this.promo = promo;
    }

    public void removePromo() {
        this.promo = null;
    }

    /**
     * Сумма товаров в корзине без скидки.
     */
    private double subtotal(Map<String, Product> catalog) {
        double total = 0.0;
        for (Map.Entry<String, Integer> entry : items.entrySet()) {
            Product product = catalog.get(entry.getKey());
            if (product == null) {
                throw new IllegalArgumentException(
                        "Товар с id='" + entry.getKey() + "' не найден в каталоге");
            }
            total += product.getPrice() * entry.getValue();
        }
        return total;
    }

    /**
     * Итоговая стоимость корзины с учётом промокода.
     */
    public double calculateTotal(Map<String, Product> catalog) {
        double total = subtotal(catalog);
        if (promo != null && promo.isActive()) {
            return promo.apply(total);
        }
        return total;
    }

    public void clear() {
        items.clear();
        promo = null;
    }

    public int size() {
        return items.values().stream().mapToInt(Integer::intValue).sum();
    }
}