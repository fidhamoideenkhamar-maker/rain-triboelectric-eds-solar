"""
TriboShield Solar — Experimental Validation & Data Analysis Script
Calculates:
  1. Stored capacitor energy per raindrop event (E = 0.5 * C * (Vf^2 - Vi^2))
  2. Optical transmittance percentage with the PTFE-Cu overlay
  3. Dust-clearance recovery percentage after a 15 s EDS pulse
"""

import csv
from pathlib import Path


def droplet_energy_joules(capacitance_uf: float, v_initial: float, v_final: float) -> float:
    """Return energy stored in the storage capacitor per raindrop event (in Joules)."""
    c_farads = capacitance_uf * 1e-6
    return 0.5 * c_farads * (v_final**2 - v_initial**2)


def optical_transmittance_pct(voc_or_power_bare: float, voc_or_power_overlay: float) -> float:
    """Return relative optical transmission percentage through the PTFE-copper overlay."""
    if voc_or_power_bare <= 0:
        return 0.0
    return (voc_or_power_overlay / voc_or_power_bare) * 100.0


def dust_clearance_pct(dust_mass_initial_g: float, dust_mass_remaining_g: float) -> float:
    """Return percentage of dry laterite dust cleared after a 15 s EDS pulse."""
    if dust_mass_initial_g <= 0:
        return 0.0
    cleared = dust_mass_initial_g - dust_mass_remaining_g
    return max(0.0, min(100.0, (cleared / dust_mass_initial_g) * 100.0))


def run_sample_report(output_csv: str = "sample_validation_results.csv") -> None:
    # Example placeholder lab readings (replace with your measured benchtop data)
    trials = [
        {"trial": 1, "c_uf": 10.0, "v_i": 2.0, "v_f": 28.0, "p_bare_w": 8.5, "p_overlay_w": 7.6, "dust_in_g": 1.00, "dust_rem_g": 0.17},
        {"trial": 2, "c_uf": 10.0, "v_i": 2.5, "v_f": 34.0, "p_bare_w": 8.4, "p_overlay_w": 7.5, "dust_in_g": 1.00, "dust_rem_g": 0.15},
        {"trial": 3, "c_uf": 10.0, "v_i": 1.8, "v_f": 41.0, "p_bare_w": 8.6, "p_overlay_w": 7.7, "dust_in_g": 1.00, "dust_rem_g": 0.18},
    ]

    out_path = Path(output_csv)
    with out_path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow([
            "Trial",
            "Droplet_Energy_mJ",
            "Optical_Transmittance_Pct",
            "Dust_Cleared_Pct",
        ])

        print("Trial | Droplet Energy (mJ) | Transmittance (%) | Dust Cleared (%)")
        print("-" * 66)
        for t in trials:
            e_mj = droplet_energy_joules(t["c_uf"], t["v_i"], t["v_f"]) * 1000.0
            trans = optical_transmittance_pct(t["p_bare_w"], t["p_overlay_w"])
            cleared = dust_clearance_pct(t["dust_in_g"], t["dust_rem_g"])

            writer.writerow([t["trial"], f"{e_mj:.3f}", f"{trans:.2f}", f"{cleared:.2f}"])
            print(f"{t['trial']:>5} | {e_mj:>19.3f} | {trans:>17.2f} | {cleared:>16.2f}")

    print(f"\nSaved summary CSV to: {out_path.resolve()}")


if __name__ == "__main__":
    run_sample_report()
