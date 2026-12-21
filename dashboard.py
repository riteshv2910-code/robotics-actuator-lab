import csv
from tkinter import filedialog
import os
import queue
import subprocess
import threading
import tkinter as tk
from pathlib import Path
from tkinter import ttk, messagebox

CLI = Path(os.environ["LOCALAPPDATA"]) / "Programs/Arduino IDE/resources/app/lib/backend/resources/arduino-cli.exe"
root = tk.Tk()
root.title("Arduino Replay Dashboard")
root.geometry("720x500")
events = queue.Queue()
proc = None
generation = 0
count = 0
samples = {}
port = tk.StringVar(value="COM3")
connection = tk.StringVar(value="Disconnected")
mode = tk.StringVar(value="Waiting for Arduino")
latest = tk.StringVar(value="No sample yet")
total = tk.StringVar(value="Samples recorded: 0")
raw = tk.IntVar(value=0)
frame = ttk.Frame(root, padding=18)
frame.pack(fill="both", expand=True)
ttk.Label(frame, text="Arduino Replay Dashboard", font=("Segoe UI", 18)).pack(anchor="w")
ttk.Label(frame, textvariable=connection).pack(anchor="w")
ttk.Label(frame, textvariable=mode, font=("Segoe UI", 15)).pack(anchor="w")
for v in (total, latest): ttk.Label(frame, textvariable=v).pack(anchor="w")
ttk.Progressbar(frame, maximum=1023, variable=raw).pack(fill="x", pady=8)
ttk.Label(frame, text="D3 Record   |   D4 Stop   |   D5 Play").pack(anchor="w")
controls = ttk.Frame(frame)
controls.pack(fill="x", pady=8)
ttk.Label(controls, text="Port:").pack(side="left")
ttk.Entry(controls, textvariable=port, width=10).pack(side="left", padx=5)
ttk.Button(controls, text="Connect", command=lambda: connect()).pack(side="left")
ttk.Button(controls, text="Disconnect", command=lambda: disconnect()).pack(side="left")
ttk.Button(controls, text="Save CSV", command=lambda: save_csv()).pack(side="left", padx=5)
log = tk.Text(frame, height=12, state="disabled")
log.pack(fill="both", expand=True)

def save_csv():
    if not samples:
        messagebox.showinfo("Save CSV", "No recorded samples to save.")
        return
    rows = sorted(samples.items())
    path = filedialog.asksaveasfilename(title="Save recording", defaultextension=".csv", filetypes=[("CSV files", "*.csv")], initialfile="recording.csv")
    if not path:
        return
    try:
        with open(path, "w", newline="", encoding="utf-8") as f:
            writer = csv.writer(f)
            writer.writerow(["sample_index", "raw_value"])
            writer.writerows(rows)
    except OSError as e:
        messagebox.showerror("Save CSV", str(e))
    else:
        messagebox.showinfo("Save CSV", f"Saved {len(rows)} samples.")

def reader(p, g):
	for line in p.stdout: events.put((g, line.strip()))
	p.wait()
	events.put((g, None))

def disconnect():
	global proc, generation
	generation += 1
	if proc is not None: proc.terminate(); proc = None
	connection.set("Disconnected")
	mode.set("Waiting for Arduino")

def connect():
	global proc, generation, count
	if proc is not None: return
	generation += 1
	count = 0
	args = [str(CLI), "monitor", "-p", port.get().strip(),
		"-c", "baudrate=9600", "-q"]
	try:
		proc = subprocess.Popen(args, stdin=subprocess.PIPE,
		stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
		text=True, errors="replace", creationflags=subprocess.CREATE_NO_WINDOW)
	except OSError as e:
		messagebox.showerror("Connect", str(e))
		return
	total.set("Samples recorded: 0")
	latest.set("No sample yet"); raw.set(0)
	connection.set("Starting monitor on " + port.get())
	mode.set("Waiting for Arduino")
	threading.Thread(target=reader, args=(proc, generation),
		daemon=True).start()

states = {"STOP": "Stopped", "PLAY": "Playing", "EMPTY": "No samples",
"FULL": "Memory full", "DONE": "Playback complete"}

def poll():
	global proc, count
	while not events.empty():
		g, line = events.get_nowait()
		if g != generation: continue
		if line is None:
			proc = None
			connection.set("Monitor exited; see log")
			mode.set("Disconnected")
			continue
		if not line: continue
		log.configure(state="normal")
		log.insert("end", line + "\n")
		log.see("end"); log.configure(state="disabled")
		if line.startswith("READY"):
			connection.set("Receiving Arduino serial")
			mode.set("Ready")
		elif line == "RECORD":
			count = 0; total.set("Samples recorded: 0"); samples.clear()
			mode.set("Recording")
		elif line in states: mode.set(states[line])
		parts = line.split()
		if len(parts) == 3 and parts[0] in ("R", "P") and parts[1].isdigit() and parts[2].isdigit():
			raw.set(int(parts[2]))
			latest.set(f"{parts[0]} {parts[1]}: raw {parts[2]}")
			if parts[0] == "R":
				count = max(count, int(parts[1]) + 1); samples[int(parts[1])] = int(parts[2])
				total.set(f"Samples recorded: {count}")

	root.after(100, poll)

def close():
	disconnect(); root.destroy()

root.protocol("WM_DELETE_WINDOW", close)
poll()
root.mainloop()
