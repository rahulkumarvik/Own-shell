# MyShell

A simple custom shell written in C++.

## Features

- Reads user commands from the terminal
- Supports built-in `cd`
- Supports built-in `exit`
- Runs external commands using `fork()` and `execvp()`

## Build

```bash
make myshell
```

## Run

```bash
./myshell
```

## Example

```bash
@rahulshell> pwd
@rahulshell> ls -l
@rahulshell> cd ..
@rahulshell> exit
```
