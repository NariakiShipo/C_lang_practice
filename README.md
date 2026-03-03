# C Language Practice

## 中文說明

### 專案簡介
本專案用來整理 C 語言課程練習題，包含每題的程式碼與題目說明（含解題方向）。

### 環境需求
- macOS / Linux / Windows
- `clang`（或可相容的 C 編譯器）

### 專案結構
- `src/`：各題 C 程式碼
- `docs/`：各題題目說明與解題重點
- `build/`：編譯輸出（執行檔）

### 如何使用
1. 進入專案根目錄。
2. 編譯指定題目（以 `hw_3.c` 為例）：

```bash
mkdir -p build
clang src/hw_3.c -o build/hw_3
```

3. 執行程式：

```bash
./build/hw_3
```

4. 依題目格式輸入資料，查看輸出結果。

### 程式碼與解題索引

| 題號 / 程式 | 程式碼 | 題目說明與解題 |
|---|---|---|
| HW 1: 一元二次方程式 | [src/hw_1.c](src/hw_1.c) | [docs/hw_1.md](docs/hw_1.md) |
| HW 2: 棒球壘包 | [src/hw_2.c](src/hw_2.c) | [docs/hw_2.md](docs/hw_2.md) |
| HW 2 (AI 版本) | [src/hw_2_ai.c](src/hw_2_ai.c) | [docs/hw_2.md](docs/hw_2.md) |
| HW 3: 集合運算 | [src/hw_3.c](src/hw_3.c) | [docs/hw_3.md](docs/hw_3.md) |
| HW 4: BMI | [src/hw_4.c](src/hw_4.c) | [docs/hw_4.md](docs/hw_4.md) |
| 測試程式 | [src/test.c](src/test.c) | （目前無獨立題解文件） |

---

## English

### Overview
This repository stores C programming practice assignments, including source code and problem notes (with solution ideas).

### Requirements
- macOS / Linux / Windows
- `clang` (or another compatible C compiler)

### Project Structure
- `src/`: C source files for each assignment
- `docs/`: problem statements and solution notes
- `build/`: compiled outputs (executables)

### How to Use
1. Go to the project root directory.
2. Compile a target file (example: `hw_3.c`):

```bash
mkdir -p build
clang src/hw_3.c -o build/hw_3
```

3. Run the executable:

```bash
./build/hw_3
```

4. Enter input according to the problem format and check the output.

### Code and Solution Index

| Assignment / File | Source Code | Problem & Solution Notes |
|---|---|---|
| HW 1: Quadratic Equation | [src/hw_1.c](src/hw_1.c) | [docs/hw_1.md](docs/hw_1.md) |
| HW 2: Baseball Bases | [src/hw_2.c](src/hw_2.c) | [docs/hw_2.md](docs/hw_2.md) |
| HW 2 (AI Version) | [src/hw_2_ai.c](src/hw_2_ai.c) | [docs/hw_2.md](docs/hw_2.md) |
| HW 3: Set Operations | [src/hw_3.c](src/hw_3.c) | [docs/hw_3.md](docs/hw_3.md) |
| HW 4: BMI | [src/hw_4.c](src/hw_4.c) | [docs/hw_4.md](docs/hw_4.md) |
| Test Program | [src/test.c](src/test.c) | (No standalone solution note yet) |
