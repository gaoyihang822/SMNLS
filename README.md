# SMNLS

**Scalable Structure-Aware Multi-Neighborhood Local Search for Vertex Bisection Minimization**

SMNLS is a C++ solver for the vertex bisection minimization problem (VBMP). It divides an undirected graph with `n` vertices into sets `A` and `B` of sizes `floor(n / 2)` and `ceil(n / 2)`. The objective is to minimize the number of vertices in `A` with at least one neighbor in `B`.

SMNLS constructs an initial partition by hierarchical clustering and then alternates between multi-neighborhood tabu search and perturbation. It stores graph information in adjacency lists and sparse hash tables.

## Quick start

Build on Linux with a C++17 compiler that supports `std::filesystem`.

```bash
git clone https://github.com/gaoyihang822/SMNLS.git
cd SMNLS
g++ -O3 -std=c++17 SMNLS/main.cpp -o smnls
```

Run from the repository root with your own graph file in the [input format](#input-format) below. This example assumes the file is at `instances/494_bus.mtx.rnd`.

```bash
./smnls instances/494_bus.mtx.rnd 1 100
```

The example uses random seed `1` and writes `output/494_bus.mtx.rnd_result.txt`.

## Command-line usage

```text
./smnls <instance-file> <seed> <time-limit> [output-dir]
```

| Argument | Description |
| --- | --- |
| `instance-file` | Path to the graph file. |
| `seed` | Integer random seed. |
| `time-limit` | Required positional argument. Pass the cutoff configured in the source, in seconds. The build uses the cutoff set in the source regardless of the value passed here. |
| `output-dir` | Optional directory for result files. Defaults to `output`. The solver creates it as needed. |

### Setting the time limit

The source sets the cutoff to **100 CPU seconds**. The timer starts after the graph is read and preprocessed, so it covers initial partition construction and search.

For a **3,600 CPU-second** run, set `FIXED_TIME_LIMIT_SECONDS` to `3600` and initialize `fixed_time_arg` to `"3600"` in [`SMNLS/main.cpp`](SMNLS/main.cpp). The first value is recorded in the results, and the second is passed to the solver. Rebuild before running the command below with your graph file.

```bash
./smnls /path/to/large-instance.edgelist 1 3600 output
```

## Input format

Use a plain-text edge list for an undirected graph. The first data line is `n m`, where `n` is the number of vertices and `m` is the number of edges. Each subsequent data line is an edge `u v`. Use vertex IDs from `1` to `n`.

The following edge list represents a four-vertex cycle.

```text
4 4
1 2
2 3
3 4
4 1
```

The reader skips lines beginning with `#` or `%`, ignores self-loops, and deduplicates undirected edges. If your data uses a Matrix Market `rows columns nonzeros` header, convert it to the `n m` edge-list format before running SMNLS.

## Reading the results

Each run writes `<output-dir>/<instance-filename>_result.txt`, which records the instance name, seed, time limit, and the fields below.

| Field | Meaning |
| --- | --- |
| `Best sol` | Lowest objective value found during the run. |
| `The best time is` | CPU time recorded for the best solution, in seconds. |
| `A:` and `B:` | Vertex IDs in each set of the best partition. These lines are written for graphs with at most 10,000 vertices. |

A new run with the same instance filename and output directory overwrites the previous result file.

## Experimental setup

The experiments ran on an x86-64 Linux server with four Intel Xeon Platinum 8260 processors (2.40 GHz). Each processor has 24 physical cores and two hardware threads per core, for a total of 96 physical cores and 192 logical CPUs.

| Instance group | Time limit per run |
| --- | ---: |
| Small graphs | 100 s |
| Large graphs | 3,600 s |
