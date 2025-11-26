# Trigram Frequency Analysis: C++ vs Rust Comparison

This project implements the same trigram (3-word sequence) frequency analysis algorithm in both C++ and Rust, allowing for performance and memory usage comparison.

## Task Description

The program reads a text file, normalizes words (lowercase, removes punctuation from start/end), finds all 3-word sequences (trigrams), counts their frequencies, and outputs the top 5 most frequent trigrams along with execution time measurements.

## Project Structure

```
.
├── input.txt              # Input file with ~1500 words
├── cpp/
│   └── trigrams_cpp.cpp   # C++ implementation
├── rust/
│   ├── Cargo.toml         # Rust project configuration
│   └── src/
│       └── main.rs        # Rust implementation
└── README.md              # This file
```

## Building and Running

### C++ Implementation

1. **Compile** (from the `cpp/` directory):

   ```bash
   cd cpp
   g++ -O2 -std=c++17 trigrams_cpp.cpp -o trigrams_cpp
   ```

2. **Run**:

   ```bash
   ./trigrams_cpp ../input.txt
   ```

3. **Measure memory usage** (Linux):

   ```bash
   /usr/bin/time -v ./trigrams_cpp ../input.txt
   ```

   **Note**: On macOS, use `gtime -v` (requires `brew install gnu-time`) or `ps` command for memory measurement.

### Rust Implementation

1. **Build** (from the `rust/` directory):

   ```bash
   cd rust
   cargo build --release
   ```

2. **Run**:

   ```bash
   cargo run --release -- ../input.txt
   ```

   Or run the binary directly:

   ```bash
   ./target/release/trigrams_rust ../input.txt
   ```

3. **Measure memory usage** (Linux):

   ```bash
   /usr/bin/time -v ./target/release/trigrams_rust ../input.txt
   ```

   **Note**: On macOS, use `gtime -v` (requires `brew install gnu-time`) or `ps` command for memory measurement.

## Algorithm Details

Both implementations follow the same algorithm:

1. **Read words** from the input file (whitespace-separated)
2. **Normalize each word**:
   - Convert to lowercase
   - Remove punctuation from start and end (ASCII punctuation: `.,!?;:"'()[]{}<>` etc.)
   - Skip empty words after normalization
3. **Build trigrams**: For each position `i` from `0` to `words.len() - 3`, create trigram `words[i] + " " + words[i+1] + " " + words[i+2]`
4. **Count frequencies** using a hash map
5. **Sort results**:
   - Primary: by frequency (descending)
   - Secondary: lexicographically by trigram string
6. **Output** top 5 trigrams with their frequencies
7. **Measure execution time** (from file reading start to result output)

## Test Results

### Test Environment

- **Input file**: `input.txt` with 1500 words
- **Compiler**: g++ with `-O2 -std=c++17` (C++), rustc 1.91.1 with `--release` (Rust)
- **Platform**: macOS (Apple Silicon)

### Performance Results

| Metric             | C++                         | Rust                        |
| ------------------ | --------------------------- | --------------------------- |
| **Execution Time** | ~0.52 ms (515,750 ns)       | ~0.70 ms (699,167 µs)       |
| **Binary Size**    | 59 KB                       | 459 KB                      |
| **Top Trigram**    | "do dolore minim" (2 times) | "do dolore minim" (2 times) |

### Observations

- ✅ **Correctness**: Both implementations produce identical results (same top 5 trigrams)
- ⚡ **Performance**: C++ version is slightly faster (~26% faster in this test)
- 📦 **Binary Size**: C++ binary is significantly smaller (~8x smaller)
- 🔧 **Algorithm**: Both use identical algorithm logic, ensuring fair comparison

### Sample Output

**C++ Output:**

```
Top 5 3-word sequences:
1. "do dolore minim" - 2 times
2. "ad aliqua amet" - 1 times
3. "ad aliqua sunt" - 1 times
4. "ad aliquip est" - 1 times
5. "ad brown deserunt" - 1 times

Execution time: 515750 nanoseconds (0 ms)
```

**Rust Output:**

```
Top 5 3-word sequences:
1. "do dolore minim" - 2 times
2. "ad aliqua amet" - 1 times
3. "ad aliqua sunt" - 1 times
4. "ad aliquip est" - 1 times
5. "ad brown deserunt" - 1 times

Execution time: 0.70 ms (699.167µs)
```

## Notes for Report

### Performance Measurement

- **Execution time**: Both programs output execution time internally (C++ in nanoseconds and milliseconds, Rust in milliseconds and Duration format)
- **Memory usage**:
  - On Linux: Use `/usr/bin/time -v` to measure maximum memory consumption (look for "Maximum resident set size" in the output)
  - On macOS: Use `gtime -v` (install via `brew install gnu-time`) or use `ps` command during execution

### Comparison Table

When writing your report, you can create a comparison table like this:

| Metric              | C++                                  | Rust                                 |
| ------------------- | ------------------------------------ | ------------------------------------ |
| Execution Time (ms) | ~0.52                                | ~0.70                                |
| Max Memory (KB)     | Measure with `time -v` or `gtime -v` | Measure with `time -v` or `gtime -v` |
| Binary Size         | 59 KB                                | 459 KB                               |

### Additional Observations

- Both implementations use similar data structures (`std::unordered_map` / `HashMap`)
- Both use release/optimized builds (`-O2` for C++, `--release` for Rust)
- The algorithms are identical, making the comparison fair
- Memory measurements from `/usr/bin/time -v` provide accurate comparison data
