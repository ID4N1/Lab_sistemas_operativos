import os
from pathlib import Path
import subprocess
import time
import matplotlib.pyplot as plt

BASE_DIR = Path(__file__).resolve().parent
BIN_MP = BASE_DIR / "foominer_mp"
BLOCK_FILE = BASE_DIR / "myblock"
SOLVED_FILE = Path(f"{BLOCK_FILE}.solved")

DIFFICULTY = 23
REPEATS = 4


def run_mp(nminers: int) -> float | None:
    if SOLVED_FILE.exists():
        SOLVED_FILE.unlink()

    t0 = time.perf_counter()
    proc = subprocess.run(
        [str(BIN_MP), str(BLOCK_FILE), str(DIFFICULTY), str(nminers)],
        capture_output=True,
        text=True,
    )
    elapsed = time.perf_counter() - t0

    if SOLVED_FILE.exists():
        SOLVED_FILE.unlink()

    # En el código completado, foominer_mp devuelve 1 cuando encuentra nonce
    if proc.returncode not in (0, 1):
        print(f"[!] {nminers} procesos: error (rc={proc.returncode}) -> {proc.stderr.strip()}")
        return None
    return elapsed


def main() -> None:
    if not BIN_MP.exists():
        raise FileNotFoundError(f"No se encuentra {BIN_MP}. Compílalo primero con make.")
    if not BLOCK_FILE.exists():
        BLOCK_FILE.write_bytes(b"Hello, world!")

    cpus = os.cpu_count() or 1
    max_procs = max(4, cpus * 2)
    counts = list(range(1, max_procs + 1))

    means = []
    for n in counts:
        runs = []
        for r in range(REPEATS):
            dt = run_mp(n)
            if dt is not None:
                runs.append(dt)
                print(f"Procesos {n:2d} | rep {r + 1}: {dt:.4f} s")
        mean = sum(runs) / len(runs) if runs else float("nan")
        means.append(mean)
        print(f"--> Media con {n} procesos: {mean:.4f} s\n")

    plt.figure(figsize=(8, 5))
    plt.plot(counts, means, marker="o", label="Tiempo medio")
    plt.axvline(cpus, color="red", linestyle="--", label=f"Núcleos lógicos ({cpus})")
    plt.xlabel("Número de procesos (nminers)")
    plt.ylabel("Tiempo medio (s)")
    plt.title(f"Tiempo de minado vs. número de procesos (dificultad={DIFFICULTY})")
    plt.xticks(counts)
    plt.legend()
    plt.grid(True, linestyle="--", alpha=0.5)
    plt.tight_layout()

    out_img = BASE_DIR / "procesos.png"
    plt.savefig(out_img, dpi=150)
    print(f"Gráfica guardada en {out_img}")


if __name__ == "__main__":
    main()
