import time
from timing import run


def get_runtime(points: int, path: str, parsing_method: str) -> float:
    """Return the time it took to compute the mean
    of <n> data points."""
    start = time.perf_counter()

    print(f"== {points} DATA POINTS==")
    run(points, path, parsing_method)

    end = time.perf_counter()
    print(f"{end - start:.6f} seconds\n")
    return end - start


if __name__ == "__main__":
    PATH = "../spy.csv"
    POINTS = [5000, 50000, 500000, 2000000]
    CSV_METHOD = "duckdb"

    for p in POINTS:
        get_runtime(p, PATH, CSV_METHOD)
