package test.java.com.example.shop;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

import java.util.Map;

import static org.junit.jupiter.api.Assertions.*;

class ShoppingCartTest {

    private Product phone;
    private Product book;
    private ShoppingCart cart;
    private Map<String, Product> catalog;

    @BeforeEach
    void setUp() {
        phone = new Product("prod_102", "Смартфон", 30000.0, 5);
        book  = new Product("prod_200", "Книга", 500.0, 10);
        cart  = new ShoppingCart();
        catalog = Map.of(phone.getId(), phone, book.getId(), book);
    }

    // ---------- Добавление ----------

    @Test
    void addProductSuccess() {
        cart.addProduct(phone, 2);
        assertEquals(Map.of("prod_102", 2), cart.getItems());
    }

    @Test
    void addProductIncreasesQuantity() {
        cart.addProduct(phone, 2);
        cart.addProduct(phone, 3);
        assertEquals(Map.of("prod_102", 5), cart.getItems());
    }

    @ParameterizedTest
    @ValueSource(ints = {0, -1, -10})
    void addProductRejectsNonPositive(int qty) {
        assertThrows(IllegalArgumentException.class, () -> cart.addProduct(phone, qty));
    }

    @Test
    void addProductExceedsStock() {
        assertThrows(IllegalArgumentException.class, () -> cart.addProduct(phone, 6));
    }

    @Test
    void addProductExceedsStockWithExisting() {
        cart.addProduct(phone, 3);
        assertThrows(IllegalArgumentException.class, () -> cart.addProduct(phone, 3));
    }

    @Test
    void addProductNullRejected() {
        assertThrows(IllegalArgumentException.class, () -> cart.addProduct(null, 1));
    }

    // ---------- Удаление ----------

    @Test
    void removeFullWithoutQuantity() {
        cart.addProduct(phone, 3);
        cart.removeProduct("prod_102");
        assertTrue(cart.getItems().isEmpty());
    }

    @Test
    void removePartialQuantity() {
        cart.addProduct(phone, 3);
        cart.removeProduct("prod_102", 2);
        assertEquals(Map.of("prod_102", 1), cart.getItems());
    }

    @Test
    void removeExactQuantityDeletes() {
        cart.addProduct(phone, 3);
        cart.removeProduct("prod_102", 3);
        assertTrue(cart.getItems().isEmpty());
    }

    @Test
    void removeMoreThanInCart() {
        cart.addProduct(phone, 2);
        assertThrows(IllegalArgumentException.class,
                () -> cart.removeProduct("prod_102", 3));
    }

    @Test
    void removeNonPositiveQuantity() {
        cart.addProduct(phone, 2);
        assertThrows(IllegalArgumentException.class,
                () -> cart.removeProduct("prod_102", 0));
    }

    @Test
    void removeMissingProduct() {
        assertThrows(IllegalArgumentException.class,
                () -> cart.removeProduct("unknown"));
    }

    // ---------- Стоимость ----------

    @Test
    void calculateTotal() {
        cart.addProduct(phone, 2); // 60000
        cart.addProduct(book, 3);  // 1500
        assertEquals(61500.0, cart.calculateTotal(catalog), 0.0001);
    }

    @Test
    void calculateTotalEmpty() {
        assertEquals(0.0, cart.calculateTotal(Map.of()), 0.0001);
    }

    @Test
    void calculateTotalUnknownProduct() {
        cart.addProduct(phone, 1);
        assertThrows(IllegalArgumentException.class,
                () -> cart.calculateTotal(Map.of()));
    }

    // ---------- Промокод ----------

    @Test
    void applyPromoDiscountsTotal() {
        cart.addProduct(phone, 2);
        cart.addProduct(book, 3);
        cart.applyPromo(new PromoCode("SALE10", 10));
        assertEquals(55350.0, cart.calculateTotal(catalog), 0.0001);
    }

    @Test
    void applyPromoStoresPromo() {
        PromoCode promo = new PromoCode("SALE10", 10);
        cart.applyPromo(promo);
        assertSame(promo, cart.getPromo());
    }

    @Test
    void applyPromoReplacesPrevious() {
        cart.applyPromo(new PromoCode("A", 5));
        PromoCode second = new PromoCode("B", 20);
        cart.applyPromo(second);
        assertSame(second, cart.getPromo());
    }

    @Test
    void applyNullPromoRejected() {
        assertThrows(IllegalArgumentException.class, () -> cart.applyPromo(null));
    }

    @Test
    void applyInactivePromoRejected() {
        assertThrows(IllegalArgumentException.class,
                () -> cart.applyPromo(new PromoCode("OLD", 10, false)));
    }

    @Test
    void deactivatedPromoDoesNotDiscount() {
        PromoCode promo = new PromoCode("SALE10", 10);
        cart.addProduct(phone, 1);
        cart.applyPromo(promo);
        promo.setActive(false);
        assertEquals(30000.0, cart.calculateTotal(catalog), 0.0001);
    }

    @Test
    void removePromo() {
        cart.addProduct(phone, 1);
        cart.applyPromo(new PromoCode("SALE10", 10));
        cart.removePromo();
        assertNull(cart.getPromo());
        assertEquals(30000.0, cart.calculateTotal(catalog), 0.0001);
    }

    @Test
    void clearResetsCartAndPromo() {
        cart.addProduct(phone, 1);
        cart.applyPromo(new PromoCode("SALE10", 10));
        cart.clear();
        assertNull(cart.getPromo());
        assertTrue(cart.getItems().isEmpty());
    }

    @Test
    void sizeReturnsTotalQuantity() {
        cart.addProduct(phone, 2);
        cart.addProduct(book, 3);
        assertEquals(5, cart.size());
    }
}