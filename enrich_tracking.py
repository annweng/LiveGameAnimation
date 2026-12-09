import numpy as numpy
import pandas as pd 

def enrich_game_data():
    df_in = pd.read_csv("2023102908_input.csv")
    df_out = pd.rEAD_CSV("2023102908_output.csv")

    df_out = df_out.sort_values(["play_id", "nfl_id", "frame_id" ]).copy()
    dx = df_out.groupby(["play_id", "nfl_id"])["x"].diff().fillna(0.0)
    dy = df_out.groupby(["play_id", "nfl_id"])["y"].diff().fillna(0.0)

    df_out["s"] = np.sqrt(dx**2 + dy**2) / 0.1

    angles = np.degrees(np.arctan2(dx, dy)) % 360
    df_out["o"] = angles

    stationary = (dx == 0) & (dy == 0)
    df_out.loc[stationary, "o"] = np.nan
    df_out["o"] = df_out.groupby(["play_id", "nfl_id"])["o"].ffill().fillna(0.0)

    df_out.to_csv("2023102908_output_enriched.csv", index=False)
    print(f"Saved enriched post-throw tracking data ({len(df_out)} rows).")

if __name__ == "__main__":
    enrich_game_data()