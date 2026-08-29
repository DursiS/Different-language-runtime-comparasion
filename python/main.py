import time
import pandas as pd
from timing import run


def get_runtime(n: int, path: str) -> float:
    """Return the time it took to compute the mean
    of <n> data points."""
    start = time.perf_counter()

    print(f"== {n} DATA POINTS==")
    run(n, path)

    end = time.perf_counter()
    print(f"{end - start:.6f} seconds\n")
    return end - start


if __name__ == "__main__":
    PATH = "../spy.csv"
    points = [5000, 50000, 500000, 2000000]

    for p in points:
        get_runtime(p, PATH)
