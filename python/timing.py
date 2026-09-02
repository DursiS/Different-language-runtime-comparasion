import pandas as pd
import duckdb


def run(points: int, path: str, parsing_method: str) -> None:
    """Compute the mean of <n> data points."""
    if parsing_method.strip().lower() == "pandas":
        _pandas(points, path)
    else:
        _duckdb(points, path)


def _pandas(points: int, path: str) -> None:
    mainframe = pd.read_csv(path, nrows=points)
    mainframe["Mid"] = (mainframe["High"] + mainframe["Low"]) / 2
    mean = mainframe["Mid"].mean()
    print(f"Mean: {mean}")


def _duckdb(num_rows_to_read: int, path: str) -> None:
    result = duckdb.sql(
        f"""
        SELECT AVG((High + Low) / 2) AS mean_mid
        FROM (
            SELECT High, Low FROM '{path}' LIMIT {num_rows_to_read}
        )
    """
    ).fetchone()[0]
    print(f"Mean: {result}")
