# АК2: розроблення модулів Linux Kernel (ЛР4–ЛР6)

Бузинарський К.Є., група ІО-45, номер у списку 3.

Модулі зібрано для ядра Linux 5.4.302 (ARM, multi_v7_defconfig) з лабораторної роботи 3 і перевірено в емуляторі QEMU (машина virt).

| Каталог | Лабораторна | Що всередині |
| --- | --- | --- |
| `lab4` | ЛР4 (частина 1) | модуль `hello`: параметр `howmany`, список із часом кожного привітання |
| `lab5` | ЛР5 (частина 2) | модулі `hello1` (експортує `print_hello()`) і `hello2` (параметр `howmany`), заголовок `inc/hello1.h` |
| `lab6` | ЛР6 (частина 3) | модуль `hello` з `BUG_ON()` і штучною помилкою kmalloc, Makefile з налагоджувальною інформацією |

## Збирання

```
export ARCH=arm
export CROSS_COMPILE=arm-linux-gnueabihf-
export KDIR=$HOME/repos/linux-stable
cd lab4 && make
```

Так само для `lab5` і `lab6`. Перевірка стилю коду:

```
$KDIR/scripts/checkpatch.pl -f lab4/hello.c
```
