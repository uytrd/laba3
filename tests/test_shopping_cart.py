import pytest

from src.product import Product
from src.shopping_cart import ShoppingCart


@pytest.fixture
def phone():
    return Product("prod_102", "Смартфон", 30000.0, 5)


@pytest.fixture
def book():
    return Product("prod_200", "Книга", 500.0, 10)


@pytest.fixture
def cart():
    return ShoppingCart()


# ---------- Добавление товара ----------

def test_add_product_success(cart, phone):
    cart.add_product(phone, 2)
    assert cart.items == {"prod_102": 2}


def test_add_product_increases_quantity(cart, phone):
    cart.add_product(phone, 2)
    cart.add_product(phone, 3)
    assert cart.items == {"prod_102": 5}


@pytest.mark.parametrize("qty", [0, -1, -10])
def test_add_product_rejects_non_positive(cart, phone, qty):
    with pytest.raises(ValueError):
        cart.add_product(phone, qty)


def test_add_product_exceeds_stock(cart, phone):
    with pytest.raises(ValueError):
        cart.add_product(phone, 6)  # stock = 5


def test_add_product_exceeds_stock_with_existing(cart, phone):
    cart.add_product(phone, 3)
    with pytest.raises(ValueError):
        cart.add_product(phone, 3)  # 3 + 3 = 6 > 5


def test_add_product_wrong_type(cart, phone):
    with pytest.raises(TypeError):
        cart.add_product("prod_102", 1)


def test_add_product_non_int_quantity(cart, phone):
    with pytest.raises(ValueError):
        cart.add_product(phone, 1.5)


# ---------- Удаление товара ----------

def test_remove_full_without_quantity(cart, phone):
    cart.add_product(phone, 3)
    cart.remove_product("prod_102")
    assert cart.items == {}


def test_remove_partial_quantity(cart, phone):
    cart.add_product(phone, 3)
    cart.remove_product("prod_102", 2)
    assert cart.items == {"prod_102": 1}


def test_remove_exact_quantity_deletes(cart, phone):
    cart.add_product(phone, 3)
    cart.remove_product("prod_102", 3)
    assert cart.items == {}


def test_remove_more_than_in_cart(cart, phone):
    cart.add_product(phone, 2)
    with pytest.raises(ValueError):
        cart.remove_product("prod_102", 3)


def test_remove_non_positive_quantity(cart, phone):
    cart.add_product(phone, 2)
    with pytest.raises(ValueError):
        cart.remove_product("prod_102", 0)


def test_remove_missing_product(cart):
    with pytest.raises(KeyError):
        cart.remove_product("unknown")


# ---------- Расчёт стоимости ----------

def test_calculate_total(cart, phone, book):
    cart.add_product(phone, 2)   # 60000
    cart.add_product(book, 3)    # 1500
    catalog = {phone.id: phone, book.id: book}
    assert cart.calculate_total(catalog) == pytest.approx(61500.0)


def test_calculate_total_empty_cart(cart):
    assert cart.calculate_total({}) == 0.0


def test_calculate_total_unknown_product(cart, phone):
    cart.add_product(phone, 1)
    with pytest.raises(KeyError):
        cart.calculate_total({})


def test_clear_cart(cart, phone):
    cart.add_product(phone, 2)
    cart.clear()
    assert cart.items == {}
    assert len(cart) == 0

    # ---------- Промокод ----------

from src.promo import PromoCode


def test_apply_promo_discounts_total(cart, phone, book):
    cart.add_product(phone, 2)   # 60000
    cart.add_product(book, 3)    # 1500
    catalog = {phone.id: phone, book.id: book}
    cart.apply_promo(PromoCode("SALE10", 10))
    assert cart.calculate_total(catalog) == pytest.approx(55350.0)


def test_apply_promo_sets_promo_property(cart):
    promo = PromoCode("SALE10", 10)
    cart.apply_promo(promo)
    assert cart.promo is promo


def test_apply_promo_replaces_previous(cart):
    cart.apply_promo(PromoCode("A", 5))
    second = PromoCode("B", 20)
    cart.apply_promo(second)
    assert cart.promo is second


def test_apply_promo_wrong_type(cart):
    with pytest.raises(TypeError):
        cart.apply_promo("SALE10")


def test_apply_inactive_promo_raises(cart):
    with pytest.raises(ValueError):
        cart.apply_promo(PromoCode("OLD", 10, active=False))


def test_apply_promo_then_deactivate_does_not_discount(cart, phone):
    promo = PromoCode("SALE10", 10)
    cart.add_product(phone, 1)  # 30000
    cart.apply_promo(promo)
    promo.active = False        # «погасили» промокод
    catalog = {phone.id: phone}
    assert cart.calculate_total(catalog) == pytest.approx(30000.0)


def test_remove_promo(cart, phone):
    cart.add_product(phone, 1)
    cart.apply_promo(PromoCode("SALE10", 10))
    cart.remove_promo()
    assert cart.promo is None
    assert cart.calculate_total({phone.id: phone}) == pytest.approx(30000.0)


def test_clear_resets_promo(cart, phone):
    cart.add_product(phone, 1)
    cart.apply_promo(PromoCode("SALE10", 10))
    cart.clear()
    assert cart.promo is None
    assert cart.items == {}