# Laboratory Work No. 4 — Generic Programming

## Project Information

**Course:** Design of Intelligent Systems Software  
**Laboratory:** Lab 4 — Generic Programming  
**Variant:** 5  
**Language:** C++17

## 1. Objective

The objective of this laboratory work is to study generic programming in C++, develop reusable sorting algorithms, and implement an undirected graph using templates and standard library containers.

The project demonstrates templates, iterators, STL containers, algorithms, lambda expressions, and exception handling.

## 2. Project Structure

```text
lab4/
├── include/
│   ├── sorting/
│   │   ├── SelectionSort.hpp
│   │   └── BucketSort.hpp
│   └── graph/
│       ├── UndirectedGraph.hpp
│       └── UndirectedGraph_backup.hpp
├── src/
│   └── main.cpp
├── tests/
│   ├── test_lab4.cpp
│   └── iterator_check.cpp
├── docs/
│   └── html/
├── build/
├── CMakeLists.txt
├── Doxyfile
├── README.md
└── .gitignore
```

## 3. Task 1 — Generic Sorting Algorithms

### 3.1 Selection Sort

Selection Sort is a comparison-based sorting algorithm.

It repeatedly finds the smallest element in the unsorted part of the collection and moves it to the correct position.

**Implementation:** `include/sorting/SelectionSort.hpp`

Features:
- Implemented as a function template.
- Supports random-access iterators.
- Supports custom comparison functions.
- Uses `std::iter_swap`.
- Can sort different data types.

**Complexity:**
- Time: O(n²)
- Auxiliary space: O(1)

### 3.2 Bucket Sort

Bucket Sort distributes elements into several buckets based on their numeric keys. Each bucket is sorted, and the results are combined.

**Implementation:** `include/sorting/BucketSort.hpp`

Features:
- Implemented as a function template.
- Supports numeric values.
- Supports user-defined objects through a key extractor.
- Uses `std::vector` for buckets.
- Uses `std::stable_sort` to sort individual buckets.
- Validates bucket count and numeric keys.

**Complexity:**
- Average: O(n + k), under suitable distribution assumptions.
- Worst case: O(n²), depending on the distribution and bucket sorting.
- Auxiliary space: O(n + k).

Here, `n` is the number of elements and `k` is the number of buckets.

## 4. Task 2 — Generic Undirected Graph

**Implementation:** `include/graph/UndirectedGraph.hpp`

The graph is implemented using a class template:

```cpp
template <typename T>
class UndirectedGraph;
```

The internal representation uses:

```cpp
std::map<T, std::set<T>> adjacency_;
```

Each vertex stores a set of its adjacent vertices. Edges are undirected, so connections are represented in both directions.

### Main Features

- Add and remove vertices.
- Add and remove edges.
- Check whether a vertex exists.
- Check whether an edge exists.
- Count vertices and edges.
- Calculate vertex degree.
- Retrieve adjacent vertices.
- Retrieve incident edges.
- Remove vertices using an iterator.
- Compare graph objects.
- Clear the graph.
- Check whether the graph is empty.
- Copy and assign graph objects.
- Traverse vertices using bidirectional iterators.
- Support const and reverse vertex iterators.
- Generate a string representation of the graph.
- Handle invalid operations using exceptions.

The graph uses standard library containers to hide its internal representation from users.

## 5. Exception Handling

The implementation uses standard C++ exceptions to report invalid operations.

Examples include:
- `std::invalid_argument` for invalid arguments and graph operations.
- `std::out_of_range` for invalid positions or indices.

## 6. Console Application

The application is implemented in `src/main.cpp`.

The interactive menu provides:

1. Selection Sort demonstration.
2. Bucket Sort demonstration.
3. Create an undirected graph.
4. Display the graph.
0. Exit.

## 7. Requirements

- C++17 compatible compiler.
- CMake 3.16 or newer.
- GCC / MinGW or another supported C++ compiler.
- Ninja build system when using the commands below.
- gcovr for code coverage.
- cppcheck for static analysis.
- Doxygen for documentation.

## 8. Build Instructions

Open PowerShell in the project directory.

Configure the project:

```powershell
cmake -S . -B build -G Ninja -DBUILD_TESTS=ON -DENABLE_COVERAGE=ON
```

Build:

```powershell
cmake --build build
```

Run the console application:

```powershell
.\build\lab4.exe
```

Run unit tests:

```powershell
ctest --test-dir build --output-on-failure
```

## 9. Code Coverage

Generate a text coverage report:

```powershell
gcovr --root . --filter "src/.*" --filter "include/.*" --exclude "src/main.cpp" --txt
```

Generate a detailed HTML coverage report:

```powershell
gcovr --root . --filter "src/.*" --filter "include/.*" --exclude "src/main.cpp" --html-details -o coverage.html
```

Open the HTML report in Chrome:

```powershell
$report = (Get-Item "coverage.html").FullName
& "C:\Program Files\Google\Chrome\Application\chrome.exe" "file:///$($report -replace '\\','/')"
```

**Latest recorded overall line coverage: 93%.**

## 10. Static Analysis

Run cppcheck:

```powershell
cppcheck --enable=warning,performance,portability --error-exitcode=1 --suppress=throwInEntryPoint --language=c++ --std=c++17 -I include src tests
```

The `throwInEntryPoint` suppression is used because the test runner deliberately exercises exception-throwing test cases.

## 11. Doxygen Documentation

Generate HTML documentation:

```powershell
doxygen Doxyfile
```

The generated documentation is located at:

```text
docs/html/index.html
```

## 12. Testing Results

Latest recorded results:

| Check | Result |
|---|---:|
| Build | Passed |
| Unit tests | 100% passed |
| Overall line coverage | 93% |
| Graph line coverage | 98% |
| Bucket Sort line coverage | 84% |
| Selection Sort line coverage | 90% |
| Cppcheck | Passed |
| Doxygen generation | Successful |

## 13. Conclusion

This laboratory work demonstrates generic programming in C++ through reusable sorting algorithms and a templated undirected graph.

The project uses templates, STL containers, iterators, algorithms, exception handling, unit testing, code coverage, static analysis, and Doxygen documentation.