#!/usr/bin/env python3

import argparse
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt


TC_ONSAGER = 2.0 / np.log(1.0 + np.sqrt(2.0))
LABEL_TC = rf"$T_c \approx {TC_ONSAGER:.3f}$"


def configurar_estilo():
    plt.rcParams.update({
        "font.size": 13,
        "axes.titlesize": 14,
        "axes.labelsize": 15,
        "xtick.labelsize": 13,
        "ytick.labelsize": 13,
        "legend.fontsize": 12,
        "axes.grid": True,
        "grid.alpha": 0.3,
        "grid.linestyle": "--",
        "lines.linewidth": 1.6,
        "savefig.bbox": "tight",
    })


def guardar_figura(fig, out_dir: Path, nombre_base: str):
    png_path = out_dir / f"{nombre_base}.png"
    pdf_path = out_dir / f"{nombre_base}.pdf"
    fig.savefig(png_path, dpi=300)
    fig.savefig(pdf_path)
    plt.close(fig)
    print(f"Saved plots: {png_path} y {pdf_path}")


def graficar_termalizacion_condiciones(in_dir: Path, out_dir: Path):
    temperaturas = ["1.50", "2.27", "4.00"]
    titulos_T = [
        r"$T = 1.50 < T_c$",
        r"$T = 2.27 \approx T_c$",
        r"$T = 4.00 > T_c$",
    ]
    condiciones = [
        ("damas", "Damas", "#d95f02"),
        ("ordenado", r"Ordenado ($s_i = +1$)", "#1b9e77"),
        ("aleatorio", "Aleatorio", "#7570b3"),
    ]

    fig, axes = plt.subplots(2, 3, figsize=(12, 6.5), sharex=True, sharey="row")

    for col, (t_str, titulo) in enumerate(zip(temperaturas, titulos_T)):
        ax_e = axes[0, col]
        ax_m = axes[1, col]

        for cond_clave, cond_label, color in condiciones:
            archivo = in_dir / f"term_L30_T{t_str}_{cond_clave}.dat"
            if not archivo.exists():
                print(f"No encontrado: {archivo}")
                continue
            datos = np.loadtxt(archivo, comments="#")
            mcs = datos[:, 0]
            e_t = datos[:, 1]
            m_t = datos[:, 2]

            ax_e.plot(mcs, e_t, label=cond_label, color=color, alpha=0.9)
            ax_m.plot(mcs, m_t, label=cond_label, color=color, alpha=0.9)

        ax_e.set_title(titulo)
        ax_e.set_ylim(-2.1, 2.1)
        ax_m.set_ylim(-1.1, 1.1)
        ax_m.set_xlabel("Tiempo (MCS)")

        if col == 0:
            ax_e.set_ylabel(r"$e(t)\;[J]$")
            ax_m.set_ylabel(r"$m(t)$")
            ax_e.legend(loc="upper right", framealpha=0.9)

    fig.tight_layout()
    guardar_figura(fig, out_dir, "fig1_termalizacion_condiciones")


def graficar_termalizacion_tamano(in_dir: Path, out_dir: Path):
    tamanos = [10, 30, 50]
    colores = ["#1f78b4", "#33a02c", "#e31a1c"]

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(10, 4), sharex=True)

    for L, color in zip(tamanos, colores):
        archivo = in_dir / f"term_L{L}_T2.27_damas.dat"
        if not archivo.exists():
            print(f"No encontrado: {archivo}")
            continue
        datos = np.loadtxt(archivo, comments="#")
        mcs = datos[:, 0]
        e_t = datos[:, 1]
        abs_m_t = datos[:, 3]

        ax1.plot(mcs, e_t, label=rf"$L = {L}$", color=color, alpha=0.85)
        ax2.plot(mcs, abs_m_t, label=rf"$L = {L}$", color=color, alpha=0.85)

    ax1.set_xlabel("Tiempo (MCS)")
    ax1.set_ylabel(r"$e(t)\;[J]$")
    ax1.legend()

    ax2.set_xlabel("Tiempo (MCS)")
    ax2.set_ylabel(r"$|m(t)|$")

    fig.tight_layout()
    guardar_figura(fig, out_dir, "fig2_termalizacion_tamano")


