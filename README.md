# Bank Management System (C)

A console banking application written in C, built in my first semester of B.Tech CSE.

## Features

- **Account creation** with validated name, date of birth (including leap-year check), address and 10-digit mobile number
- **Unique 12-digit account numbers** generated automatically
- **PIN login** with 3 attempts; the account is temporarily blocked after 3 wrong tries
- **Transactions:** check balance, deposit and withdraw (multiples of 100/500, minimum balance of 500)
- **PIN reset**, protected by verifying the old PIN and its own lockout
- **Input validation** on every prompt, showing exactly which characters were invalid
- **File storage**, so account data persists between runs

## Project structure

| File | Purpose |
| --- | --- |
| `main.c` | Menus and user interaction |
| `acc.c` | Account logic, validation and file load/save |
| `acc.h` | Shared declarations |

The program creates its data files (`names.txt`, `balance.txt`, etc.) automatically on first run.

## How to run

```bash
gcc main.c acc.c -o bank
./bank
```

On Windows, run `bank.exe` after compiling with GCC (MinGW).
