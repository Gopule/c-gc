# c-gc
A Mark-and-Sweep Garbage Collector Implementation in C

This project implements a **mark-and-sweep garbage collector** for managing dynamic memory allocation in C. It provides automatic memory management for a simple object system with support for various data types and reference tracking through stack frames.

## Overview

The garbage collector uses the classic tri-color mark-and-sweep algorithm to automatically free unreachable objects. Objects are managed through a virtual machine (VM) that tracks all allocated objects and maintains stack frames to determine object reachability.

## Architecture

### Core Components

- **Virtual Machine (`vm.h/vm.c`)**: Central coordinator that manages objects and stack frames
- **Objects (`object.h/object.c`)**: Type system supporting integers, floats, strings, 3D vectors, and arrays
- **Object Creation (`objnew.h/objnew.c`)**: Factory functions for creating new objects
- **Stack Management (`stack.h/stack.c`)**: Dynamic array implementation for managing collections

### Supported Object Types

- **INTEGER**: 32-bit signed integers
- **FLOAT**: 32-bit floating-point numbers  
- **STRING**: Null-terminated character strings
- **VECTOR3**: 3D vectors containing three object references (x, y, z)
- **ARRAY**: Dynamic arrays of object references

## How It Works

### The Mark-and-Sweep Algorithm

The garbage collection process consists of three phases:

1. **Mark Phase** (`mark()`): Marks all objects directly referenced by stack frames as reachable
2. **Trace Phase** (`trace()`): Recursively marks all objects reachable from the initially marked objects
3. **Sweep Phase** (`sweep()`): Deallocates all unmarked objects and resets marks for the next cycle

### Memory Management

- Objects are automatically tracked when created through the `new_*()` functions
- Stack frames (`frame_t`) represent execution contexts and hold references to live objects
- When frames are freed, objects may become unreachable and eligible for collection
- The GC follows object references (e.g., vector components, array elements) to find all reachable objects

### Usage Example

```c
// Create a VM and stack frame
vm_t *vm = vm_new();
frame_t *frame = vm_new_frame(vm);

// Create objects - they're automatically tracked
object_t *str = new_string(vm, "Hello, World!");
object_t *num = new_integer(vm, 42);

// Reference objects in the current frame to keep them alive
frame_reference_object(frame, str);
frame_reference_object(frame, num);

// Objects remain alive while frame exists
vm_collect_garbage(vm); // str and num survive

// Free the frame - objects become unreachable
frame_free(vm_frame_pop(vm));
vm_collect_garbage(vm); // str and num are collected

vm_free(vm);
```

## Dependencies

This project uses the [µnit testing framework](https://github.com/nemequ/munit) for unit testing. The dependency is included as a git submodule.

### Setting up Dependencies

If you cloned this repository, initialize the submodules:

```bash
git submodule update --init --recursive
```

### Alternative Dependency Management Options

**Option 1: Git Submodule (Current setup)**
```bash
git submodule add https://github.com/nemequ/munit.git munit
```

**Option 2: Manual Download**
```bash
# Download munit manually
curl -L https://github.com/nemequ/munit/archive/master.zip -o munit.zip
unzip munit.zip
mv munit-master munit
```

**Option 3: Using Meson (if you prefer meson build system)**
Create a `munit.wrap` file in your `subprojects` folder:
```
[wrap-git]
directory=munit
url=https://github.com/nemequ/munit/
revision=head
```

## Building and Testing

### Using Make

```bash
# Build the project
make

# Clean and rebuild
make clean && make

# Run tests
make run
```

### Manual Compilation

```bash
# Compile with C11 standard
gcc -std=c11 -Wall -Wextra -g -o gc \
    main.c vm.c object.c objnew.c stack.c bootlib.c munit/munit.c
```

### C Standard Requirements

This project requires **C11** or later due to:
- Use of `<stdbool.h>` and `bool` type
- C99-style for loop variable declarations
- Compound literals with designated initializers

**Supported Compilers:**
- GCC 4.9+ with `-std=c11`
- Clang 3.3+ with `-std=c11`
- MSVC 2015+ (partial C11 support)

**Installation on macOS:**
```bash
# Most macOS systems come with clang
clang --version

# Or install via Homebrew
brew install gcc
```

### Test Coverage

The project includes comprehensive tests that demonstrate the garbage collector's behavior with different object types and reference patterns. The tests verify that:

- Objects remain alive while referenced by active frames
- Objects are properly collected when frames are freed
- Complex object graphs (vectors containing other objects) are traced correctly
- All memory is properly deallocated

## Key Features

- **Automatic Memory Management**: No need for manual `free()` calls on managed objects
- **Reference Tracking**: Stack frames track object lifetimes through execution contexts
- **Cycle Detection**: The tracing algorithm can handle circular references between objects
- **Type Safety**: Objects carry type information and support type-specific operations
- **Efficient Collection**: Only runs when explicitly triggered via `vm_collect_garbage()`

This implementation serves as an educational example of how garbage collectors work and can be extended with additional object types, optimization techniques, or alternative collection strategies.
