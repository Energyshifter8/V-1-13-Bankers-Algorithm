# V-1-13 – Banker's Algorithm

**F.CSM302 Үйлдлийн систем • Бие даалт 2 (Final)** • Release: [`v2.0-final`](https://github.com/Energyshifter8/V-1-13-Bankers-Algorithm/releases/tag/v2.0-final)

| Талбар | Мэдээлэл |
|---|---|
| Хуваарилалтын код | V-1-13 |
| Төсөл | Banker's Algorithm (Programming Project, Бүлэг 8 – Deadlocks) |
| Сурах бичиг | A. Silberschatz, P. B. Galvin, G. Gagne, *Operating System Concepts*, 10th ed., Wiley, 2018 |
| UI дүрслэл | Resource graph |

## Багийн гишүүд

| № | Оюутны код | Нэр |
|---|---|---|
| 1 | B241910014 | Б.Намуунаа (БД2 бэлтгэсэн) |
| 2 | B241910044 | Б.Тэмүүлэн |
| 3 | B232270148 | А.Бат-Эрдэнэ |
| 4 | B222270050 | Ё.Болормаа |
| 5 | B242270026 | Н.Лууболд |

## Зорилго

Сурах бичгийн 8-р бүлгийн Programming Project-д заасан **Banker's Algorithm**-ийг хэрэгжүүлсэн.
Харилцагч (thread/customer) нөөц хүсэх (`RQ`) болон чөлөөлөх (`RL`) үед банкир зөвхөн
систем **safe state**-д үлдэх тохиолдолд хүсэлтийг зөвшөөрнө (§8.6.3).

- `bin/banker` — номын шаардлагын дагуух C программ: `./bin/banker 10 5 7 8`,
  Maximum файл, `RQ` / `RL` / `*` командууд, safety algorithm (§8.6.3.1),
  resource-request algorithm (§8.6.3.2).
- **Interactive UI** — Available, Max, Allocation-ийг засварлаж, хүсэлт оруулан safe state-ийг
  шалгана. Үр дүнг **Resource graph** (assignment / claim / request edge) болон safety
  algorithm-ийн алхамчилсан харагдацаар харуулна. Бүх тооцоог C программ (`bin/banker -j`) хийнэ.
- **Deadlock detection** (§8.7.2) — `WAIT` / `DETECT` командууд.

![Interactive UI](docs/images/bd2_overview.png)

## БД2-оор юу сайжирсан бэ

| № | Сайжруулалт | Нотолгоо |
|---|---|---|
| 1 | UI-ийн **Apply** atomic болсон: C программ аль нэг засварыг татгалзвал засвар бүхэлдээ буцна (`BEGIN`/`ROLLBACK`). Өмнө нь T0-ийн Allocation устаж, Total өөрчлөгддөг байсан | CLI тест 26, `test_atomic_batch_*` |
| 2 | `SAVE`/`RESET` нь `WAIT`-ийн Request матрицыг хадгалдаг болсон | CLI тест 27 |
| 3 | Deadlock detection-ий unit тест, **property тест** (20 000 төлөв brute force-той, 120 000 RQ/RL алхмын invariant) | `make test` |
| 4 | Гүйцэтгэлийн хэмжилт `make bench`, `make sanitize`, анхдагч compiler gcc | `make bench` |

| Засварын өмнө (БД1) | Засварын дараа (БД2) |
|---|---|
| ![before](docs/images/bd1_apply_bug_table.png) Total `10 4 7` — нэг B instance алга болсон | ![after](docs/images/bd2_apply_rollback_table.png) ROLLBACK, Total `10 5 7` хэвээр |

## Quick Start

Шаардлага: `gcc` эсвэл `clang` (C11), `make`, `python3` (≥ 3.7). Гадны сан хэрэггүй.
Linux, macOS эсвэл Windows-ийн WSL дээр ажиллана.

```sh
git clone https://github.com/Energyshifter8/V-1-13-Bankers-Algorithm.git
cd V-1-13-Bankers-Algorithm
git checkout v2.0-final # БД2-ын эцсийн хувилбар
make                    # bin/banker
make test               # unit + property + CLI + server тест
make ui                 # http://127.0.0.1:8000/ (браузер нээнэ)
```

### CLI — номын жишээ (§8.6.3.3)

```text
$ ./bin/banker -f tests/data/book_example_max.txt -a tests/data/book_example_alloc.txt 3 3 2
banker> RQ 1 1 0 2
Request GRANTED for T1: (1, 0, 2)
banker> RQ 4 3 3 0
Request DENIED for T4: (3, 3, 0) - resources are not available, customer must wait
banker> RQ 0 0 2 0
Request DENIED for T0: (0, 2, 0) - granting it would leave the system in an unsafe state
banker> SAFE
...
System is in a SAFE state. Safe sequence: <T1, T3, T4, T0, T2>
```

### CLI — номын Programming Project-ийн оролт

```text
$ ./bin/banker -f tests/data/book_project_max.txt 10 5 7 8
warning: T4 maximum of resource B (6) exceeds the system total (5); T4 can never finish
warning: the initial state is UNSAFE; every request will be denied (type SAFE for details)
banker> RQ 0 3 1 2 1
Request DENIED for T0: (3, 1, 2, 1) - granting it would leave the system in an unsafe state
```

`./bin/banker -f tests/data/book_project_max.txt 10 6 7 8` гэж B-г 6 болгоход хүсэлт зөвшөөрөгдөнө.

## Командууд

```text
banker [-j] [-f maximum_file] [-a allocation_file] r1 r2 ... rm

RQ c r1 .. rm     customer c requests resources      (номын команд)
RL c r1 .. rm     customer c releases resources      (номын команд)
*                 print available, maximum, allocation, need (номын команд)
SAFE              run the safety algorithm step by step
RESET             restore the initial state
NEW n m | AVAIL r.. | MAX c r.. | ALLOC c r.. | SAVE   edit the state
BEGIN | ROLLBACK  snapshot the state / restore it (UI: atomic Apply)
WAIT c r1 .. rm | DETECT   deadlock detection, Section 8.7.2
HELP | QUIT
```

## Repository бүтэц

| Зам | Агуулга |
|---|---|
| `src/core/` | C: `banker.c/.h` (алгоритм), `main.c` (CLI), `json.c/.h` (UI-д зориулсан JSON) |
| `src/ui/` | `server.py` (Python stdlib сервер), `static/` (HTML, CSS, JS – graph, stepper) |
| `tests/` | `unit_tests.c`, `property_tests.c`, `bench.c`, `run_cli_tests.sh` + `cases/` + `expected/`, `test_ui_server.py`, `data/` |
| `examples/` | UI-ийн сценари (номын жишээнүүд, өөрсдийн тестүүд) |
| `docs/` | [Final Report](docs/V-1-13_Final_Report.pdf), [Manual](docs/V-1-13_Manual.pdf), [Poster](docs/V-1-13_Poster.pdf), [БД1 тайлан](docs/V-1-13_BD1_Report.pdf), [ажлын төлөвлөгөө](docs/PLAN.md), зургууд |

## Тест

```text
$ make test
75 checks, 0 failed        # tests/unit_tests.c (13 бүлэг)
4573205 checks, 0 failed   # tests/property_tests.c (seed 2026)
27 passed, 0 failed        # tests/run_cli_tests.sh (tests/expected/*.out-тэй харьцуулна)
Ran 10 tests ... OK        # tests/test_ui_server.py
```

`make sanitize` (AddressSanitizer + UBSan) болон `make CC=clang test` дээр ч бүгд PASS.
Туршсан орчин: Arch Linux (gcc 16.2.1, Python 3.14), Ubuntu 24.04 (gcc 13.3.0, clang 18.1.3,
GNU Make 4.3, Python 3.13). Гадны dependency байхгүй.

```text
$ make bench               # safety algorithm, хамгийн муу тохиолдол
   n    m       checks    safety (us)     request (us)
  32   16          528          1.824            1.877
```

## Баримт бичиг

- [V-1-13_Poster.pdf](docs/V-1-13_Poster.pdf) — БД2 постер ([эх](docs/poster/poster.html))
- [V-1-13_Final_Report.pdf](docs/V-1-13_Final_Report.pdf) — БД2 эцсийн тайлан: шүүмж ба хариу, дахин туршилт ([эх](docs/FINAL_REPORT.md))
- [V-1-13_Manual.pdf](docs/V-1-13_Manual.pdf) — хэрэглэгчийн ба operational заавар, v2.0 ([эх](docs/MANUAL.md))
- [V-1-13_BD1_Report.pdf](docs/V-1-13_BD1_Report.pdf) — БД1 тайлан ([эх](docs/REPORT.md))
- PDF-ийг дахин үүсгэх: `make docs` (Chrome/Chromium ≥ 131 хэрэгтэй)

## Ашигласан сан ба эх сурвалж

- Гадны сан, framework ашиглаагүй: C стандарт сан + POSIX, Python 3 стандарт сан, браузерын стандарт API.
- Алгоритм, өгөгдлийн бүтэц, жишээ өгөгдөл: *Operating System Concepts*, 10th ed., §8.6.1–§8.6.3, §8.7.2 ба Бүлэг 8-ийн Programming Project.
