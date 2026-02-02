# Token Pasting Metaprogramming

A demonstration of combining C++ preprocessor token pasting (`##`) with non-type template parameters (NTTPs) to generate closely-related class instantiations at compile time.

## Overview

This project shows how to create a generic wrapper class that can be instantiated with different function pointers using a naming convention. The technique is useful when working with vendor libraries that expose multiple functions following a predictable naming pattern.

### Key Components

1. **Token Pasting Macro** - `CONCAT(A, B)` glues two tokens together at preprocessing time
2. **NTTP Template Class** - `UsesTemplates<int (*Func)()>` accepts a function pointer as a compile-time parameter
3. **Convenience Macro** - `TEMPLATE_CLASS(PREFIX)` builds the function name from a prefix and instantiates the template

### How It Works

```cpp
// Given functions following a naming pattern:
int FooFunctionOneTest();
int BarFunctionOneTest();

// The macro expands like this:
TEMPLATE_CLASS(Foo)  // -> UsesTemplates<&FooFunctionOneTest>
TEMPLATE_CLASS(Bar)  // -> UsesTemplates<&BarFunctionOneTest>
```

All symbol resolution happens at compile time with zero runtime overhead.

## Build

```bash
mkdir -p build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -G "Ninja"
cmake --build build --config Release
```

## Run

```bash
build/TokenPastingMetaprogramming
```

Expected output:
```
Foo = 1
Bar = -1
```

## Clean

```bash
rm -rf build
```
