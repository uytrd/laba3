import pytest

from src.promo import PromoCode


def test_promo_creation():
    p = PromoCode("sale10", 10)
    assert p.code == "SALE10"          # нормализация регистра.
    assert p.discount_percent == 10
    assert p.active is True


@pytest.mark.parametrize("bad_code", ["", "   ", None, 123])
def test_promo_invalid_code(bad_code):
    with pytest.raises(ValueError):
        PromoCode(bad_code, 10)


@pytest.mark.parametrize("bad_pct", [0, -5, 101, 1.5, "10", True])
def test_promo_invalid_discount(bad_pct):
    with pytest.raises(ValueError):
        PromoCode("SALE", bad_pct)


def test_promo_invalid_active():
    with pytest.raises(ValueError):
        PromoCode("SALE", 10, active="yes")


def test_promo_apply_basic():
    p = PromoCode("SALE10", 10)
    assert p.apply(1000.0) == pytest.approx(900.0)


def test_promo_apply_full_discount():
    p = PromoCode("FREE", 100)
    assert p.apply(500.0) == pytest.approx(0.0)


def test_promo_apply_inactive_returns_same():
    p = PromoCode("SALE10", 10, active=False)
    assert p.apply(1000.0) == pytest.approx(1000.0)


def test_promo_apply_negative_amount():
    p = PromoCode("SALE10", 10)
    with pytest.raises(ValueError):
        p.apply(-100.0)