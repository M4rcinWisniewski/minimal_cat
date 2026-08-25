## my_cat

A minimal implementation of the standard Unix `cat` utility written in C using low-level POSIX system calls.

---

## How It Works

Instead of relying on high-level I/O abstractions (like `fopen` or `printf`), this implementation interacts directly with the Linux kernel via system calls:

* **File Descriptors (`open`)**: Opens the target file in read-only mode (`O_RDONLY`), receiving an integer handle that references an entry in the kernel's File Descriptor Table.
* **Buffer Management (`read`)**: Uses a fixed 4096-byte stack buffer to pull raw bytes in chunks from the disk into user-space memory.
* **Direct Output (`write`)**: Pushes the exact number of bytes returned by `read()` directly to Standard Output (`fd 1` / `STDOUT_FILENO`).
* **Error Handling (`perror`)**: Inspects return codes (`-1` on failure) and maps `errno` to human-readable error messages.

---

## Key Learnings & Pitfalls

* **`size_t` vs `ssize_t`**: Return values of system calls that can fail (`-1`) must use signed integer types (`ssize_t`) to prevent underflow.
* **C Operator Precedence**: Assignments inside `while` loop conditions must be explicitly wrapped in parentheses—`while ((bytes_read = read(...)) > 0)`—because comparison operators (`>`) take precedence over assignment (`=`).
* **`argv` Indexing**: `argv[0]` references the binary itself, while `argv[1]` accesses the first user-supplied argument.

---

## Build and Run

```bash
# Compile with all warnings enabled
gcc -Wall -Wextra -g my_cat.c -o my_cat

# Run on any file
./my_cat my_cat.c my_cat

A minimal implementation of the standard Unix `cat` utility written in C using low-level POSIX system calls.

---

## How It Works

Instead of relying on high-level I/O abstractions (like `fopen` or `printf`), this implementation interacts directly with the Linux kernel via system calls:

* **File Descriptors (`open`)**: Opens the target file in read-only mode (`O_RDONLY`), receiving an integer handle that references an entry in the kernel's File Descriptor Table.
* **Buffer Management (`read`)**: Uses a fixed 4096-byte stack buffer to pull raw bytes in chunks from the disk into user-space memory.
* **Direct Output (`write`)**: Pushes the exact number of bytes returned by `read()` directly to Standard Output (`fd 1` / `STDOUT_FILENO`).
* **Error Handling (`perror`)**: Inspects return codes (`-1` on failure) and maps `errno` to human-readable error messages.

---

## Key Learnings & Pitfalls

* **`size_t` vs `ssize_t`**: Return values of system calls that can fail (`-1`) must use signed integer types (`ssize_t`) to prevent underflow.
* **C Operator Precedence**: Assignments inside `while` loop conditions must be explicitly wrapped in parentheses—`while ((bytes_read = read(...)) > 0)`—because comparison operators (`>`) take precedence over assignment (`=`).
* **`argv` Indexing**: `argv[0]` references the binary itself, while `argv[1]` accesses the first user-supplied argument.

---

## Build and Run

```bash
# Compile with all warnings enabled
gcc -Wall -Wextra -g my_cat.c -o my_cat

# Run on any file
./my_cat file_name
