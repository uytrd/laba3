const { PromoCode } = require('./promo');

class ShoppingCart {
  constructor() {
    /** @type {Record<string, number>} */
    this._items = {};
    /** @type {PromoCode|null} */
    this._promo = null;
  }

  get items() {
    return { ...this._items };
  }

  get promo() {
    return this._promo;
  }

  /**
   * Добавляет товар в корзину или изменяет его количество.
   * @param {import('./product').Product} product
   * @param {number} quantity
   */
  addProduct(product, quantity) {
    if (!product || typeof product !== 'object' || !product.id) {
      throw new TypeError('Ожидается объект класса Product');
    }
    if (!Number.isInteger(quantity)) {
      throw new Error('Количество должно быть целым числом');
    }
    if (quantity <= 0) {
      throw new Error('Нельзя добавить 0 или отрицательное количество товаров');
    }

    const current = this._items[product.id] || 0;
    const newTotal = current + quantity;

    if (newTotal > product.stock) {
      throw new Error(
        `Недостаточно товара '${product.name}' на складе: ` +
        `доступно ${product.stock}, запрошено ${newTotal}`
      );
    }

    this._items[product.id] = newTotal;
  }

  /**
   * Уменьшает количество товара в корзине или полностью его удаляет.
   * @param {string} productId
   * @param {number|null} [quantity=null]
   */
  removeProduct(productId, quantity = null) {
    if (!Object.prototype.hasOwnProperty.call(this._items, productId)) {
      throw new Error(`Товар с id='${productId}' отсутствует в корзине`);
    }

    if (quantity === null) {
      delete this._items[productId];
      return;
    }

    if (!Number.isInteger(quantity)) {
      throw new Error('Количество должно быть целым числом');
    }
    if (quantity <= 0) {
      throw new Error('Количество для удаления должно быть положительным');
    }

    const current = this._items[productId];

    if (quantity > current) {
      throw new Error(
        `Нельзя удалить ${quantity} шт. товара '${productId}': ` +
        `в корзине только ${current}`
      );
    }

    if (quantity === current) {
      delete this._items[productId];
    } else {
      this._items[productId] = current - quantity;
    }
  }

  /**
   * Применяет промокод к корзине.
   * @param {PromoCode} promo
   */
  applyPromo(promo) {
    if (!(promo instanceof PromoCode)) {
      throw new TypeError('Ожидается объект класса PromoCode');
    }
    if (!promo.active) {
      throw new Error(`Промокод '${promo.code}' неактивен`);
    }
    this._promo = promo;
  }

  /** Убирает применённый промокод. */
  removePromo() {
    this._promo = null;
  }

  /**
   * Сумма товаров в корзине без скидки.
   * @param {Record<string, import('./product').Product>} catalog
   * @returns {number}
   */
  _subtotal(catalog) {
    let total = 0;
    for (const [productId, qty] of Object.entries(this._items)) {
      const product = catalog[productId];
      if (!product) {
        throw new Error(`Товар с id='${productId}' не найден в каталоге`);
      }
      total += product.price * qty;
    }
    return total;
  }

  /**
   * Итоговая стоимость корзины с учётом промокода.
   * @param {Record<string, import('./product').Product>} catalog
   * @returns {number}
   */
  calculateTotal(catalog) {
    const total = this._subtotal(catalog);
    if (this._promo && this._promo.active) {
      return this._promo.apply(total);
    }
    return total;
  }

  clear() {
    this._items = {};
    this._promo = null;
  }

  size() {
    return Object.values(this._items).reduce((sum, qty) => sum + qty, 0);
  }
}

module.exports = { ShoppingCart };