# Command-Based Basic Text Editor in C++

A console-based, command-driven text editor built in C++ for **Data Structures & Algorithms (CS-218)** at **NED University of Engineering & Technology**.

All core document representation and undo-history data structures are implemented from scratch—without using C++ STL containers (`std::list`, `std::vector`, `std::stack`)—to demonstrate manual memory management, pointer manipulation, and algorithmic efficiency.

📄 **Full Documentation:** [Read the Project Report (PDF)](./cep_report.pdf)

---

## Features

- **File Operations:** Create, open, save, save-as, and close plain-text files.
- **Line & Text Editing:** Insert or delete text at specific 1-based line and character positions, and insert or delete single or ranged lines.
- **Fast Search & Replace:** Pattern searching (`search`), nth-occurrence replacement (`replace`), and global replacement (`replaceAll`) powered by the **Boyer-Moore-Horspool** string matching algorithm.
- **Full Undo Support:** Reverse edits—including multi-line deletions and `replaceAll` batches—using a custom stack.
- **Case-Insensitive Commands:** Command names are parsed case-insensitively with strict format and boundary validation.

---

## Architecture & Custom Data Structures

| Component / Data Structure | Role in Project | Key Complexity |
|---|---|---|
| **`DoublyLinkedList`** | Stores the document (each node holds one line) | $\Theta(1)$ insert/delete at start or end; $\Theta(L)$ middle lookup |
| **`DynamicArray`** | Stores characters per line (`char*`, initial capacity 10, doubles on resize) | $\Theta(1)$ direct access; amortized $\Theta(1)$ end insertion |
| **`Stack` (`HistoryManager`)** | Singly linked LIFO stack storing `CommandData` records for `undo` | $\Theta(1)$ push, pop, and peek |
| **Boyer-Moore-Horspool** | Non-overlapping substring search & replace per line | Best $\Theta(L \cdot (m + c/m))$; Worst $\Theta(L \cdot c \cdot m)$ |

**Core Classes:** `TextEditor` (main loop & error handling), `CommandManager` (input parsing), `OperationManager` (command execution & boundary checks), and `HistoryManager` (undo history).

---

## Supported Commands

> Line and character positions start at `1`. Text arguments must be enclosed in double quotes (`"..."`).

| Command Format | Description |
|---|---|
| `create "filename"` | Creates and opens a new file |
| `open "filename"` | Opens an existing file |
| `save` | Saves the currently opened file |
| `saveAs "filename"` | Saves the current document under a new filename/path |
| `close` | Closes the currently opened file |
| `insert "text" <line> <pos>` | Inserts `"text"` at `<line>` starting at `<pos>` |
| `delete <line> <pos> <len>` | Deletes `<len>` characters starting at `<pos>` on `<line>` |
| `insertLine [line]` | Inserts an empty line before `<line>` (or at the end if omitted) |
| `deleteLine [start] [end]` | Deletes lines from `<start>` to `<end>` (deletes single line or last line if omitted) |
| `search "pattern"` | Finds and lists all non-overlapping occurrences (case-sensitive) |
| `replace "old" "new" <n>` | Replaces the `n`-th occurrence of `"old"` across the document |
| `replaceAll "old" "new"` | Replaces every occurrence of `"old"` with `"new"` |
| `undo` | Reverses the most recent editing operation |
| `exit` | Exits the text editor |

---

## Getting Started

### Prerequisites
- A C++ compiler (e.g., `g++`, `clang++`, or MSVC)

### Build & Run
```bash
# Clone the repository
git clone [https://github.com/](https://github.com/)<your-username>/<your-repo-name>.git
cd <your-repo-name>

# Compile (adjust filenames if your source files are in a subfolder)
g++ *.cpp -o text_editor

# Run
./text_editor        # Linux / macOS
text_editor.exe      # Windows
```

---

## Known Limitations

- Console-only interface (no GUI).
- Only one file can be open at a time.
- Restricted to standard ASCII characters (no UTF-8/Unicode).
- Search and replace are case-sensitive.
- Text strings cannot contain embedded double quotes (`"`).
- No auto-save; unsaved changes are lost if the program exits without running `save`.

---

## Authors

- **Muhammad Ebad Adam** (`CS-25083`)
- **Uzair Mehmood** (`CS-25093`)
- **Hammad-ul-Saboor** (`CS-25080`)

**Submitted to:** Professor Dr. Shahab Tahzeeb (Batch 2025, SE Fall)