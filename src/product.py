class Product:

    def __init__(self, id: str, name: str, price: float, stock: int):
        if not isinstance(id, str) or not id.strip():
            raise ValueError("Идентификатор товара должен быть непустой строкой")
        if not isinstance(name, str) or not name.strip():
            raise ValueError("Название товара должно быть непустой строкой")
        if not isinstance(price, (int, float)) or price < 0:
            raise ValueError("Цена товара не может быть отрицательной")
        if not isinstance(stock, int) or stock < 0:
            raise ValueError("Количество на складе не может быть отрицательным")

        self.id = id
        self.name = name
        self.price = float(price)
        self.stock = stock