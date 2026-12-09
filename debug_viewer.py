import asyncio 
import json
import matplotlib.pyplot as plt 
import websockets

YARD_TO_CM = 91.44

async def listen_and_plot():
    plt.ion()
    fig, ax = plt.subplots(figsize=(12, 5.33))

    async with websockets.connect("ws://localhost:8765") as ws:
        print("Connected to replay server!")
        while True:
            msg = await ws.recv()
            data = json.loads(msg)

            ax.clear()
            ax.set_xlim(0, 120 * YARD_TO_CM)
            ax.set_ylim(0, 53.3 * YARD_TO_CM)
            ax.set_facecolor(f"Play {data['play_id']} | Q{data.get('quarter', 1)} | {data.get('description', '')[:75]}", fontsize=10)

            for ent in data['entities']:
                x,y = ent["x"], ent["y"]
                if ent["side"] == "Offense":
                    ax.scatter(x,y,c="orange", s=60, edgecolors="black")
                elif ent["side"] == "Defense":
                    ax,scatter(x,y,c="white", s=60, edgecolor="black")
                elif ent["side"] == "Ball":
                    ball_size = 40 + (ent["z"] / 10.0)
                    ax.scatter(x,y,c="brown", s=ball_size, marker="o", edgecolor="yellow")

            plt.pause(0.001)

if __name__ == "__main__":
    asyncio.run(listen_and_plot())
