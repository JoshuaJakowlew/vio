## vio — простая библиотека Video I/O (C++20)

Минимальный каркас проекта: основная библиотека `vio` и пример-приложение `vio_test_app`.

### Требования
- CMake 3.20+
- Conan 2.x
- Компилятор с поддержкой C++20

### Сборка
```bash
# 1) Инициализация профиля Conan (один раз)
conan profile detect --force

# 2) Установка зависимостей и генерация toolchain
conan install . --output-folder=build --build=missing

# 3) Конфигурация проекта CMake с использованием Conan toolchain
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release

# 4) Сборка
cmake --build build -j

# 5) Запуск пример-приложения
./build/vio_test_app
```

### Структура
```
include/vio/vio.hpp    # публичный интерфейс
src/vio.cpp            # реализация
apps/vio_test/main.cpp # простое тестовое приложение
```

### Заметки
- Сейчас библиотека не содержит реальной логики видео-ввода/вывода. Функция `vio::probe` бросает исключение — это заготовка для будущей реализации.
- Зависимости можно добавлять в `conanfile.txt` (секция `[requires]`), затем повторить шаги 2-4.


