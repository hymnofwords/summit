"""Loads the two real data sets. Needs pandas. See SOURCES.txt for where they come from."""
from pathlib import Path

import pandas as pd

HERE = Path(__file__).resolve().parent


def fx():
    """Units of each currency for one euro, one row per ECB business day since 1999."""
    return pd.read_csv(HERE / "ecb-fx.csv", index_col="Date", parse_dates=True)


def yields():
    """US Treasury par yields in percent, one row per business day since 2006."""
    return pd.read_csv(HERE / "treasury-par.csv", index_col="Date", parse_dates=True)
