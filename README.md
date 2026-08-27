<div align="center">

# 🏙️ Skyscraper Solver

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=24&pause=1000&center=true&vCenter=true&width=700&lines=Skyscraper+Puzzle+Solver;Backtracking+in+C;Recursion+%7C+Constraints+%7C+Logic;Choose.+Validate.+Backtrack.+Solve." alt="Typing SVG" />

<br>

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Makefile](https://img.shields.io/badge/Makefile-427819?style=for-the-badge&logo=gnu&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Git](https://img.shields.io/badge/Git-F05032?style=for-the-badge&logo=git&logoColor=white)

<br>

**A 4×4 Skyscraper Puzzle solver written in C using recursive backtracking.**

</div>

---

## 📖 About

**Skyscraper Solver** is a command-line program written in C that solves a **4×4 Skyscraper Puzzle**.

The objective is to place buildings with heights from `1` to `4` inside a grid while respecting a set of constraints.

Each row must contain:

```text
1 2 3 4
```

without repetition.

The same rule applies to every column.

In addition, **16 visibility clues** surrounding the board determine how many skyscrapers must be visible when looking at the grid from each direction.

The solver uses a recursive **backtracking algorithm** to explore possible configurations until a board satisfying all constraints is found.

---

## 🏙️ How the Puzzle Works

Each number represents the height of a skyscraper.

A taller skyscraper blocks the view of shorter skyscrapers located behind it.

Consider:

```text
2 1 4 3
```

Looking from the **left**:

```text
2  → visible
1  → hidden behind 2
4  → visible
3  → hidden behind 4
```

Therefore:

```text
Visible from left = 2
```

Now consider:

```text
1 2 3 4
```

Looking from the left:

```text
1 → 2 → 3 → 4
```

Every building is taller than the previous one:

```text
Visible from left = 4
```

Looking at the same sequence from the right:

```text
4 ← 3 ← 2 ← 1
```

The building with height `4` blocks everything behind it:

```text
Visible from right = 1
```

---

## 🧩 Board Rules

A valid 4×4 board uses building heights:

```text
1 2 3 4
```

Each height must appear **exactly once in every row and every column**.

For example:

```text
1 2 3 4
2 3 4 1
3 4 1 2
4 1 2 3
```

Every row contains `1–4` without repetition.

Every column also contains `1–4` without repetition.

The visibility clues determine whether this particular arrangement is a valid solution for the given puzzle.

---

## 🧭 Input Format

The program receives **16 visibility clues** as a single command-line argument.

The clues are provided in this order:

```text
1–4     → columns viewed from TOP
5–8     → columns viewed from BOTTOM
9–12    → rows viewed from LEFT
13–16   → rows viewed from RIGHT
```

Internally, the program stores them inside:

```c
tips[16]
```

with the following organization:

```text
tips[0]  tips[1]  tips[2]  tips[3]     → TOP

tips[4]  tips[5]  tips[6]  tips[7]     → BOTTOM

tips[8]  tips[9]  tips[10] tips[11]    → LEFT

tips[12] tips[13] tips[14] tips[15]    → RIGHT
```

### Visual representation

```text
                         TOP
                    0   1   2   3
                    ↓   ↓   ↓   ↓

               8 → [ ][ ][ ][ ] ← 12
               9 → [ ][ ][ ][ ] ← 13
        LEFT  10 → [ ][ ][ ][ ] ← 14  RIGHT
              11 → [ ][ ][ ][ ] ← 15

                    ↑   ↑   ↑   ↑
                    4   5   6   7
                       BOTTOM
```

Therefore, the complete input order is:

```text
TOP → BOTTOM → LEFT → RIGHT
```

---

## ▶️ Example

Compile the project:

```bash
make
```

Then run:

```bash
./skyscraper "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

The input is interpreted as:

```text
TOP     = 4 3 2 1
BOTTOM  = 1 2 2 2
LEFT    = 4 3 2 1
RIGHT   = 1 2 2 2
```

The solver finds:

```text
1 2 3 4
2 3 4 1
3 4 1 2
4 1 2 3
```

---

## 🧠 How the Solver Works

The program does not know the correct board beforehand.

Instead, it builds a possible solution one cell at a time.

For each empty position, the solver attempts to place a value between:

```text
1 2 3 4
```

Before accepting a value, it verifies that the same value does not already exist in the corresponding:

```text
row
```

or:

```text
column
```

If the placement is valid, the algorithm continues recursively to the next empty position.

```text
               Find empty cell
                      │
                      ▼
                  Try value
                      │
                      ▼
           Valid row and column?
                 ┌────┴────┐
                 │         │
                NO        YES
                 │         │
                 ▼         ▼
            Next value   Place value
                           │
                           ▼
                       Recurse
                           │
                    ┌──────┴──────┐
                    │             │
                 Success        Failure
                    │             │
                    ▼             ▼
                  Done        Undo choice
                                  │
                                  ▼
                             Next value
```

---

## 🔄 Backtracking

The central algorithm used by the project is **backtracking**.

Backtracking is useful when a problem contains multiple possible decisions and the correct sequence of decisions is not known beforehand.

Instead of immediately generating a final answer, the algorithm:

1. makes a possible choice;
2. checks whether that choice is valid;
3. continues from that state;
4. returns if the path leads to a dead end;
5. tries another possibility.

The essential part of the solver is:

```c
matrix[row][column] = value;

if (ft_decision(matrix, tips))
	return (1);

matrix[row][column] = 0;
```

First, the solver makes a choice:

```c
matrix[row][column] = value;
```

Then it recursively attempts to solve the remaining board:

```c
ft_decision(matrix, tips)
```

If that path cannot produce a valid solution, the previous decision is undone:

```c
matrix[row][column] = 0;
```

The solver can then try the next possible value.

Conceptually:

```text
Choose
   ↓
Validate
   ↓
Recurse
   ↓
Dead end?
   ↓
Backtrack
   ↓
Undo
   ↓
Try again
```

The ability to **undo a decision and explore another path** is what defines the backtracking process.

---

## 👁️ Visibility Algorithm

Visibility is calculated by keeping track of the tallest skyscraper encountered so far.

Consider:

```text
2 1 4 3
```

Initially:

```text
bigger = 0
visible = 0
```

The first building has height `2`:

```text
2 > 0
```

So:

```text
bigger = 2
visible = 1
```

The next building has height `1`:

```text
1 > 2 ? No
```

It is hidden.

Next:

```text
4 > 2
```

So:

```text
bigger = 4
visible = 2
```

Finally:

```text
3 > 4 ? No
```

The final result is:

```text
visible = 2
```

The same principle is applied in reverse to calculate visibility from the opposite direction.

---

## 🔍 Solution Validation

While building the board, the solver prevents duplicate values from appearing in rows or columns.

When all 16 cells have been filled, the completed board is checked against the visibility clues.

The clue array is divided into four groups:

```text
tips[0..3]    → TOP
tips[4..7]    → BOTTOM
tips[8..11]   → LEFT
tips[12..15]  → RIGHT
```

A board is accepted only when **all 16 clues match**.

If even one clue fails, the current solution is rejected and the backtracking algorithm continues searching.

---

## 📥 Input Validation

The parser expects exactly:

```text
16 values
```

Each value must be a single digit between:

```text
1 and 4
```

and the values must be separated by single spaces.

### Valid input

```text
"4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

### Invalid inputs

Too few values:

```text
"1 2 3"
```

Value below the accepted range:

```text
"0 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

Value above the accepted range:

```text
"5 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

Invalid character:

```text
"a 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

Invalid input produces:

```text
Error
```

The program also prints:

```text
Error
```

when the clues have a valid format but do not produce a solvable puzzle.

---

## 📂 Project Structure

```text
skyscraper-solver/
│
├── board.c
├── check.c
├── main.c
├── parser.c
├── skyscraper.h
├── solver.c
├── visibility.c
│
├── Makefile
├── .gitignore
└── README.md
```

### Source Files

| File | Responsibility |
|:---|:---|
| `main.c` | Controls the main execution flow |
| `parser.c` | Parses and validates the 16 visibility clues |
| `board.c` | Initializes and prints the 4×4 matrix |
| `solver.c` | Implements placement validation and recursive backtracking |
| `check.c` | Validates the completed matrix against the visibility clues |
| `visibility.c` | Calculates visible skyscrapers from different directions |
| `skyscraper.h` | Contains shared function prototypes and declarations |

---

# ⚙️ Makefile

The project includes a **Makefile** to automate the compilation process.

Without a Makefile, the project could be compiled manually with:

```bash
cc -Wall -Wextra -Werror -o skyscraper \
main.c board.c check.c parser.c solver.c visibility.c
```

This works, but manually listing every source file becomes inconvenient as projects grow.

With the Makefile, compilation becomes:

```bash
make
```

---

## 🔨 How the Makefile Works

The Makefile defines the name of the final executable:

```makefile
NAME = skyscraper
```

It defines the compiler:

```makefile
CC = cc
```

and the compiler flags:

```makefile
CFLAGS = -Wall -Wextra -Werror
```

The source files are also listed:

```makefile
SRCS = main.c \
       board.c \
       check.c \
       parser.c \
       solver.c \
       visibility.c
```

From these source files, the Makefile creates corresponding **object files**:

```text
main.c        → main.o
board.c       → board.o
check.c       → check.o
parser.c      → parser.o
solver.c      → solver.o
visibility.c  → visibility.o
```

These `.o` files contain compiled versions of the individual source files.

They are then linked together:

```text
main.o
board.o
check.o
parser.o
solver.o
visibility.o
      │
      ▼
    LINK
      │
      ▼
 skyscraper
```

The result is the executable:

```text
skyscraper
```

---

## ⚡ Why Use Object Files?

Object files allow `make` to avoid recompiling source files that have not changed.

For example, suppose the entire project has already been compiled and only:

```text
solver.c
```

is modified.

Instead of recompiling every `.c` file, `make` can rebuild:

```text
solver.c
   ↓
solver.o
```

and then link the object files again to generate the updated executable.

This becomes increasingly useful as projects grow.

---

## 🧹 Makefile Commands

### Compile

```bash
make
```

Builds the required object files and creates:

```text
skyscraper
```

### Clean object files

```bash
make clean
```

Removes:

```text
*.o
```

but keeps the executable.

### Full clean

```bash
make fclean
```

Removes the object files and:

```text
skyscraper
```

### Rebuild

```bash
make re
```

Performs a complete clean followed by a new compilation.

Conceptually:

```text
make re

   │
   ▼
fclean
   │
   ▼
remove .o files
   │
   ▼
remove executable
   │
   ▼
compile everything again
```

---

## 🛠️ Compilation Flags

The project uses:

```text
-Wall -Wextra -Werror
```

### `-Wall`

Enables a broad set of compiler warnings.

### `-Wextra`

Enables additional warnings.

### `-Werror`

Treats every compiler warning as an error.

Therefore, the project must compile cleanly before an executable is generated.

---

## 🚀 Installation & Usage

### 1. Clone the repository

```bash
git clone <repository-url>
```

### 2. Enter the project directory

```bash
cd skyscraper-solver
```

### 3. Compile

```bash
make
```

### 4. Run

```bash
./skyscraper "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

### 5. Remove generated files

```bash
make fclean
```

---

## 🧪 Tests

### Valid puzzle

```bash
./skyscraper "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

Expected output:

```text
1 2 3 4
2 3 4 1
3 4 1 2
4 1 2 3
```

### Another valid puzzle

```bash
./skyscraper "2 2 1 3 2 2 3 1 2 2 1 3 2 2 3 1"
```

One valid solution is:

```text
3 1 4 2
1 4 2 3
4 2 3 1
2 3 1 4
```

### Impossible puzzle

```bash
./skyscraper "1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1"
```

Output:

```text
Error
```

### Invalid input

```bash
./skyscraper "1 2 3"
```

Output:

```text
Error
```

---

## 💡 Concepts Practiced

This project combines several fundamental programming concepts:

- C programming
- Algorithms
- Backtracking
- Recursion
- Constraint satisfaction
- Search algorithms
- Matrix manipulation
- Input parsing
- Input validation
- Row and column validation
- State exploration
- State rollback
- Modular programming
- Header files
- Compilation
- Object files
- Makefiles
- Debugging

---

## 🎓 Project Origin

This solver originated from **Rush01**, a collaborative programming challenge completed during the **42 Porto Piscine**.

The core solver implementation reflects the code developed during that experience.

The project was later preserved as an independent **Skyscraper Solver** repository and expanded with:

- improved source-code documentation;
- clearer technical explanations;
- build automation using a Makefile;
- documented test cases;
- detailed explanation of the backtracking algorithm.

The original solving logic was preserved.

---

## 📚 What I Learned

One of the most important concepts explored in this project was understanding how a program can solve a problem without knowing the correct path beforehand.

The solver does not immediately know which building belongs in each position.

Instead, it systematically explores possibilities:

```text
Try
 ↓
Validate
 ↓
Continue
 ↓
Dead end
 ↓
Backtrack
 ↓
Try another path
```

This project helped reinforce the relationship between **recursion, constraints and state exploration**.

It also demonstrates an important principle in algorithm design:

> A wrong decision does not necessarily end the search — it can be undone.

That is the fundamental idea behind **backtracking**.

---

<div align="center">

### `Choose → Validate → Recurse → Backtrack → Solve`

<br>

**C • Backtracking • Recursion • Algorithms • Problem Solving**

<br><br>

🏙️ **One clue at a time. One solution at the end.**

</div>