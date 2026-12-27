const { PromoCode } = require('../src/promo');

describe('PromoCode', () => {
  test('нормализует код в верхний регистр', () => {
    const p = new PromoCode('sale10', 10);
    expect(p.code).toBe('SALE10');
    expect(p.discountPercent).toBe(10);
    expect(p.active).toBe(true);
  });

  test.each(['', '   ', null, 123])('отклоняет некорректный код: %p', (badCode) => {
    expect(() => new PromoCode(badCode, 10)).toThrow();
  });

  test.each([0, -5, 101, 1.5, '10', true])('отклоняет некорректный процент: %p', (badPct) => {
    expect(() => new PromoCode('SALE', badPct)).toThrow();
  });

  test('отклоняет некорректный active', () => {
    expect(() => new PromoCode('SALE', 10, 'yes')).toThrow();
  });

  test('применяет скидку', () => {
    const p = new PromoCode('SALE10', 10);
    expect(p.apply(1000)).toBeCloseTo(900);
  });

  test('применяет 100% скидку', () => {
    const p = new PromoCode('FREE', 100);
    expect(p.apply(500)).toBeCloseTo(0);
  });

  test('неактивный промокод не даёт скидку', () => {
    const p = new PromoCode('SALE10', 10, false);
    expect(p.apply(1000)).toBeCloseTo(1000);
  });

  test('отклоняет отрицательную сумму', () => {
    const p = new PromoCode('SALE10', 10);
    expect(() => p.apply(-100)).toThrow();
  });
});