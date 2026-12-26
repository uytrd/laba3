from typing import Dict, Optional

from src.product import Product
from src.promo import PromoCode


class ShoppingCart:

    def __init__(self):
        self._items: Dict[str, int] = {}
        # Применённый промокод (None — скидки нет)
        self._promo: Optional[PromoCode] = None

    @property
    def items(self) -> Dict[str, int]:
        return dict(self._items)

    @property
    def promo(self) -> Optional[PromoCode]:
        return self._promo

    def add_product(self, product: Product, quantity: int) -> None:
        if not isinstance(quantity, int) or isinstance(quantity, bool):
            raise ValueError("Количество должно быть целым числом")
        if quantity <= 0:
            raise ValueError("Нельзя добавить 0 или отрицательное количество товаров")
        if not isinstance(product, Product):
            raise TypeError("Ожидается объект класса Product")

        current = self._items.get(product.id, 0)
        new_total = current + quantity

        if new_total > product.stock:
            raise ValueError(
                f"Недостаточно товара '{product.name}' на складе: "
                f"доступно {product.stock}, запрошено {new_total}"
            )

        self._items[product.id] = new_total

    def remove_product(self, product_id: str, quantity: Optional[int] = None) -> None:
        if product_id not in self._items:
            raise KeyError(f"Товар с id={product_id!r} отсутствует в корзине")

        if quantity is None:
            del self._items[product_id]
            return

        if not isinstance(quantity, int) or isinstance(quantity, bool):
            raise ValueError("Количество должно быть целым числом")
        if quantity <= 0:
            raise ValueError("Количество для удаления должно быть положительным")

        current = self._items[product_id]

        if quantity > current:
            raise ValueError(
                f"Нельзя удалить {quantity} шт. товара {product_id!r}: "
                f"в корзине только {current}"
            )

        if quantity == current:
            del self._items[product_id]
        else:
            self._items[product_id] = current - quantity

    def apply_promo(self, promo: PromoCode) -> None:
        if not isinstance(promo, PromoCode):
            raise TypeError("Ожидается объект класса PromoCode")
        if not promo.active:
            raise ValueError(f"Промокод {promo.code!r} неактивен")
        self._promo = promo

    def remove_promo(self) -> None:
        self._promo = None

    def _subtotal(self, products: Dict[str, Product]) -> float:
        """Сумма товаров в корзине без учёта скидки."""
        total = 0.0
        for product_id, qty in self._items.items():
            if product_id not in products:
                raise KeyError(f"Товар с id={product_id!r} не найден в каталоге")
            total += products[product_id].price * qty
        return total

    def calculate_total(self, products: Dict[str, Product]) -> float:
        total = self._subtotal(products)
        if self._promo is not None and self._promo.active:
            return self._promo.apply(total)
        return total

    def clear(self) -> None:
        self._items.clear()
        self._promo = None

    def __len__(self) -> int:
        return sum(self._items.values())