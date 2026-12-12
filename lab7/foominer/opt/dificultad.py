import os
import subprocess
import time
from pathlib import Path
import matplotlib.pyplot as plt

BASE_DIR = Path(__file__).resolve().parent
BIN_MINER = BASE_DIR / "foominer"
BLOCK_FILE = BASE_DIR / "myblock"
SOLVED_FILE = Path(f"{BLOCK_FILE}.solved")

DIFFICULTIES = [16, 18, 20, 21, 22, 23]
REPEATS = 3
NONCE_START = 0
NONCE_END = 4294967295  # 2^32 - 1


def run_trial(difficulty: int) -> float | None:
    if SOLVED_FILE.exists():
        SOLVED_FILE.unlink()

    t0 = time.perf_counter()
    proc = subprocess.run(
        [str(BIN_MINER), str(BLOCK_FILE), str(difficulty), str(NONCE_START), str(NONCE_END)],
        capture_output=True,
        text=True,
    )
    elapsed = time.perf_counter() - t0

    if SOLVED_FILE.exists():
        SOLVED_FILE.unlink()

    if proc.returncode != 0:
        print(f"[!] Dificultad {difficulty}: no resuelto o error (rc={proc.returncode})")
        return None
    return elapsed


def main() -> None:
    if not BIN_MINER.exists():
        raise FileNotFoundError(f"No se encuentra {BIN_MINER}. Compílalo primero con make.")
    if not BLOCK_FILE.exists():
        BLOCK_FILE.write_bytes(b"Hello, world!")

    avg_times = []
    for diff in DIFFICULTIES:
        times = []
        for r in range(REPEATS):
            dt = run_trial(diff)
            if dt is not None:
                times.append(dt)
                print(f"Diff {diff} | repeticion {r + 1}: {dt:.4f} s")
        avg = sum(times) / len(times) if times else float("nan")
        avg_times.append(avg)
        print(f"--> Media diff {diff}: {avg:.4f} s\n")

    plt.figure(figsize=(8, 5))
    plt.plot(DIFFICULTIES, avg_times, marker="o")
    plt.yscale("log")
    plt.xlabel("Dificultad (ceros iniciales en SHA-256)")
    plt.ylabel("Tiempo medio (s, escala log)")
    plt.title("Tiempo de minado vs. dificultad")
    plt.grid(True, which="both", linestyle="--", alpha=0.5)
    plt.tight_layout()

    out_img = BASE_DIR / "dificultad.png"
    plt.savefig(out_img, dpi=150)
    print(f"Gráfica guardada en {out_img}")


if __name__ == "__main__":
    main()
