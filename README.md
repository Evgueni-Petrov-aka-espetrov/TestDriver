# TestDriver

Тестировщики лабораторных работ по дисциплине «Программирование» ФИТ НГУ.

## Готовые программы

Откройте [AppVeyor](https://ci.appveyor.com/project/Evgueni-Petrov-aka-espetrov/testdriver),
выберите успешную сборку нужной версии, затем задание Ubuntu или Visual Studio 2015
и раздел Artifacts. Срок хранения архивов ограничен. В архиве для Linux
исполняемые файлы без расширения, для Windows — с расширением `.exe`.

Для lab3-1 используйте тестировщик lab3-0, для lab8-1 — тестировщик lab8-0.
В некоторых архивах вместо символической ссылки сохраняется файл с именем её цели.

## Сборка и проверка

В Linux с установленными CMake, GCC и статическими библиотеками выполните
из корня репозитория

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
cd build
ctest --output-on-failure
```

В командной строке разработчика Visual Studio для Windows

```bat
cmake -S . -B build
cmake --build build --config Release
cd build
ctest -C Release --output-on-failure
```

Для кросс-компиляции под Windows на Ubuntu установите пакет `gcc-mingw-w64-i686`.

```sh
cmake -S . -B bw -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_C_COMPILER=i686-w64-mingw32-gcc
cmake --build bw -j
```

Запускайте тестировщики по одному в отдельном рабочем каталоге.
Они перезаписывают `in.txt`, `out.txt`, а для lab-akinator ещё и `tree.txt`.
Используйте пути без пробелов. Например, из каталога сборки в Linux

```sh
./testlab0 ../test/lab0
ctest -R '^check-' --output-on-failure
```

## Изменения в тестировщиках

- Общий код запуска и проверки находится в `testDriver.c` и `testLab.h`.
  Файлы `testlab*.c` задают тесты и ограничения отдельных работ.
- При изменении условия проверьте тестовые данные, ожидаемые ответы и эталонные
  программы для Linux и Windows в `test`. Сохраните право на исполнение в Linux.
- В `checks` добавляйте проверки, которые отличают ошибочный ответ от допустимого.
  Запустите весь набор CTest, включая тесты на эталонах.
- Новый тестировщик добавьте в список `TEST_LAB_SOURCES` в `CMakeLists.txt`.
  AppVeyor собирает проект, запускает CTest и упаковывает тестировщики по маске
  `testlab*`. Настройки сборки находятся в `.appveyor.yml`.
