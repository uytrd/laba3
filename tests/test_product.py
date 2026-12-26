"""Тесты для класса Product."""

import pytest

from src.product import Product


def test_product_creation():
    p = Product("prod_102", "Смартфон", 29999.99, 10)
    assert p.id == "prod_102"
    assert p.name == "Смартфон"
    assert p.price == 29999.99
    assert p.stock == 10


def test_product_price_is_float():
    p = Product("prod_1", "Книга", 500, 3)
    assert isinstance(p.price, float)


@pytest.mark.parametrize("bad_id", ["", "   ", None, 123])
def test_product_invalid_id(bad_id):
    with pytest.raises(ValueError):
        Product(bad_id, "Товар", 100, 1)


@pytest.mark.parametrize("bad_price", [-1, -0.01, "abc", None])
def test_product_invalid_price(bad_price):
    with pytest.raises(ValueError):
        Product("id1", "Товар", bad_price, 1)


@pytest.mark.parametrize("bad_stock", [-1, 1.5, "много", None])
def test_product_invalid_stock(bad_stock):
    with pytest.raises(ValueError):
        Product("id1", "Товар", 100, bad_stock)