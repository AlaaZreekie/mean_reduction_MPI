# MPI Distributed Mean Calculation (Data Parallelism)

## Project Overview
This project implements a distributed algorithm to calculate the global mean of a matrix using **MPI (Message Passing Interface)**. It demonstrates core concepts of **Data Parallelism** often used in Deep Learning training, where large datasets are split across multiple workers to compute partial statistics efficiently.

*   **Course:** Distributed Systems / Parallel Programming
*   **Institution:** High Institute for Applied Sciences and Technology
*   **Language:** C (C99 Standard)
*   **Hardware:** 12th Gen Intel(R) Core(TM) i5-12500H (12 Cores), 16GB RAM

---

## 1. Problem Description
The objective is to generate a random matrix $X$ of $N=1000$ elements and compute its global mean using a distributed approach.

**Key Challenges:**
1.  **Uneven Distribution:** $N=1000$ is not always evenly divisible by the number of processes $P$ (e.g., if $P=3$, $1000/3 = 333.33$).
2.  **Mathematical Accuracy:** The assignment warns that "The arithmetic mean of a set of numbers does not equal the mean of the arithmetic means of the subsets" if subset sizes differ.

---

## 2. Implementation Methodology
To ensure mathematical precision and professional robustness, we utilized **Dynamic Load Balancing (`MPI_Scatterv`)** rather than simple zero-padding.

### A. Dynamic Distribution (Scatterv)
Instead of adding "fake" padding zeros to the array, we calculate the exact workload for each process dynamically.
*   **Example:** Distributing 1000 items to 3 processes:
    *   **Rank 0:** 334 elements
    *   **Rank 1:** 333 elements
    *   **Rank 2:** 333 elements
*   We use `MPI_Scatterv` (Vector Scatter) to handle these varying displacement counts automatically.

### B. Aggregation Strategy (Reduce)
To solve the "Mean of Means" mathematical trap:
1.  **Local Step:** Each process calculates its **Local Sum** (not just the mean).
2.  **Global Step:** We use `MPI_Reduce` with `MPI_SUM` to aggregate all partial sums into a **Global Sum** at the root process.
3.  **Final Calculation:** Root divides the Global Sum by $N$ to get the mathematically perfect mean.

$$ \mu_{global} = \frac{\sum_{i=0}^{P} \text{LocalSum}_i}{N} $$

---

## 3. Build & Usage

### Prerequisites
*   **Compiler:** `mpicc` (via MS-MPI or OpenMPI)
*   **Build System:** GNU Make
*   **Runtime:** `mpiexec` or `mpirun`

### Compilation
Use the included Makefile to compile the project cleanly:
```bash
make