# My E-commerce Cart

Проект: классы `Product` и `ShoppingCart` с покрытием автотестами
на `pytest` и CI-пайплайном на GitHub Actions.

## CI

При каждом `push` или `pull_request` в `main`/`master` запускается пайплайн,
который:
1. Разворачивает Python 3.11.
2. Кэширует pip-зависимости.
3. Устанавливает пакеты из `requirements.txt`.
4. Прогоняет все тесты через `pytest`.