const { Product } = require('../src/product');
const { PromoCode } = require('../src/promo');
const { ShoppingCart } = require('../src/shoppingCart');

describe('ShoppingCart', () => {
  let phone, book, cart, catalog;

  beforeEach(() => {
    phone = new Product('prod_102', 'Смартфон', 30000, 5);
    book  = new Product('prod_200', 'Книга', 500, 10);
    cart  = new ShoppingCart();
    catalog = { [phone.id]: phone, [book.id]: book };
  });

  // ---------- Добавление ----------

  test('добавляет товар', () => {
    cart.addProduct(phone, 2);
    expect(cart.items).toEqual({ prod_102: 2 });
  });

  test('увеличивает количество существующего товара', () => {
    cart.addProduct(phone, 2);
    cart.addProduct(phone, 3);
    expect(cart.items).toEqual({ prod_102: 5 });
  });

  test.each([0, -1, -10, 1.5, '2'])('отклоняет некорректное количество: %p', (qty) => {
    expect(() => cart.addProduct(phone, qty)).toThrow();
  });

  test('отклоняет превышение stock', () => {
    expect(() => cart.addProduct(phone, 6)).toThrow();
  });

  test('отклоняет превышение stock с учётом уже добавленного', () => {
    cart.addProduct(phone, 3);
    expect(() => cart.addProduct(phone, 3)).toThrow();
  });

  test('отклоняет не-Product', () => {
    expect(() => cart.addProduct('prod_102', 1)).toThrow(TypeError);
  });

  // ---------- Удаление ----------

  test('удаляет товар полностью без quantity', () => {
    cart.addProduct(phone, 3);
    cart.removeProduct('prod_102');
    expect(cart.items).toEqual({});
  });

  test('уменьшает количество частично', () => {
    cart.addProduct(phone, 3);
    cart.removeProduct('prod_102', 2);
    expect(cart.items).toEqual({ prod_102: 1 });
  });

  test('удаляет товар при точном совпадении quantity', () => {
    cart.addProduct(phone, 3);
    cart.removeProduct('prod_102', 3);
    expect(cart.items).toEqual({});
  });

  test('отклоняет удаление больше, чем в корзине', () => {
    cart.addProduct(phone, 2);
    expect(() => cart.removeProduct('prod_102', 3)).toThrow();
  });

  test('отклоняет неположительное quantity', () => {
    cart.addProduct(phone, 2);
    expect(() => cart.removeProduct('prod_102', 0)).toThrow();
  });

  test('отклоняет нецелое quantity', () => {
    cart.addProduct(phone, 2);
    expect(() => cart.removeProduct('prod_102', 1.5)).toThrow();
  });

  test('отклоняет удаление отсутствующего товара', () => {
    expect(() => cart.removeProduct('unknown')).toThrow();
  });

  // ---------- Стоимость ----------

  test('рассчитывает стоимость', () => {
    cart.addProduct(phone, 2); // 60000
    cart.addProduct(book, 3);  // 1500
    expect(cart.calculateTotal(catalog)).toBeCloseTo(61500);
  });

  test('пустая корзина — 0', () => {
    expect(cart.calculateTotal({})).toBe(0);
  });

  test('отклоняет товар, отсутствующий в каталоге', () => {
    cart.addProduct(phone, 1);
    expect(() => cart.calculateTotal({})).toThrow();
  });

  // ---------- Промокод ----------

  test('применяет скидку к итогу', () => {
    cart.addProduct(phone, 2);
    cart.addProduct(book, 3);
    cart.applyPromo(new PromoCode('SALE10', 10));
    expect(cart.calculateTotal(catalog)).toBeCloseTo(55350);
  });

  test('сохраняет применённый промокод', () => {
    const promo = new PromoCode('SALE10', 10);
    cart.applyPromo(promo);
    expect(cart.promo).toBe(promo);
  });

  test('заменяет предыдущий промокод', () => {
    cart.applyPromo(new PromoCode('A', 5));
    const second = new PromoCode('B', 20);
    cart.applyPromo(second);
    expect(cart.promo).toBe(second);
  });

  test('отклоняет не-PromoCode', () => {
    expect(() => cart.applyPromo('SALE10')).toThrow(TypeError);
  });

  test('отклоняет неактивный промокод', () => {
    expect(() => cart.applyPromo(new PromoCode('OLD', 10, false))).toThrow();
  });

  test('деактивация промокода отменяет скидку', () => {
    const promo = new PromoCode('SALE10', 10);
    cart.addProduct(phone, 1);
    cart.applyPromo(promo);
    promo.active = false;
    expect(cart.calculateTotal(catalog)).toBeCloseTo(30000);
  });

  test('removePromo убирает скидку', () => {
    cart.addProduct(phone, 1);
    cart.applyPromo(new PromoCode('SALE10', 10));
    cart.removePromo();
    expect(cart.promo).toBeNull();
    expect(cart.calculateTotal(catalog)).toBeCloseTo(30000);
  });

  test('clear сбрасывает корзину и промокод', () => {
    cart.addProduct(phone, 1);
    cart.applyPromo(new PromoCode('SALE10', 10));
    cart.clear();
    expect(cart.promo).toBeNull();
    expect(cart.items).toEqual({});
    expect(cart.size()).toBe(0);
  });

  test('size возвращает суммарное количество', () => {
    cart.addProduct(phone, 2);
    cart.addProduct(book, 3);
    expect(cart.size()).toBe(5);
  });
});