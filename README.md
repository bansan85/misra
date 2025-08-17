## Build

```sh
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS:BOOL=ON
cd build
make -j $(nproc --all)
clang-tidy -load=./libMyTidyCheck.so -checks='misra-01' ../MyCheck.cpp
```