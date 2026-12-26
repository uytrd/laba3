class PromoCode:

    def __init__(self, code: str, discount_percent: int, active: bool = True):
        if not isinstance(code, str) or not code.strip():
            raise ValueError("Код промокода должен быть непустой строкой")
        if not isinstance(discount_percent, int) or isinstance(discount_percent, bool):
            raise ValueError("Процент скидки должен быть целым числом")
        if not 0 < discount_percent <= 100:
            raise ValueError("Процент скидки должен быть в диапазоне (0, 100]")
        if not isinstance(active, bool):
            raise ValueError("Флаг активности должен быть булевым значением")

        self.code = code.strip().upper()
        self.discount_percent = discount_percent
        self.active = active

    def apply(self, amount: float) -> float:
        if amount < 0:
            raise ValueError("Сумма не может быть отрицательной")
        if not self.active:
            return float(amount)
        return float(amount) * (100 - self.discount_percent) / 100