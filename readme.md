# Build
```bash
mkdir -p build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -G "Ninja"
cmake --build build --config Release
```
# Run
```bash
build/TokenPastingMetaprogramming
```

# Clean
```bash
rm -rf build
```
