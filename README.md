# VIRTUAL-MEMORY-SIMULATOR

## Overview

This project is a **C++ memory management and paging simulation**, supporting multiple memory mapping strategies:

- **Map Implementation**
- **Single-Level Page Tables**
- **Two-Level Page Tables**

It also includes a **multi-threaded Trace File Generator** to create  memory access traces for the simulation.

Both components are built and run using a single **Makefile**.

***

## Folder Structure

```
.
├── include/               # Header files
│   ├── config.h           # Global constants, file paths, memory layout
│   ├── memoryManager.h
│   ├── mapTask.h
│   ├── singleLevelTask.h
│   ├── twoLevelTask.h
│   ├── performanceModule.h
│   ├── inputOutputManager.h
│   ├── memoryUtil.h
│
├── src/                   # Source files
│   ├── main.cpp           # Entry point for main simulation
│   ├── memoryManager.cpp
│   ├── mapTask.cpp
│   ├── singleLevelTask.cpp
│   ├── twoLevelTask.cpp
│   ├── performanceModule.cpp
│   ├── inputOutputManager.cpp
│   ├── memoryUtil.cpp
│   ├── traceGenerator.cpp # Multi-threaded trace generator
│
├── traces/                # Trace files
│   ├── trace.txt
│   ├── tracefile_1KB_8GB_16GB.txt
│   ├── tracefile_2KB_4GB_8GB.txt
│   ├── tracefile_4KB_4GB_4GB.txt
│
├── Makefile               # Build automation
└── README.md              # Documentation
```


***

## ⚙️ Features

- **Three paging strategies**: Map, Single-Level, Two-Level.
- **Performance Metrics**: Execution speed, memory allocation stats, hit/miss ratios.
- **Configurable Memory Layout** (`include/config.h`):
    - Section start addresses
    - Memory sizes \& Page size
    - File paths for input trace files
- **Multi-threaded Trace Generator**:
    - Generates large traces quickly and safely using POSIX threads
    - Ensures non-overlapping address ranges per memory section
    - Adjustable request sizes and page offsets

***

## Build Instructions

### Build the main simulation

```bash
make
```

Generates the `main` executable in the project root.

### Build the trace generator only

```bash
make traceGenerator
```

Generates the `traceGenerator` executable.

***

## Running the Programs

### Running the **Main Simulator**

```bash
make run
```

or

```bash
./main
```

You will be prompted to **choose the implementation**:

```
Select Implementation:
1. Map Implementation
2. Single Level Page Table
3. Two Level Page Table
```

- Enter `1`, `2`, or `3`
- The simulator will then read the trace file path defined in:

```cpp
#define TRACE_FILE_PATH "traces/tracefile_4KB_4GB_4GB.txt"
```

- Processes the trace data according to your chosen paging method.

***

### Running the **Trace Generator**

```bash
make runTraceGen
```

or

```bash
./traceGenerator
```

- The generated traces will be written to the file specified in:

```cpp
#define TRACE_FILE_NAME "traces/trace.txt"
```

- This file can be used as input to the **main simulator** by updating `TRACE_FILE_PATH` in `config.h`.

***

## Cleaning Build Files

Remove all object files and executables:

```bash
make clean
```

This deletes:

- `main`
- `traceGenerator`
- All `.o` object files



## Author

- *Sushruta Behera*

***