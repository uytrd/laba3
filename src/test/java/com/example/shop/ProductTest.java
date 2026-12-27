package test.java.com.example.shop;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

import static org.junit.jupiter.api.Assertions.*;

class ProductTest {

    @Test
    void createsProductSuccessfully() {
        Product p = new Product("prod_102", "Смартфон", 29999.99, 10);
        assertEquals("prod_102", p.getId());
        assertEquals("Смартфон", p.getName());
        assertEquals(29999.99, p.getPrice());
        assertEquals(10, p.getStock());
    }

    @ParameterizedTest
    @ValueSource(strings = {"", "   "})
    void rejectsBlankId(String id) {
        assertThrows(IllegalArgumentException.class,
                () -> new Product(id, "Товар", 100, 1));
    }

    @Test
    void rejectsNullId() {
        assertThrows(IllegalArgumentException.class,
                () -> new Product(null, "Товар", 100, 1));
    }

    @ParameterizedTest
    @ValueSource(doubles = {-1.0, -0.01})
    void rejectsNegativePrice(double price) {
        assertThrows(IllegalArgumentException.class,
                () -> new Product("id1", "Товар", price, 1));
    }

    @ParameterizedTest
    @ValueSource(ints = {-1, -100})
    void rejectsNegativeStock(int stock) {
        assertThrows(IllegalArgumentException.class,
                () -> new Product("id1", "Товар", 100, stock));
    }

    @Test
    void toStringContainsFields() {
        Product p = new Product("id1", "Книга", 500, 3);
        String s = p.toString();
        assertTrue(s.contains("id1"));
        assertTrue(s.contains("Книга"));
    }
}