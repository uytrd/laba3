from typing import Dict

from src.product import Product

class ShoppingCart:

    def __init__(self):
        self._items: Dict[str, int] = {}

    @property
    def items(self) -> Dict[str, int]:
        """Возвращает копию словаря товаров в корзине (только для чтения)."""
        return dict(self._items)

    def add_product(self, product: Product, quantity: int) -> None:
        current = self._items.get(product.id, 0)
        new_total = current + quantity

        if new_total > product.stock:
            raise ValueError(
                f"Недостаточно товара '{product.name}' на складе: "
                f"доступно {product.stock}, запрошено {new_total}"
            )

        self._items[product.id] = new_total

    def remove_product(self, product_id: str, quantity: int = None) -> None:
        if product_id not in self._items:
            raise KeyError(f"Товар с id={product_id!r} отсутствует в корзине")

        if quantity is None:
            # Полное удаление товара
            del self._items[product_id]
            return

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

    def calculate_total(self, products: Dict[str, Product]) -> float:
        total = 0.0
        for product_id, qty in self._items.items():
            total += products[product_id].price * qty
        return total

    def clear(self) -> None:
        self._items.clear()

    def __len__(self) -> int:
        return sum(self._items.values())