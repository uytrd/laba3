const { Product } = require('../src/product');

describe('Product', () => {
  test('создаётся корректно', () => {
    const p = new Product('prod_102', 'Смартфон', 29999.99, 10);
    expect(p.id).toBe('prod_102');
    expect(p.name).toBe('Смартфон');
    expect(p.price).toBe(29999.99);
    expect(p.stock).toBe(10);
  });

  test.each(['', '   ', null, 123])('отклоняет некорректный id: %p', (badId) => {
    expect(() => new Product(badId, 'Товар', 100, 1)).toThrow();
  });

  test.each([-1, -0.01, NaN, 'abc', null])('отклоняет некорректную цену: %p', (badPrice) => {
    expect(() => new Product('id1', 'Товар', badPrice, 1)).toThrow();
  });

  test.each([-1, 1.5, 'много', null])('отклоняет некорректный stock: %p', (badStock) => {
    expect(() => new Product('id1', 'Товар', 100, badStock)).toThrow();
  });

  test('отклоняет пустое название', () => {
    expect(() => new Product('id1', '   ', 100, 1)).toThrow();
  });
});