# C++ Boilerplate for Learning

This project provides a minimal setup for compiling and running multiple C++ files, where each file has its own `main` function.

## Structure

- `src/`: Contains the C++ source files.
- `Makefile`: Defines how to build and run the programs.
- `build/`: The directory where compiled executables are stored (created automatically).

## Prerequisites

You need to have a C++ compiler like `g++` or `clang++` and `make` installed.

## How to Use

### Build All Programs

To compile all the `.cpp` files in the `src` directory, run:

```sh
make all
```
or simply:
```sh
make
```

This will create an executable for each source file in the `build/` directory.

### Run a Specific Program

To run a specific program, use the `run-<filename>` target, where `<filename>` is the name of the source file without the `.cpp` extension.

For example, to run `src/hello.cpp`:
```sh
make run-hello
```

To run `src/class_example.cpp`:
```sh
make run-class_example
```

The `make run-*` command will automatically compile the program if it's not already built.

### List Available Programs

To see a list of all the programs you can run, use:
```sh
make list
```

### Clean the Build Directory

To remove the `build/` directory and all compiled executables, run:

```sh
make clean
```

### Add a New Program

1. Create a new `.cpp` file in the `src` directory (e.g., `src/my_program.cpp`).
2. Write your C++ code with a `main` function in it.
3. You can now build and run it:
   ```sh
   make run-my_program
   ```
