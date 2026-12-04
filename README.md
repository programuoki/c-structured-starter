# Struktūrinis programavimas (C)

Tavo kurso repozitorija. Visos užduotys aprašytos kurso svetainėje:
https://programuoki.lt/mokymasis/c-structured/pradzia

## Kaip pradėti

1. CLion pradžios lange: **Clone Repository** → šios repozitorijos adresas → **Clone**.
2. CMake profilis: **Debug (CLion, MinGW)**.
3. Pamokų programas rašai aplanke `praktika/NN`, namų darbus – `nd/NN`.
   Sukūręs naują aplanką: **File → Reload CMake Project**.
4. Testai: viršuje pasirink **All CTest** ir ▶.
5. Kiekviena užduotis – vienas commit. Po push GitHub skiltyje **Actions**
   surenka kodą su AddressSanitizer ir paleidžia testus.

## Kas kur

| Kelias | Kas tai |
|---|---|
| `CMakeLists.txt` | kurso surinkimas: C17 ir griežtos vėliavėlės (keisti nereikia) |
| `CMakePresets.json` | profiliai Debug, Release ir CI (Linux, ASan + UBSan) |
| `include/input.h`, `src/input.c` | saugus įvedimas: `read_int`, `read_double`, `read_line` |
| `praktika/` | pamokų programos |
| `nd/NN/` | namų darbai su testais (`nd/NN/tests/`) |
| `kontrolinis/N/` | kontrolinių pasiruošimo užduotys su testais (taškų neskaičiuoja) |
| `tests/` | `input.h` testai |
| `cmake/` | testų pagalbinės funkcijos |
| `.github/workflows/ci.yml` | testai ir taškai po kiekvieno push |
| `.clang-format` | kodo stilius: CLion **Code → Reformat Code** (Ctrl+Alt+L) |

---

# Structured Programming (C)

Your course repository. All tasks are described on the course site:
https://programuoki.lt/mokymasis/c-structured/pradzia

## Getting started

1. On CLion's welcome screen: **Clone Repository** → this repository's address → **Clone**.
2. CMake profile: **Debug (CLion, MinGW)**.
3. Lesson programs go in `praktika/NN`, homework in `nd/NN`.
   After creating a new folder: **File → Reload CMake Project**.
4. Tests: pick **All CTest** at the top and click ▶.
5. Every task is one commit. After a push, GitHub's **Actions** tab builds the
   code with AddressSanitizer and runs the tests.

## What is where

| Path | What it is |
|---|---|
| `CMakeLists.txt` | the course build: C17 and strict flags (no need to change it) |
| `CMakePresets.json` | Debug, Release and CI profiles (Linux, ASan + UBSan) |
| `include/input.h`, `src/input.c` | safe input: `read_int`, `read_double`, `read_line` |
| `praktika/` | lesson programs |
| `nd/NN/` | homework with tests (`nd/NN/tests/`) |
| `kontrolinis/N/` | practice-test tasks with tests (no points) |
| `tests/` | tests of `input.h` |
| `cmake/` | test helpers |
| `.github/workflows/ci.yml` | tests and points after every push |
| `.clang-format` | code style: CLion **Code → Reformat Code** (Ctrl+Alt+L) |
