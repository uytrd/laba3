/** @type {import('jest').Config} */
module.exports = {
  // Где искать тесты
  testMatch: ['**/tests/**/*.test.js'],

  // Собирать покрытие только по исходникам
  collectCoverageFrom: ['src/**/*.js'],

  // Форматы отчёта: текст в консоль + HTML в coverage/
  coverageReporters: ['text', 'html', 'lcov'],

  // Порог покрытия 80 %. Если ниже — Jest завершится с ненулевым кодом,
  // и CI-пайплайн упадёт.
  coverageThreshold: {
    global: {
      lines: 80,
      branches: 80,
      functions: 80,
      statements: 80
    }
  }
};