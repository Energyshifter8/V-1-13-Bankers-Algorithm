<div class="cover">
<div class="uni">ШИНЖЛЭХ УХААН, ТЕХНОЛОГИЙН ИХ СУРГУУЛЬ<br>МЭДЭЭЛЭЛ, ХОЛБООНЫ ТЕХНОЛОГИЙН СУРГУУЛЬ</div>
<img class="logo" src="images/must_logo.png" alt="">
<div class="title">Бие даалт 2. Эцсийн тайлан</div>
<div class="course">F.CSM302 Үйлдлийн систем</div>
<div class="term">2026-2027 оны хичээлийн жилийн намар</div>
<div class="topic"><b>Сэдэв:</b> V-1-13 Banker's Algorithm (Deadlocks) • Final</div>
<div class="prepared">Бэлтгэсэн: /................................../ /B241910014/ Б.Намуунаа</div>
<div class="members">Багийн гишүүд:<br>/B241910044/ Б.Тэмүүлэн<br>/B232270148/ А.Бат-Эрдэнэ<br>/B222270050/ Ё.Болормаа<br>/B242270026/ Н.Лууболд</div>
<div class="checked">Шалгасан: /....................................../ Г. Ганбат /F.CS10/</div>
<div class="city">Улаанбаатар хот<br>2026 он</div>
</div>

[[TOC]]

<div class="doc-title">F.CSM302 Үйлдлийн систем: Бие даалт 2. Эцсийн тайлан</div>
<p class="meta"><b>Хуваарилалтын код:</b> V-1-13 <b>Төсөл:</b> Banker's Algorithm (Operating System Concepts 2018, Бүлэг 8, Deadlocks) <b>UI дүрслэл:</b> Resource graph <b>Гишүүд:</b> B241910014 Б.Намуунаа; B241910044 Б.Тэмүүлэн; B232270148 А.Бат-Эрдэнэ; B222270050 Ё.Болормаа; B242270026 Н.Лууболд<br><b>GitHub final release:</b> https://github.com/Energyshifter8/V-1-13-Bankers-Algorithm/releases/tag/v2.0-final</p>

# Хураангуй

**Эцсийн шийдэл.** Сурах бичгийн 8-р бүлгийн Banker's Algorithm Programming Project-ийг C
хэл дээр хэрэгжүүлсэн программ (`bin/banker`). Үүнд `available`, `maximum`, `allocation`,
`need` бүтэц, safety algorithm (§8.6.3.1), resource-request algorithm (§8.6.3.2), номын
`RQ`/`RL`/`*` командууд, deadlock detection (§8.7.2, `WAIT`/`DETECT`) багтана. Interactive
UI нь яг тэр C программыг (`bin/banker -j`) ажиллуулж, хариуг нь Resource graph болон
safety algorithm-ийн алхамчилсан харагдацаар үзүүлнэ.

**Гол сайжруулалт (БД1 → БД2).** Хугацаандаа албан ёсны review ирээгүй тул баг кодоо
дотооддоо review хийж, 11 асуудал илрүүлэн ангилсан. Үүнээс 7-г бүрэн, 1-ийг хэсэгчлэн
шийдэж, 3-т техникийн үндэслэл бичсэн (§4).

1. **Major алдаа засагдсан.** UI-ийн *Хадгалах (Apply)* дунд нь C программ нэг командыг
   татгалзвал өмнөх командууд хэрэгжсэн хэвээр үлддэг байсан. Үүнээс болж thread-ийн
   Allocation устаж, нөөцийн нийт тоо (Total) өөрчлөгддөг байв. Одоо засвар бүхэлдээ
   хэрэгжих эсвэл огт хэрэгжихгүй (`BEGIN`/`ROLLBACK`).
2. `SAVE`/`RESET` хийхэд deadlock detection-ий Request матриц устахаа больсон.
3. Туршилтыг өргөтгөсөн: deadlock detection-ий unit тест, санамсаргүй **property тест**
   (20 000 төлөвийг brute force-той харьцуулах, 120 000 RQ/RL алхмын invariant),
   **гүйцэтгэлийн хэмжилт** (`make bench`), `make sanitize`.
4. Build, баримт бичиг, README, release tag-ийг хооронд нь нийцүүлсэн.

