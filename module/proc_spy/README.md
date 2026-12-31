# proc_spy

Учебный модуль ядра Linux, который создаёт виртуальный файл `/proc/sys_info` (`proc_create_data`) и при чтении выводит базовую информацию о процессе по заданному `PID` (имя команды `comm`, состояние `__state`, объём виртуальной памяти `total_vm` из `mm_struct`) с безопасным доступом к `task_struct` под `rcu_read_lock()`.

## Структура директории

* `main.c` — точка входа модуля (`__init` / `__exit`) и приём параметра `target_pid` через `module_param`.
* `proc_spy.c`, `proc_spy.h` — регистрация записи в `/proc`, обработчик чтения (`proc_read`) и поиск процесса по PID (`find_vpid` / `pid_task`).
* `Makefile` — сборка многофайлового модуля через `kbuild` и вспомогательные цели (`load`, `unload`, `clean`).
* `bad_practice/` — разбор реального Kernel Oops (Page Fault при разыменовании висячего указателя на стек завершившегося `insmod`), логи `dmesg`, дизассемблирование через `objdump` / `decodecode` и анализ причин. Анализ в decode_Code_from_dump.txt

## Сборка и запуск

```bash
make
make load PID=1
cat /proc/sys_info
make unload
```
