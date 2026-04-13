cd /home/belal/zephyrproject/ir_test_linux
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/ir_test