**Үр дүн.** `make test` нийт 4.57 сая шалгалт ажиллуулж бүгд PASS гарна. Үүнд 75 unit
шалгалт, 2 property тест, CLI-ийн 27 тохиолдол, серверийн 10 тест багтана. AddressSanitizer +
UBSan болон clang 18 build дээр ч алдаа гараагүй. Номын §8.6.3.3 жишээний бүх үр дүн
хэвээр давтагдана (safe дараалал `<T1, T3, T4, T0, T2>`). Хамгийн их хэмжээ болох n = 32,
m = 16 үед safety algorithm хамгийн муу тохиолдолд 1.8 µs-д ажиллана.

# 1. Төслийн тойм

**Номын шаардлага.** Programming Project нь n харилцагч, m нөөцийн төрөлтэй банкирыг
шаарддаг. Available-ийг командын мөрөөр (`./a.out 10 5 7 8`), Maximum-ийг файлаас уншина.
`RQ c r1..rm` хүсэлтийг зөвхөн систем safe төлөвт үлдэх үед олгоно. `RL c r1..rm`
командаар нөөц чөлөөлж, `*` командаар бүтцүүдийг хэвлэнэ. Номын прототип
`int request_resources(int, int[])` (0/−1), `void release_resources(int, int[])`.

**БД1-ийн үр дүн.** Дээрх бүх шаардлагыг хэрэгжүүлсэн. Нэмэлтээр `SAFE` (алхамчилсан
гаралт), Allocation файл (`-a`), засварлах командууд (`NEW`, `AVAIL`, `MAX`, `ALLOC`,
`SAVE`, `RESET`), JSON горим (`-j`), Resource graph бүхий вэб UI хийсэн. Мөн 93 автомат
тест бичсэн.

**БД1-ийн дараа, БД2-оос өмнө.** БД1 тайланд "хамрахгүй" гэж тэмдэглэсэн deadlock detection
(§8.7.2)-ийг `feature/deadlock-detection` branch дээр хэрэгжүүлж (`bank_detect_deadlock()`,
`WAIT`/`DETECT`, CLI тест 24, 25), Pull Request #1-ээр `main`-д нэгтгэсэн.

| Үзүүлэлт | БД1 | БД2 (Final) |
|---|---|---|
| Алгоритм | Safety, resource-request | + Deadlock detection (§8.7.2) |
| CLI командууд | RQ, RL, *, SAFE, RESET, NEW, AVAIL, MAX, ALLOC, SAVE | + WAIT, DETECT, BEGIN, ROLLBACK |
| Unit шалгалт | 62 (11 бүлэг) | 75 (13 бүлэг) |
| Property тест | — | 2 (4 573 205 шалгалт) |
| CLI тохиолдол | 23 | 27 |
| Серверийн тест | 8 | 10 |
| Гүйцэтгэлийн хэмжилт | — | `make bench` |
| UI Apply | Хэсэгчлэн хэрэгжиж болох | Бүхэлдээ эсвэл огт үгүй (atomic) |

# 2. Эцсийн архитектур

Бүрэлдэхүүн БД1-ийнхтэй ижил: **C core** (`banker.c/.h`) → **CLI/JSON** (`main.c`,
`json.c`) → **Python stdlib сервер** (`server.py`) → **вэб UI** (`static/`). UI алгоритмыг
JavaScript дээр дахин бичдэггүй. Safe эсэх, deadlock байгаа эсэхийг үргэлж C программ шийднэ.

![Зураг 1. Системийн бүрэлдэхүүн ба өгөгдлийн урсгал (бүтэц БД1-ээс өөрчлөгдөөгүй)](images/architecture.svg)

**Өөрчлөгдсөн компонент.**

