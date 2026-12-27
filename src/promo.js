class PromoCode {

  constructor(code, discountPercent, active = true) {
    if (typeof code !== 'string' || code.trim() === '') {
      throw new Error('Код промокода должен быть непустой строкой');
    }
    if (
      typeof discountPercent !== 'number' ||
      !Number.isInteger(discountPercent) ||
      discountPercent <= 0 ||
      discountPercent > 100
    ) {
      throw new Error('Процент скидки должен быть целым числом в диапазоне (0, 100]');
    }
    if (typeof active !== 'boolean') {
      throw new Error('Флаг активности должен быть булевым значением');
    }

    this.code = code.trim().toUpperCase();
    this.discountPercent = discountPercent;
    this.active = active;
  }

  /**
   * Применяет скидку к сумме.
   * Если промокод неактивен — возвращает сумму без изменений.
   * @param {number} amount
   * @returns {number}
   */
  apply(amount) {
    if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
      throw new Error('Сумма не может быть отрицательной');
    }
    if (!this.active) {
      return amount;
    }
    return (amount * (100 - this.discountPercent)) / 100;
  }
}

module.exports = { PromoCode };