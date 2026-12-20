<div align="center">

# 🧮 Expression Calculator

### Type it in **Infix**, **Postfix** or **Prefix**.<br>See all three notations, the answer, and the expression tree — instantly.

<br>

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-5%20%7C%206-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-qmake-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![Theme](https://img.shields.io/badge/UI-dark%20theme-111318?style=for-the-badge)

[Features](#-features) ·
[Examples](#-examples) ·
[How it works](#-how-it-works) ·
[Use cases](#-use-cases) ·
[History file](#-history-file) ·
[Build](#%EF%B8%8F-build--run)

<br>

<!-- 📸 Add a screenshot of the running app here, then delete this comment:
<img src="docs/screenshot.png" alt="Expression Calculator" width="900">
-->

</div>

---

## 📖 About

**Expression Calculator** is a desktop app that helps you *see* how expressions work. Enter an expression in any of the three notations and the app converts it to the other two, evaluates it, and draws the **binary expression tree** behind it.

It was built for a **Data Structures** course, so the core pieces are written from scratch: a **linked-list stack** (`LLStack<T>`) and a **binary expression tree** (`ExprTree`). The calculation logic has no Qt dependency; Qt is only used for the GUI.

## ✨ Features

| | |
|---|---|
| 🔀 **Three input modes** | Write the expression as Infix, Postfix or Prefix |
| 🔁 **Instant conversion** | See the same expression in all three notations at once |
| 🌳 **Live expression tree** | Drawn automatically and scaled to fit the window |
| 🎨 **Colour-coded nodes** | Numbers, `+ −`, `× ÷` and `^` each have their own colour |
| 🛡️ **Clear error messages** | Division by zero, mismatched parentheses, missing operands and more |
| 🕘 **Clickable history** | Click an old calculation to run it again |
| 💾 **Binary history file** | Saved while the app runs, **wiped when it closes** |
| ⌨️ **Keyboard and keypad** | Type directly or use the on-screen keypad (`Enter` calculates) |
| 🌙 **Modern dark UI** | Built with Qt Widgets |

**Tree colour legend**

| Node | Colour |
|---|---|
| Numbers | light grey-blue |
| `+` `-` | blue |
| `*` `/` | amber |
| `^` | green |

## 🚀 Examples

| Mode | You type | Result |
|---|---|---|
| Infix | `3 + 56 * (2 - 1)` | **59** |
| Infix | `2 ^ 3 ^ 2` | **512** — `^` is right-associative |
| Infix | `(7 - 3) * -2.5` | **-10** — unary minus works |
| Postfix | `3 4 2 1 - * +` | **7** |
| Prefix | `+ 3 * 4 - 2 1` | **7** |

For `3 + 56 * (2 - 1)` the app shows:

```text
Result   59
Infix    3 + (56 * (2 - 1))
Postfix  3 56 2 1 - * +
Prefix   + 3 * 56 - 2 1
```

…and draws this tree:

```mermaid
graph TD
    P["+"] --> N3["3"]
    P --> M["*"]
    M --> N56["56"]
    M --> S["-"]
    S --> N2["2"]
    S --> N1["1"]
```

### Input rules

- Operators: `+  -  *  /  ^`, and parentheses `( )` (**Infix mode only**).
- Numbers can be decimals or negative (`3.5`, `-2.5`).
- Each number can have **at most 2 digits before the decimal point** (`56` ✅, `100` ❌).
- In **Postfix** and **Prefix** mode, separate every token with a **space**.

## 🧠 How it works

Everything is converted to **postfix** first, because postfix is the easiest form to evaluate and to build a tree from.

```mermaid
flowchart LR
    A[User input] --> B{Mode}
    B -->|Infix| C["Shunting-yard<br/>(stack)"]
    B -->|Prefix| D["Right-to-left scan<br/>(stack)"]
    B -->|Postfix| E[Tokens as typed]
    C --> F[Postfix tokens]
    D --> F
    E --> F
    F --> G["Build expression tree<br/>(stack of nodes)"]
    F --> I["Evaluate<br/>(stack)"]
    G --> H["Traversals<br/>preorder → prefix<br/>postorder → postfix<br/>toInfix → infix"]
    H --> J[Show results + draw tree]
    I --> J
```

| Step | Technique |
|---|---|
| Infix → Postfix | **Shunting-yard** with precedence (`^` > `* /` > `+ -`) and associativity |
| Prefix → Postfix | Scan **right to left** with a stack of postfix sub-expressions |
| Build the tree | Postfix tokens and a stack of node pointers (`LLStack<TreeNode*>`) |
| Prefix / Postfix output | **Preorder** / **Postorder** traversal of the tree |
| Infix output | Recursive traversal, adding parentheses |
| Evaluate | Postfix evaluation with a stack |
| Draw the tree | **In-order** traversal gives every node its own x-position, so nodes never overlap |

### Data structures written from scratch

- **`LLStack<T>`** — a class template: a stack built on a **singly linked list** (`push`, `pop`, `top`, `size`, `empty`, `clear`, `display`).
- **`ExprTree`** — a **binary expression tree** where leaves are numbers and inner nodes are operators. It has a deep-copy constructor and `operator=`, a destructor, the three traversals, `height()` and `evaluate()`.

## 👩‍🎓 Use cases

<table>
<tr>
<td width="33%" valign="top">

**🎓 In the lab**

A first-year student converted `3 + 56 * (2 - 1)` by hand and wants to check it. They type it in Infix mode and compare the postfix, prefix and tree with their paper, then fix any difference right away.

</td>
<td width="33%" valign="top">

**👩‍🏫 In a tutorial**

A teaching assistant projects the app instead of drawing a tree on the board for every example. The class sees all three notations and the tree at once, so more examples fit in the session.

</td>
<td width="33%" valign="top">

**🏠 At home**

The night before the midterm, a student practises Prefix and Postfix expressions, tries invalid inputs like `10 / 0`, and learns from the clear error messages.

</td>
</tr>
</table>

## 💾 History file

While the app runs, each successful calculation is appended to a **binary file**:

| File | Purpose |
|---|---|
| `history.bin` | The real history (binary). Loaded when the app starts. |
| `history.txt` | A readable copy you can open in Notepad. |

> [!NOTE]
> **When the app closes, both files are deleted and the history list is cleared.**
> If the app crashes, the files stay on disk and the history is restored the next time it opens.

The files are created in the project folder (the build passes its path as `HISTORY_DIR`; if that is missing, the per-user app-data folder is used). They are listed in `.gitignore`, so they never get committed. The `sample_history/` folder only contains example files.

<details>
<summary><b>🔍 Binary format</b></summary>

<br>

All numbers are little-endian.

```text
header : 4 bytes magic "EXHF" | uint8 version (1)
record : uint8 mode (0 Infix, 1 Postfix, 2 Prefix)
         uint32 textLen   | text bytes
         uint32 resultLen | result bytes
         ... records repeat until the end of the file
```

A wrong magic number or version is ignored, and a damaged or half-written last record is skipped safely.

To inspect the file on Windows (PowerShell): `Format-Hex history.bin`

</details>

## 🛠️ Build & run

**Requirements:** a C++17 compiler and **Qt 5 or Qt 6** (Widgets module).

<details open>
<summary><b>Option 1 — Qt Creator (easiest)</b></summary>

1. Open `ExprCalculator/CMakeLists.txt` (or `ExprCalculator.pro`) in Qt Creator.
2. Choose a kit and press **Run** ▶.

</details>

<details>
<summary><b>Option 2 — CMake</b></summary>

```bash
git clone https://github.com/<your-username>/<your-repo>.git
cd <your-repo>/ExprCalculator
cmake -S . -B build
cmake --build build
./build/ExprCalculator          # Windows: build\ExprCalculator.exe
```

</details>

<details>
<summary><b>Option 3 — qmake</b></summary>

```bash
cd ExprCalculator
qmake ExprCalculator.pro
make                            # or mingw32-make / nmake on Windows
```

</details>

## 📁 Project structure

```text
ExprCalculator/
├── main.cpp               # app entry point
├── MainWindow.h/.cpp      # Qt GUI: keypad, modes, history list, tree drawing
├── Calculator.h/.cpp      # tokenizers, conversions, evaluation (no Qt)
├── ExprTree.h/.cpp        # binary expression tree
├── LLStack.h              # linked-list stack (class template)
├── HistoryFile.h/.cpp     # binary history file handler (no Qt)
├── resources.qrc          # embedded font and images
├── fonts/  images/
├── CMakeLists.txt
└── ExprCalculator.pro
sample_history/            # example history.bin / history.txt
```

## 🧯 Error handling

| Input | Message |
|---|---|
| `10 / 0` | `Division by zero` |
| `100 + 1` | `Number '100' is too big (max 2 digits, e.g. 56)` |
| `(1 + 2` | `Mismatched parentheses` |
| `3 +` | `Expression is empty or incomplete` |
| `3 $ 4` | `Invalid character '$'` |

## 🗺️ Roadmap

- [ ] More operators (`%`) and functions such as `sqrt`
- [ ] Export the expression tree as an image
- [ ] Light theme toggle
- [ ] Unit tests for `Calculator` and `HistoryFile`


Made with ❤️ and C++ · Data Structures project

</div>
