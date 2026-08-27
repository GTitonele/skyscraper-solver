<div align="center">

# 🏙️ 42 Skyscraper Solver

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=24&pause=1000&center=true&vCenter=true&width=650&lines=Skyscraper+Puzzle+Solver;Backtracking+in+C;Constraints+%7C+Recursion+%7C+Logic;Built+during+42+Porto+Piscine" alt="Typing SVG" />

<br>

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge\&logo=c\&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge\&logo=linux\&logoColor=black)
![Git](https://img.shields.io/badge/Git-F05032?style=for-the-badge\&logo=git\&logoColor=white)
![42](https://img.shields.io/badge/42-Porto-000000?style=for-the-badge)

<br>

**A 4×4 Skyscraper Puzzle solver written in C**

</div>

---

## 🧠 About the Project

This project is a solver for the **Skyscraper Puzzle**, developed during the **42 Porto Piscine — Rush01**.

The objective is to fill a **4×4 grid** with building heights from `1` to `4` while respecting two types of constraints:

* each row must contain each height exactly once;
* each column must contain each height exactly once;
* visibility clues around the grid determine how many buildings can be seen from each direction.

The solver uses a **backtracking algorithm** to explore possible values and discard invalid configurations until a valid solution is found.

---

## 🏙️ How the Puzzle Works

Each number represents the height of a building.

A taller building hides smaller buildings behind it.

For example:

```text
1 3 2 4
```

Viewed from the left:

```text
1 → visible
3 → visible
2 → hidden by 3
4 → visible
```

So the visibility count is:

```text
3
```

Viewed from the right:

```text
4
```

is taller than every building behind it, so the visibility count is:

```text
1
```

---

## 🧩 Puzzle Structure

The grid is surrounded by **16 visibility clues**:

```text
              TOP
          4  3  2  1
          ↓  ↓  ↓  ↓

LEFT →   [ ][ ][ ][ ]   ← RIGHT
LEFT →   [ ][ ][ ][ ]   ← RIGHT
LEFT →   [ ][ ][ ][ ]   ← RIGHT
LEFT →   [ ][ ][ ][ ]   ← RIGHT

          ↑  ↑  ↑  ↑
          1  2  2  2
            BOTTOM
```

The input is provided as a single command-line argument containing the 16 clues.

---

## ▶️ Example

### Input

```bash
./rush-01 "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

### Output

```text
1 2 3 4
2 3 4 1
3 4 1 2
4 1 2 3
```

---

## 🔄 Backtracking Algorithm

The core of the solver is based on backtracking.

The algorithm works by:

```text
Find an empty position
        ↓
Try value 1
        ↓
Check row and column constraints
        ↓
Valid?
 ┌──────┴──────┐
 │             │
No            Yes
 │             │
Try next       Place value
value          │
               ↓
          Solve next cell
               │
        ┌──────┴──────┐
        │             │
     Success        Failure
        │             │
        ▼             ▼
     Finish      Remove value
                      │
                      ▼
                 Try next value
```

In simplified form:

```c
matrix[row][column] = value;

if (ft_decision(matrix, tips))
	return (1);

matrix[row][column] = 0;
```

The assignment:

```c
matrix[row][column] = 0;
```

is the **backtracking step**.

If the current choice does not lead to a valid solution, the solver removes it and tries another value.

---

## 🧱 Constraints

Before placing a number, the solver verifies that the value is not already present in:

```text
same row
same column
```

For a 4×4 grid, each row and column must therefore contain:

```text
1 2 3 4
```

in some valid order.

Once the grid is complete, the solver checks the visibility clues from all four directions.

---

## 👁️ Visibility Checking

The visibility logic counts how many buildings can be seen from a given direction.

A building is visible only if it is taller than every building encountered before it.

Example:

```text
2 1 4 3
```

From the left:

```text
2 → visible
1 → hidden
4 → visible
3 → hidden
```

Result:

```text
2 visible buildings
```

---

## 📂 Project Structure

```text
42-skyscraper-solver/
│
├── board.c
├── check.c
├── main.c
├── parser.c
├── rush01.h
├── solver.c
├── visibility.c
│
├── .gitignore
└── README.md
```

### File Responsibilities

| File           | Responsibility                               |
| :------------- | :------------------------------------------- |
| `main.c`       | Program entry point and execution flow       |
| `parser.c`     | Validates and parses the 16 input clues      |
| `board.c`      | Initializes and prints the 4×4 board         |
| `solver.c`     | Backtracking algorithm and placement logic   |
| `check.c`      | Validates rows, columns and clue constraints |
| `visibility.c` | Calculates visible buildings                 |
| `rush01.h`     | Function prototypes and shared declarations  |

---

## ⚙️ Compilation

The project is compiled using:

```bash
cc -Wall -Wextra -Werror -o rush-01 *.c
```

Then run with:

```bash
./rush-01 "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
```

---

## ❌ Error Handling

The program expects exactly one argument containing:

```text
16 numbers
```

Each value must be between:

```text
1 and 4
```

Invalid input results in:

```text
Error
```

Examples of invalid input include:

```text
missing values
extra values
values outside 1–4
invalid separators
incorrect argument count
unsolvable puzzle
```

---

## 🛠️ Allowed Functions

The original 42 project allowed only:

```text
write
malloc
free
```

This constraint encourages solving the problem using fundamental C concepts and custom logic.

---

## 🧪 Validation

The solver was tested against:

```text
official subject example
multiple valid 4×4 puzzles
invalid inputs
unsolvable clue combinations
edge cases
```

The implementation was also compiled using:

```text
-Wall
-Wextra
-Werror
```

to ensure strict compilation.

---

## 🧠 Concepts Practiced

This project combines several important programming concepts:

* Backtracking
* Recursion
* Constraint solving
* Matrix manipulation
* Input parsing
* Validation
* Algorithms
* Search trees
* State rollback
* Modular C programming
* Header files
* Defensive programming

---

## 📈 What I Learned

This project was an important introduction to **constraint-based problem solving**.

Instead of trying to directly calculate the final board, the solver explores possible states and progressively eliminates invalid paths.

The most important idea was understanding that failure is part of the algorithm:

```text
Choose
  ↓
Test
  ↓
Fail
  ↓
Undo
  ↓
Try again
```

This is the essence of **backtracking**.

---

## 🎓 42 Porto Piscine

This project was originally developed as **Rush01** during the **42 Porto Piscine**.

The original project structure and implementation were preserved before further documentation and repository improvements were added.

---

<div align="center">

### `Choose → Validate → Recurse → Backtrack → Solve`

<br>

**42 Porto • C • Backtracking • Algorithms • Problem Solving**

</div>
