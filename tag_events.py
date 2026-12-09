import pandas as pd 

supp = pd.read_csv("2023102908_supp.csv")

cols = [c for c in ["play_id", "quarter", "down", "yards_to_go", "pass_result", "yards_gained", "play_description"] if c in supp.columns]
highlights = supp[cols].sort_values(by="yards_gained", ascending=False) if "yards_gained" in cols else supp[cols]

print("Top Plays in broncos vs chiefs game:")
print(highlights.head(10).to_string(index=False))