def graficar_panel_principal(in_dir: Path, out_dir: Path, L_ref: int = 40):
    arch_e = in_dir / f"Energia_L{L_ref}.dat"
    arch_m = in_dir / f"Magneti_L{L_ref}.dat"
    if not (arch_e.exists() and arch_m.exists()):
        print(f"No se encontraron archivos para L={L_ref}")
        return

    datos_e = np.loadtxt(arch_e, comments="#")
    datos_m = np.loadtxt(arch_m, comments="#")

    T = datos_e[:, 0]
    e_med = datos_e[:, 1]
    cv = datos_e[:, 3]
    m_med = datos_m[:, 1]
    chi = datos_m[:, 3]

    fig, axes = plt.subplots(2, 2, figsize=(9.5, 7), sharex=True)

    axes[0, 0].plot(T, e_med, "o-", markersize=3.5, color="#1f77b4")
    axes[0, 1].plot(T, cv, "s-", markersize=3.5, color="#d62728")
    axes[1, 0].plot(T, m_med, "^-", markersize=3.5, color="#2ca02c")
    axes[1, 1].plot(T, chi, "d-", markersize=3.5, color="#9467bd")

    for i, ax in enumerate(axes.flat):
        ax.axvline(TC_ONSAGER, color="k", linestyle=":",
                   label=LABEL_TC if i == 0 else None)

    axes[0, 0].set_ylabel(r"$\langle e \rangle\;[J]$")
    axes[0, 1].set_ylabel(r"$c_V\;[k_B]$")
    axes[1, 0].set_ylabel(r"$\langle |m| \rangle$")
    axes[1, 1].set_ylabel(r"$\chi\;[1/J]$")
    axes[1, 0].set_xlabel(r"$T\;[J/k_B]$")
    axes[1, 1].set_xlabel(r"$T\;[J/k_B]$")
    axes[0, 0].legend(loc="upper left")

    fig.tight_layout()
    guardar_figura(fig, out_dir, f"fig3_observables_L{L_ref}")


def graficar_tamano_finito(in_dir: Path, out_dir: Path):
    tamanos = [10, 20, 30, 40, 50]
    cmap = plt.get_cmap("viridis")
    colores = [cmap(i / (len(tamanos) - 1)) for i in range(len(tamanos))]

    fig, axes = plt.subplots(2, 2, figsize=(10, 7.5), sharex=True)

    for L, color in zip(tamanos, colores):
        arch_e = in_dir / f"Energia_L{L}.dat"
        arch_m = in_dir / f"Magneti_L{L}.dat"
        if not (arch_e.exists() and arch_m.exists()):
            print(f"[AVISO] No se encontraron archivos para L={L}")
            continue

        datos_e = np.loadtxt(arch_e, comments="#")
        datos_m = np.loadtxt(arch_m, comments="#")

        T = datos_e[:, 0]
        etiqueta = rf"$L = {L}$"
        axes[0, 0].plot(T, datos_e[:, 1], ".-", markersize=3, color=color, label=etiqueta)
        axes[0, 1].plot(T, datos_e[:, 3], ".-", markersize=3, color=color)
        axes[1, 0].plot(T, datos_m[:, 1], ".-", markersize=3, color=color)
        axes[1, 1].plot(T, datos_m[:, 3], ".-", markersize=3, color=color)

    for i, ax in enumerate(axes.flat):
        ax.axvline(TC_ONSAGER, color="red", linestyle="--", linewidth=1.2, alpha=0.8,
                   label=LABEL_TC if i == 0 else None)

    axes[0, 0].set_ylabel(r"$\langle e \rangle\;[J]$")
    axes[0, 1].set_ylabel(r"$c_V\;[k_B]$")
    axes[1, 0].set_ylabel(r"$\langle |m| \rangle$")
    axes[1, 1].set_ylabel(r"$\chi\;[1/J]$")
    axes[1, 0].set_xlabel(r"$T\;[J/k_B]$")
    axes[1, 1].set_xlabel(r"$T\;[J/k_B]$")
    axes[0, 0].legend(loc="upper left")

    fig.tight_layout()
    guardar_figura(fig, out_dir, "fig4_tamano_finito")


def main():
    parser = argparse.ArgumentParser(description="Generador de gráficas para Modelo de Ising 2D")
    parser.add_argument("--input-dir", type=Path, default=Path("output"), help="Directorio con archivos .dat")
    parser.add_argument("--output-dir", type=Path, default=Path("output/figuras"), help="Directorio de salida para gráficas")
    args = parser.parse_args()

    args.output_dir.mkdir(parents=True, exist_ok=True)
    configurar_estilo()

    print(f"Leyendo datos desde: {args.input_dir.resolve()}")
    graficar_termalizacion_condiciones(args.input_dir, args.output_dir)
    graficar_termalizacion_tamano(args.input_dir, args.output_dir)
    graficar_panel_principal(args.input_dir, args.output_dir, L_ref=40)
    graficar_tamano_finito(args.input_dir, args.output_dir)
    print("Proceso de graficado completado correctamente.")


if __name__ == "__main__":
    main()