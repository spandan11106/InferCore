# Loading Module Test

Tests the SafeTensors loading module (`src/loading/`) by generating a small test model and verifying the loaded weights.

Run all commands from this directory (`tests/loading/`), since the test loads `test_model.safetensors` from the current working directory.

## Steps

1. (Optional) Generate the test model. It is already included, but this recreates it:

   ```sh
   python3 make_test_model.py
   ```

2. Compile the test binary (`test_loader`):

   ```sh
   g++ -std=c++20 main.cpp ../../src/loading/*.cpp -o test_loader
   ```

   C++20 is required because the loading module uses `std::span`.

3. Run the test:

   ```sh
   ./test_loader
   ```

   On success it prints the parsed metadata and weights, and ends with `All assertions passed!`.