| Компонент | Файл | Өөрчлөлт |
|---|---|---|
| Core | `src/core/banker.c/.h` | `bank_detect_deadlock()` (§8.7.2), PR #1 |
| CLI | `src/core/main.c` | `WAIT`, `DETECT` (PR #1). БД2: `BEGIN`/`ROLLBACK` checkpoint, `SAVE` нь Request матрицыг хадгална, HELP-ийн засвар |
| Сервер | `src/ui/server.py` | БД2: `POST /api/batch` нь `atomic: true` үед `BEGIN` → командууд → (алдаа гарвал) `ROLLBACK`. Batch бүхэлдээ нэг lock дотор ажиллана |
| Web UI | `static/js/api.js`, `app.js`, `index.html` | БД2: Apply ба сценари ачаалалт atomic batch ашиглана. Алдаа гарвал "ROLLBACK хийгдлээ" гэж мэдэгдэнэ |
| Тест | `tests/unit_tests.c`, `property_tests.c`, `bench.c`, `cases/26–27`, `test_ui_server.py` | БД2: шинэ тестүүд (§5) |
| Build | `Makefile` | БД2: анхдагч compiler gcc, `make test`-д property тест, `make bench`, `make sanitize` |

**Atomic batch-ийн урсгал.** UI-ийн Apply нь засварласан мөр бүрийг `ALLOC i 0..0`,
`MAX i ...`, `ALLOC i ...` гэсэн командууд болгож, төгсгөлд нь `SAVE` нэмж илгээдэг.

```
UI  ──POST /api/batch {commands, atomic:true}──▶ server.py (lock)
                                                  │ BEGIN            → C: checkpoint = bank, waiting
                                                  │ ALLOC 0 0 0 0    → ok
                                                  │ MAX 0 1 1 1      → ok
                                                  │ ALLOC 0 2 2 2    → error (allocation > maximum)
                                                  │ ROLLBACK         → C: bank = checkpoint
UI  ◀──[ok, ok, error, ROLLBACK:ok] ─────────────┘  UI сүүлийн (ROLLBACK) төлөвийг зурна
```

# 3. Туршилт ба дүрслэл

**Тохиргоо (юуг өөрчилж турших вэ).**

| Өөрчлөх зүйл | Хаана |
|---|---|
| n, m | `NEW n m`, UI-ийн n/m талбар |
| Available, Max, Allocation | Командын мөр, `-f`/`-a` файл, `AVAIL`/`MAX`/`ALLOC`, UI-ийн засварлагч (Apply) |
| Хүсэлт, чөлөөлөлт | `RQ`/`RL`, UI-ийн Request/Release самбар |
| Хүлээж буй хүсэлт (detection) | `WAIT c r1..rm`, дараа нь `DETECT` (UI-ийн командын консол) |
| Бэлэн сценари | `examples/*.txt` (UI-ийн "Сценари") |

**Ажиглалтын урсгал (юуг ажиглах вэ).**

1. Хүсэлт оруулахад самбарт ногоон/шар/улаан тайлбар гарч, граф дээр цэнхэр request
   сум, assignment (R→T) ба claim (T→R, тасархай) ирмэгүүд зурагдана (Зураг 2).
2. Safety algorithm-ийн самбарт ⏮ ◀ ▶ ⏭ товчоор Work, Finish, safe sequence-ийг алхам
   бүрээр харна (Зураг 3).
3. Unsafe шалтгаанаар татгалзсан хүсэлтийн "туршилтын төлөв" дээр яагаад бүх thread
   гацаж байгааг харна (Зураг 4).
4. Буруу засвар Apply хийхэд C программ татгалзаж, засвар бүхэлдээ буцна. Хүснэгт ба
   Total өөрчлөгдөхгүй (Зураг 6, 8).
5. `WAIT` болон `DETECT` командуудаар deadlock-д орсон thread-үүдийг олно (Зураг 9).

![Зураг 2. БД2 хувилбарын ерөнхий харагдац: T1 (1,0,2) зөвшөөрөгдсөний дараа граф, safe sequence, төлөвийн хүснэгт](images/bd2_overview.png)

![Зураг 3. Safety algorithm-ийн алхамчилсан харагдац: бүх Finish = true, safe sequence <T1, T3, T4, T0, T2>](images/bd2_stepper.png)

![Зураг 4. T0 (0,2,0) хүсэлтийн туршилтын төлөв: Work = (2,1,0) үед ямар ч thread дуусч чадахгүй](images/bd2_unsafe_trial.png)

# 4. Reviewer Comments and Responses

**Эх сурвалж.** Тайлан бэлтгэх хугацаанд V-1-13 багт албан ёсны Review PDF болон MS Teams
дээрх техникийн comment ирээгүй. Хүснэгтийг хоосон орхихгүйн тулд баг бүх кодоо (C core,
CLI, сервер, UI, тест, баримт бичиг) дотооддоо review хийж, илэрсэн асуудлыг удирдамжийн
дагуу ангилсан. Хүснэгтийн "Эх" баганад асуудал хаанаас илэрснийг бичив. "Дотоод
review" гэдэг нь багийн code review, "БД1 §9" гэдэг нь БД1 тайлангийн "Хязгаарлалт" хэсэг.
Албан ёсны шүүмж хожим ирвэл энэ хүснэгтэд нэмж, release-ийг шинэчилнэ.

| № | Шүүмж (эх) | Priority | Шийдвэр | Өөрчлөлт ба нотолгоо |
|---|---|---|---|---|
| 1 | UI-ийн Apply дунд нь C программ нэг командыг татгалзвал өмнөх командууд хэрэгжсэн хэвээр үлддэг. "T0: Max 1 1 1, Allocation 2 2 2" гэж засахад T0-ийн Allocation (0,1,0) устаж, B-ийн Total 5-аас 4 болсон (дотоод review, БД1 §9 сүүлийн мөр) | Major | Зөвшөөрсөн | `BEGIN`/`ROLLBACK` команд, atomic batch. Commit: *cli: add BEGIN and ROLLBACK…*, *server: atomic batch…*, *ui: Apply and scenario loading use the atomic batch*. Тест: CLI 26, `test_atomic_batch_rolls_back_on_error`, `test_atomic_batch_keeps_valid_edits`. Зураг 5–8 |
| 2 | Core-ийн `bank_detect_deadlock()` зөвхөн CLI-ийн гаралтаар шалгагддаг, unit тестгүй (дотоод review) | Major | Зөвшөөрсөн | §8.7.2 жишээ, захын тохиолдлын unit тест (2 бүлэг, 13 шалгалт). Commit: *tests: unit test for deadlock detection, textbook 8.7.2 example*, *tests: unit tests for deadlock detection edge cases* |
| 3 | `SAVE` нь Request матрицыг (`WAIT`) хадгалдаггүй, `RESET` түүнийг устгадаг. Иймээс SAVE → RESET хийсний дараа `DETECT` өөр хариу өгдөг (дотоод review) | Minor | Зөвшөөрсөн | `SAVE`/`RESET` нь Request матрицыг хадгалж сэргээнэ. Тест: CLI 27. Өмнө нь `No deadlock`, одоо `DEADLOCKED: T1 T2 T3 T4` |
| 4 | Зөв ажиллагааг зөвхөн номын хэдэн жишээгээр нотолсон (дотоод review, удирдамжийн "Туршилт: edge case, давталт") | Suggestion | Зөвшөөрсөн | `tests/property_tests.c`: 20 000 санамсаргүй төлөв дээр safety-г brute force-той харьцуулна. 300×400 RQ/RL алхамд invariant шалгана. Seed-тэй тул gcc, clang дээр ижил үр дүн гарна. `make test`-д орсон |
| 5 | Гүйцэтгэлийн хэмжилт байхгүй, O(m×n²)-ийг зөвхөн онолоор бичсэн (удирдамжийн "гүйцэтгэлийн хэмжилт") | Suggestion | Зөвшөөрсөн | `tests/bench.c`, `make bench` (§6.3) |
| 6 | `CC ?= gcc` нь make-ийн анхдагч `CC=cc`-г дардаггүй. Иймээс тайланд "gcc" гэсэн ч бодит build `cc`-ээр хийгддэг (дотоод review) | Minor | Зөвшөөрсөн | Makefile: `ifeq ($(origin CC),default)`. `make sanitize` target. Commit: *build: default to gcc…*, *build: add make sanitize…* |
| 7 | Баримт бичгийн зөрүү: README/Manual-д CLI тест 23 гэсэн атлаа repo-д 25 байсан. README-д гишүүдийн нэр байхгүй, UI-ийн гарчиг "БД1", HELP-д "ALLOC c r1 ..rm" гэсэн алдаа, release tag байхгүй (дотоод review) | Minor | Зөвшөөрсөн | README, Manual v2.0, Final Report-ийн тоо, команд, нэрийг нэгтгэсэн. `v2.0-final` tag ба GitHub release |
| 8 | n > 10 үед граф дээрх ирмэгүүд давхцаж уншихад хэцүү (БД1 §9) | Minor | Хэсэгчлэн | БД1-д хийсэн Allocation/Need/Тоо шүүлтүүр, hover хэвээр. Бүрэн layout-ын шийдэл (жишээ нь бүлэглэх, matrix view) нь UI-г дахин бичихийг шаардах тул БД2-ын хүрээнд хийгээгүй. Хязгаарлалт хэсэгт үлдээсэн (§7) |
| 9 | Windows дээр MinGW/MSVC-ээр шууд build хийгдэхгүй (БД1 §9) | Minor | Зөвшөөрөөгүй | JSON горим POSIX-ийн `open_memstream`-ийг ашигладаг. WSL дээр бүрэн ажилладаг тул Manual-д WSL-ийг заасан. Windows дээр туршилт хийх орчин байхгүй тул шалгаагүй код нэмэхгүй байхаар шийдсэн |
| 10 | Олон browser tab нэг C процессыг хуваалцдаг (БД1 §9) | Minor | Зөвшөөрөөгүй | Локал, нэг хэрэглэгчийн сургалтын хэрэгсэл. Tab бүрт тусдаа процесс өгвөл session удирдлага нэмэгдэнэ. БД2-оор batch бүхэлдээ нэг lock дотор ажилладаг болсон тул хоёр tab-ийн командууд batch-ийн дунд холилдохгүй |
| 11 | Deadlock detection-ий үр дүнг Resource graph дээр дүрслэх (дотоод review) | Suggestion | Зөвшөөрөөгүй (хүрээ) | Номын төсөл нь Banker's algorithm (avoidance). Detection нь нэмэлт боломж бөгөөд UI-ийн командын консолд `WAIT`/`DETECT`-ийн алхамчилсан гаралт харагдана (Зураг 9). Граф дээрх дүрслэлийг цаашдын ажилд үлдээсэн |

**№1-ийн нотолгоо: засварын өмнө ба дараа.** Хоёр хувилбарыг ижил үйлдлээр, бодит UI дээр
(headless Chrome) ажиллуулж screenshot авсан. Үйлдэл нь §8.6.3.3 жишээ ачаалаад T0-ийн Max-ийг
(1,1,1), Allocation-ийг (2,2,2) болгож Apply дарах.

<div style="display:flex;gap:6mm;break-inside:avoid;margin:6pt 0 10pt"><figure style="flex:1;margin:0"><img src="images/bd1_apply_bug_editor.png" style="max-height:95mm" alt=""><figcaption>Зураг 5. Засварын өмнө (БД1 код): алдаа гарсан ч T0-ийн Max (1,1,1), Allocation (0,0,0) хэвээр үлдсэн</figcaption></figure><figure style="flex:1;margin:0"><img src="images/bd2_apply_rollback.png" style="max-height:95mm" alt=""><figcaption>Зураг 6. Засварын дараа (БД2): засвар бүхэлдээ буцаж (ROLLBACK), T0 = Max (7,5,3), Allocation (0,1,0)</figcaption></figure></div>

<div style="display:flex;gap:6mm;break-inside:avoid;margin:6pt 0 10pt"><figure style="flex:1;margin:0"><img src="images/bd1_apply_bug_table.png" alt=""><figcaption>Зураг 7. Засварын өмнөх төлөвийн хүснэгт: Total = (10, 4, 7). Нэг B instance "алга болсон"</figcaption></figure><figure style="flex:1;margin:0"><img src="images/bd2_apply_rollback_table.png" alt=""><figcaption>Зураг 8. Засварын дараах төлөвийн хүснэгт: Total = (10, 5, 7) хэвээр</figcaption></figure></div>

Серверийн API-аар мөн адил шалгасан (`/api/batch`, ижил командууд):

```
БД1: ALLOC 0 0 0 0=ok, MAX 0 1 1 1=ok, ALLOC 0 2 2 2=error
     T0 max [1,1,1] alloc [0,0,0] total [10,4,7]
БД2: ALLOC 0 0 0 0=ok, MAX 0 1 1 1=ok, ALLOC 0 2 2 2=error, ROLLBACK=ok
     T0 max [7,5,3] alloc [0,1,0] total [10,5,7]
```

# 5. Дахин туршилт

**Орчин.** Ubuntu 24.04.5 LTS (x86_64, Linux 6.18), gcc 13.3.0 (`-std=c11 -Wall -Wextra
-pedantic`, анхааруулгагүй), clang 18.1.3 (анхааруулгагүй), GNU Make 4.3, Python 3.13.18,
Google Chrome 158 (screenshot, PDF). БД1-ийн туршилтыг Arch Linux, gcc 16.2.1 дээр хийсэн.
Repository-г GitHub-аас шинээр clone хийгээд `make && make test`-ээр нөхөн ажиллуулж
шалгасан.

**Өмнөх/дараах үр дүн.**

| Тест | Засварын өмнө (БД1 + PR #1) | Засварын дараа (БД2) | Дүгнэлт |
|---|---|---|---|
| UI Apply: T0 Max 1 1 1, Alloc 2 2 2 | T0 Alloc (0,0,0), Total (10,4,7) | ROLLBACK, T0 Alloc (0,1,0), Total (10,5,7) | Засагдсан (№1) |
| CLI 26: BEGIN … ROLLBACK | `unknown command 'ROLLBACK'` | Төлөв сэргэж, SAFE `<T1,T3,T4,T0,T2>` | Шинэ боломж (№1) |
| CLI 27: WAIT → SAVE → WAIT → RESET → DETECT | `No deadlock` (Request устсан) | `DEADLOCKED: T1 T2 T3 T4` | Засагдсан (№3) |
| Unit тест | 62 шалгалт, 0 алдаа | 75 шалгалт, 0 алдаа | +13 (№2) |
| Property тест (seed 2026) | — | 4 573 205 шалгалт, 0 алдаа | Шинэ (№4) |
| CLI тест | 25 PASS | 27 PASS | +2 (№1, №3) |
| Серверийн тест | 8 OK | 10 OK | +2 (№1) |
| ASan + UBSan (`make sanitize`) | Алдаагүй | Алдаагүй | Regression байхгүй |
| clang 18 build + тест | — | Анхааруулгагүй, бүгд PASS | Нэмэлт шалгалт |

**Regression.** БД1-ийн 23 CLI тохиолдол болон PR #1-ийн 24, 25-р тохиолдол хүлээгдсэн
гаралттайгаа (`tests/expected/*.out`) яг таарч байна. Хүлээгдсэн гаралт ганцхан 07-р
тест дээр өөрчлөгдсөн. Учир нь HELP текстэд `BEGIN`, `ROLLBACK` мөр нэмэгдэж, "ALLOC c r1
..rm" алдаа засагдсан. Номын бүх үр дүн (§6.1) өөрчлөгдөөгүй.

**Property тестийн дэлгэрэнгүй.** Санамсаргүй тоог xorshift64 үүсгэгчээр seed-тэй гаргадаг
тул ижил seed ижил өгөгдөл өгнө. Тест бичих явцад нэг алдаа илэрсэн:
`random_state(&b, rnd(), rnd(), rnd())` дуудлагад C стандарт аргументын тооцоолох дарааллыг
тодорхойлдоггүй. Иймээс gcc 4 451 799, clang 4 573 205 гэж өөр тооны шалгалт гаргаж
байсан. `rnd()`-г тусдаа мөрөнд гаргаснаар хоёр compiler ижил 4 573 205 шалгалт өгдөг
болсон. Нэмэлт seed (1, 7, 42, 1000, 99999) бүгд 0 алдаатай.

```
$ ./bin/property_tests
property tests, seed 2026
[PASS] safety == brute force on 20000 random states (13773 safe, 6227 unsafe)
[PASS] invariants over 300 runs x 400 steps (48282 granted, 31832 denied, 39886 released)
4573205 checks, 0 failed
```

Шалгасан invariant-ууд: зөвшөөрөгдсөн хүсэлт бүрийн дараа төлөв safe хэвээр байна;
татгалзсан хүсэлт төлөвийг өөрчлөхгүй; `Available + ΣAllocation = Total` тогтмол;
`Need = Max − Allocation`; сөрөг утга гарахгүй; `bank_is_safe()`-ийн буцаасан дараалал
бодитоор safe sequence байна.

# 6. Эцсийн үр дүн

## 6.1 Номын жишээнүүд (CLI-ийн бодит гаралт)

| Тохиолдол | Хүлээгдсэн | Бодит (БД2) |
|---|---|---|
| §8.6.3.3 эхний төлөв | Safe | SAFE `<T1, T3, T4, T0, T2>` (номд `<T1, T3, T4, T2, T0>`, хоёулаа зөв) |
| `RQ 1 1 0 2` | Зөвшөөрнө, Available (2,3,0) | GRANTED, Available (2,3,0) |
| `RQ 4 3 3 0` | Нөөц хүрэлцэхгүй | DENIED — resources are not available |
| `RQ 0 0 2 0` | Unsafe | DENIED — unsafe. Туршилтын төлөв Work (2,1,0), бүх thread гацна |
| §8.6.1, `RQ 2 1` | Unsafe | DENIED — unsafe |
| Project оролт `10 5 7 8` | — | Эхнээсээ UNSAFE (T4: Max B 6 > нийт 5), анхааруулга |
| `10 6 7 8`, `RQ 0 3 1 2 1` | — | GRANTED |
| §8.7.2 detection | Deadlock байхгүй → T2 C хүсвэл T1–T4 deadlock | `No deadlock` → `DEADLOCKED: T1 T2 T3 T4` |

```
$ make test
75 checks, 0 failed          # tests/unit_tests.c (13 бүлэг)
4573205 checks, 0 failed     # tests/property_tests.c (2 тест)
27 passed, 0 failed          # tests/run_cli_tests.sh
Ran 10 tests ... OK          # tests/test_ui_server.py
```

## 6.2 Screenshot

![Зураг 9. UI-ийн командын консол: §8.7.2 жишээн дээр WAIT, DETECT. T1, T2, T3, T4 deadlock](images/bd2_detect_console.png)

![Зураг 10. Командын түүх: Apply-ийн дунд алдаа гарч ROLLBACK автоматаар хийгдсэн](images/bd2_rollback_history.png)

## 6.3 Гүйцэтгэл (`make bench`)

Хамгийн муу тохиолдолд thread-үүд урвуу дарааллаар (T(n−1), T(n−2), …) л дуусч чадна. Тэгвэл
бүтэн давталт бүр нэг л thread-ийг дуусгах тул нийт n(n+1)/2 удаа `Need ≤ Work` харьцуулалт
(тус бүр m утга) хийгдэнэ. Хугацааг дуудлага бүрээр дундажласан (≥ 0.2 с давтан хэмжсэн, `-O2`).

| n | m | `Need ≤ Work` шалгалт | Safety (µs) | Request + release (µs) |
|---|---|---|---|---|
| 5 | 3 | 15 | 0.075 | 0.081 |
| 8 | 4 | 36 | 0.138 | 0.155 |
| 16 | 4 | 136 | 0.446 | 0.471 |
| 16 | 16 | 136 | 0.652 | 0.718 |
| 32 | 4 | 528 | 1.557 | 1.398 |
| 32 | 16 | 528 | 1.824 | 1.877 |

Шалгалтын тоо n²-тэй пропорциональ өснө (n = 16 → 32 үед 136 → 528, ≈3.9 дахин). Хугацаа
ч 2.8–3.5 дахин өсдөг нь O(m×n²) үнэлгээтэй нийцнэ. m-ийн нөлөө бага байгаа нь
`vec_leq()` эхний таарахгүй утга дээр зогсдогтой холбоотой. Программын хязгаар (n ≤ 32,
m ≤ 16) дотор хүсэлт бүр 2 µs-ээс бага хугацаанд шийдэгдэнэ.

# 7. Хязгаарлалт

- **Дэмжих орчин.** Linux (туршсан: Arch Linux gcc 16.2.1; Ubuntu 24.04 gcc 13.3, clang 18).
  macOS дээр POSIX кодтой тул ажиллах ёстой ч туршаагүй. Windows дээр зөвхөн WSL-ээр
  ажиллана (№9).
- Номын 10-р хэвлэлийн төсөл нь нэг урсгалтай интерактив программ шаарддаг. Иймээс
  харилцагчдыг тусдаа thread болгон mutex-ээр хамгаалаагүй.
- n > 10 үед граф дээрх ирмэгүүд давхцана. Шүүлтүүр ба hover-оор хэсэгчлэн шийдсэн (№8).
- Deadlock detection нь зөвхөн консолд текстээр харагдана, граф дээр дүрслэгдэхгүй (№11).
  Мөн deadlock-оос сэргээх (§8.8) хэсгийг хэрэгжүүлээгүй.
- UI сервер нь локал, нэг хэрэглэгчид зориулагдсан. Бүх tab нэг C процессыг хуваалцана (№10).
- `BEGIN` нь нэг л checkpoint хадгална (давхар transaction байхгүй). UI-ийн batch-д энэ
  хангалттай.
- Командын мөрийн урт 1022 тэмдэгт, n ≤ 32, m ≤ 16, утга ≤ 1 000 000.

# 8. Дүгнэлт

**Эцсийн үнэ цэнэ.** Программ нь номын Banker's Algorithm төслийн бүх шаардлагыг (бүтэц,
safety, resource-request, `RQ`/`RL`/`*`) хангаж, deadlock detection-оор өргөтгөгдсөн. UI нь
C программын гаргасан шийдвэрийг Resource graph болон алхамчилсан safety algorithm-аар
шууд харуулна. БД2-оор хэрэглэгчийн өгөгдлийг алдагдуулдаг Major алдааг засаж, туршилтын
нотолгоог хэдэн жишээнээс сая гаруй санамсаргүй шалгалт хүртэл өргөтгөсөн.

**Суралцсан зүйл.**

- Алгоритм зөв ч "засвар бүхэлдээ хэрэгжих эсвэл огт хэрэгжихгүй" гэсэн шаардлага
  алдагдвал өгөгдөл эвдэрдэг. `Available + ΣAllocation = Total` invariant-ийг хянах нь
  ийм алдааг шууд илрүүлсэн. Энэ нь үйлдлийн системийн transaction/rollback санаатай ижил.
- Номын жишээнүүд алгоритмын зөвийг бүрэн баталдаггүй. Brute force-той харьцуулсан
  санамсаргүй тест нь хамаагүй өргөн хүрээг хамардаг.
- C хэлний тодорхойгүй зан төлөв (unspecified evaluation order) тестийн давтагдах чанарт
  ч нөлөөлдөг. Иймээс хоёр өөр compiler дээр ажиллуулах нь ашигтай.
- Албан ёсны шүүмж ирээгүй үед ч өөрийн кодыг удирдамжийн шалгуураар (зөв ажиллагаа,
  туршилт, дүрслэл, ашиглалт, баримт) системтэй review хийх нь бодит алдаа илрүүлдэг.

# GitHub final release

| Талбар | Утга |
|---|---|
| Repository | https://github.com/Energyshifter8/V-1-13-Bankers-Algorithm |
| Release tag | `v2.0-final` (энэ тайлантай ижил commit) |
| Release-ийн хавсралт | `V-1-13_Poster.pdf`, `V-1-13_Final_Report.pdf`, `V-1-13_Manual.pdf` |
| Нөхөн ажиллуулах | `git clone … && cd V-1-13-Bankers-Algorithm && git checkout v2.0-final && make && make test && make ui` |

БД2-ын 28 commit (`git log --oneline 0a9ad37..v2.0-final`). Засвар бүрийг жижиг, тус
бүрдээ build болон тест амжилттай давдаг commit болгон хуваасан:

| № | Commit | Шүүмж |
|---|---|---|
| 1 | `cli: fix the ALLOC line of HELP ("r1 ..rm" -> "r1 .. rm")` | №7 |
| 2 | `cli: SAVE stores the WAIT request matrix and RESET restores it` | №3 |
| 3 | `tests: CLI case 27, RESET keeps the saved WAIT requests` | №3 |
| 4 | `cli: add BEGIN and ROLLBACK (state checkpoint)` | №1 |
| 5 | `tests: CLI case 26, BEGIN/ROLLBACK and the failed-Apply scenario` | №1 |
| 6 | `server: atomic batch (BEGIN ... ROLLBACK) under one lock` | №1, №10 |
| 7 | `ui: Apply and scenario loading use the atomic batch` | №1 |
| 8 | `tests: server tests for atomic batch rollback and valid edits` | №1 |
| 9 | `tests: unit test for deadlock detection, textbook 8.7.2 example` | №2 |
| 10 | `tests: unit tests for deadlock detection edge cases` | №2 |
| 11 | `tests: randomized property tests (safety vs brute force, invariants)` | №4 |
| 12 | `build: run property tests in make test` | №4 |
| 13 | `tests: fix unspecified argument evaluation order in property tests` | №4 (§5) |
| 14 | `tests: benchmark of the safety and request algorithms` | №5 |
| 15 | `build: add make bench` | №5 |
| 16 | `build: default to gcc instead of make's built-in cc` | №6 |
| 17 | `build: add make sanitize (ASan + UBSan)` | №6 |
| 18 | `ui: header shows BD2 (Final) and sections 8.6-8.7` | №7 |
| 19 | `docs: md2pdf prints an .html input as it is` | №7 |
| 20 | `docs: BD2 screenshots from the running UI (before/after Apply fix)` | №1, №7 |
| 21 | `docs: BD2 final report` | §4–§6 |
| 22 | `docs: manual v2.0` | №7 |
| 23 | `docs: one-page poster with QR code to the v2.0-final release` | Постер |
| 24 | `docs: README for v2.0-final` | №7 |
| 25 | `docs: md2pdf prints page numbers in the footer (not on the cover)` | №7 |
| 26 | `docs: md2pdf clickable table of contents with page numbers and PDF bookmarks` | №7 |
| 27 | `docs: table of contents in the final report` | №7 |
| 28 | `docs: table of contents in the manual` | №7 |

# Ашигласан материал

1. A. Silberschatz, P. B. Galvin, G. Gagne. *Operating System Concepts*, 10th ed. Wiley, 2018.
   Бүлэг 8 (Deadlocks): §8.3.2, §8.6.1–§8.6.3, §8.7.2; Programming Project "Banker's Algorithm".
2. F.CSM302 Үйлдлийн систем, "Бие даалт 2" удирдамж; "Бие даалт 1" удирдамж.
3. V-1-13 багийн БД1 тайлан (`docs/V-1-13_BD1_Report.pdf`) ба гарын авлага.
4. ISO/IEC 9899:2011 (C11), §6.5.2.2 (function calls: аргументын тооцоолох дараалал). IEEE Std 1003.1-2008 (POSIX).
5. Python 3 баримт бичиг: `http.server`, `subprocess`, `unittest`. MDN Web Docs: SVG, ES modules, Fetch API.
