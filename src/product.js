class Product {
  constructor(id, name, price, stock) {
    if (typeof id !== 'string' || id.trim() === '') {
      throw new Error('Идентификатор товара должен быть непустой строкой');
    }
    if (typeof name !== 'string' || name.trim() === '') {
      throw new Error('Название товара должно быть непустой строкой');
    }
    if (typeof price !== 'number' || Number.isNaN(price) || price < 0) {
      throw new Error('Цена товара не может быть отрицательной');
    }
    if (!Number.isInteger(stock) || stock < 0) {
      throw new Error('Количество на складе не может быть отрицательным');
    }

    this.id = id;
    this.name = name;
    this.price = price;
    this.stock = stock;
  }
}

module.exports = { Product };