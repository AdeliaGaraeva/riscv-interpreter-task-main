<h1 align="center">RISCV Interpreter Tests</h1>

## 📝 Table of Contents

- [About](#about)
- [Prerequisites](#prerequisites)
- [Building](#building)
- [Running the tests](#tests)

## 🧐 About <a name = "about"></a>

Ваш интерпретатор должен представлять из себя исполняемый файл, принимающий в качестве парметров efl-файл под архитектуру RISCV и его аргументы.

Интерпретатор должен поддерживать системные вызовы на чтение/запись для stdin/stdout соотвественно, а также exit.

## Prerequisites <a name = "prerequisites"></a>

```
sudo apt install gcc-riscv64-unknown-elf​
```

## 🏁 Building <a name = "building"></a>

Общий набор тестов:
- echo (проверка работоспособности stdin/stdout)
- exit_code_argv (проверка argc, argv[] и exit code)
- rv32i
- rv32im
- rv32imf
- rv32inf_zbb
- extreme (TODO: массивные и разнообразные вычисления)


```
make
```

## 🔧 Running the tests <a name = "tests"></a>

```
make test INTERPRETER='<path_to_your_interpreter>'
```

Также для отладки можно и нужно пускать тесты `ручками`, все исполняемые файлы собираются в папке `bin`.
