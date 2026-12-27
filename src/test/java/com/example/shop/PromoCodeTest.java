package test.java.com.example.shop;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

import static org.junit.jupiter.api.Assertions.*;

class PromoCodeTest {

    @Test
    void normalizesCodeToUpperCase() {
        PromoCode p = new PromoCode("sale10", 10);
        assertEquals("SALE10", p.getCode());
        assertEquals(10, p.getDiscountPercent());
        assertTrue(p.isActive());
    }

    @ParameterizedTest
    @ValueSource(strings = {"", "   "})
    void rejectsBlankCode(String code) {
        assertThrows(IllegalArgumentException.class, () -> new PromoCode(code, 10));
    }

    @Test
    void rejectsNullCode() {
        assertThrows(IllegalArgumentException.class, () -> new PromoCode(null, 10));
    }

    @ParameterizedTest
    @ValueSource(ints = {0, -5, 101, 200})
    void rejectsInvalidDiscount(int pct) {
        assertThrows(IllegalArgumentException.class, () -> new PromoCode("SALE", pct));
    }

    @Test
    void appliesDiscount() {
        PromoCode p = new PromoCode("SALE10", 10);
        assertEquals(900.0, p.apply(1000.0), 0.0001);
    }

    @Test
    void appliesFullDiscount() {
        PromoCode p = new PromoCode("FREE", 100);
        assertEquals(0.0, p.apply(500.0), 0.0001);
    }

    @Test
    void inactivePromoDoesNotDiscount() {
        PromoCode p = new PromoCode("OLD", 10, false);
        assertEquals(1000.0, p.apply(1000.0), 0.0001);
    }

    @Test
    void rejectsNegativeAmount() {
        PromoCode p = new PromoCode("SALE10", 10);
        assertThrows(IllegalArgumentException.class, () -> p.apply(-100.0));
    }

    @Test
    void deactivateAndReactivate() {
        PromoCode p = new PromoCode("SALE10", 10);
        p.setActive(false);
        assertFalse(p.isActive());
        assertEquals(1000.0, p.apply(1000.0), 0.0001);
        p.setActive(true);
        assertTrue(p.isActive());
        assertEquals(900.0, p.apply(1000.0), 0.0001);
    }
}