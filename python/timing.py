import pandas as pd


def run(points: int, path: str) -> None:
    """Compute the mean of <n> data points."""
    mainframe = pd.read_csv(path, nrows=points)
    mainframe["Mid"] = (mainframe["High"] + mainframe["Low"]) / 2
    mean = mainframe["Mid"].mean()
    print(f"Mean: {mean}")
