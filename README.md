# rain-triboelectric-eds-solar
TriboShield Solar: Dual-mode PTFE–copper PV overlay for monsoon raindrop energy harvesting (DEG) and waterless electrostatic laterite dust removal (EDS). IDEABOX laboratory prototype concept (UN SDG 7 &amp; 13) tailored for Kerala rooftop solar.
# Rain-Triboelectric & Electrostatic Solar Overlay: Dual-Mode All-Weather PV Surface

> **Hydrophobic PTFE–Copper Micro-Grid for Monsoon Raindrop Energy Harvesting & Waterless Electrostatic Laterite Dust Removal**

![Project Status](https://img.shields.io/badge/Status-Laboratory%20Prototype%20Concept-blue)
![UN SDG](https://img.shields.io/badge/UN%20SDG-7%20%7C%2013-green)
![Institution](https://img.shields.io/badge/SSM%20Polytechnic%20College-Tirur%2C%20Kerala-orange)
![Est. BOM](https://img.shields.io/badge/Est.%20BOM-%E2%82%B91%2C750-brightgreen)

**Proposer:** Fidha PP (Diploma in Electrical & Electronics Engineering)  
**Institution:** SSM Polytechnic College, Tirur, Kerala  
**Target Context:** Kerala Rooftop & Microgrid PV  

---

## 📊 Key Design Targets

| Metric | Target |
| :--- | :--- |
| **Estimated Prototype BOM** | **₹1,750** (10 W PV Benchtop Model) |
| **Dry-Season Dust Removal** | **> 80%** dust cleared in 15 s |
| **Raindrop Energy Pulse** | **15–45 V** open-circuit per droplet |
| **Optical Transparency** | **> 88%** solar transmission |
| **Cleaning Water Usage** | **Zero Water** (electrostatic mode) |

---

## 1. Problem Statement, Kerala Climate Context & Related Technology

Rooftop solar photovoltaic (PV) installations across Kerala face two opposite seasonal bottlenecks that degrade annual energy yield:

* **Monsoon Generation Slump (June–September):** Four months of dense Southwest and Northeast monsoon cloud cover reduce solar irradiance by **60%–75%**, leaving conventional PV panels largely idle during heavy downpours.
* **Dry-Season Laterite Soiling (December–May):** Fine red laterite soil dust carried by dry coastal and midland winds settles onto inclined modules, cutting optical transmittance and PV output by an estimated **15%–22%**, while summer water scarcity makes manual washing impractical on sloped roofs.

### Dual-Purpose Smart Surface Architecture
Instead of mechanical wipers or water sprinklers, this prototype integrates a transparent hydrophobic **PTFE–copper interdigitated electrode grid** atop PV glass:
* **Rain Mode:** Operates as a **Droplet-Based Electricity Generator (DEG)**.
* **Dry Mode:** Switches to an **Electrodynamic Dust Shield (EDS)**.

### Related Existing Technology
Droplet-based triboelectric generators are an active research area for harvesting electrical pulses from water droplets striking hydrophobic polymers (*Nature*, 2020; *Nano Energy*, 2024). Separately, Electrodynamic Dust Shield (EDS) systems have been investigated for waterless PV cleaning using alternating electric fields, including an outdoor PV field study in Doha, Qatar and aerospace/terrestrial designs (US Patent `US12269071B2`).

This proposal adapts both established principles into a single low-cost (**₹1,750**) laboratory benchtop model tailored to Kerala's monsoon and laterite-soiling conditions. It is presented as an experimental concept requiring laboratory validation rather than a field-ready commercial product.

---

## 2. Physical Mechanisms & Governing Equations

### Monsoon Mode — Solid-Liquid Contact Electrification (DEG)
Polytetrafluoroethylene (PTFE) is strongly electronegative and traps surface negative charges when struck by falling raindrops. As each droplet spreads across the PTFE film and bridges the underlying copper strip, electrostatic induction drives a high-voltage transient pulse (**15–45 V** open-circuit target) through an ultrafast rectifier bridge (`UF4007`) into a storage capacitor.

### Summer Mode — Travelling Electrostatic Wave (EDS)
Applying a low-frequency (**10–20 Hz**), high-voltage, current-limited pulsed potential across alternating interdigitated copper strips creates a non-uniform electric field ($\mathbf{E}$). Charged and polarized laterite dust particles experience combined Coulomb and dielectrophoretic lift forces that overcome van der Waals adhesion and roll off the **30° inclined** hydrophobic surface.

### Governing Equations

* **Combined Coulomb & Dielectrophoretic Dust Lift Force:**
  $$F_{\text{EDS}} = q\mathbf{E} + 2\pi \varepsilon_m r^3 \text{Re}[K(\omega)] \nabla |\mathbf{E}|^2$$

* **Capacitor Energy Stored per Raindrop Event:**
  $$E_{\text{droplet}} = \frac{1}{2} C_{\text{storage}} \left(V_{\text{final}}^2 - V_{\text{initial}}^2\right)$$

---

## 3. Weather-Adaptive Dual-Mode Switching & Benchtop Schematic

An optical rain sensor and Light-Dependent Resistor (LDR) control a **5 V Double-Pole Double-Throw (DPDT) relay**, providing complete electrical isolation between the high-voltage dust-repel generator and the low-voltage rainwater rectifier.

### Weather-Adaptive Dual-Mode Switching Flowchart (DPDT Isolated)

```mermaid
flowchart LR
    A[1. Weather Sense<br/>Optical Rain Sensor<br/>& LDR Solar Check] --> B{Rain<br/>Active?}
    B -- YES (Monsoon) --> C[Monsoon DEG Harvest Mode<br/>UF4007 Bridge → 400 V Cap → Pulse LED]
    B -- NO (Dry Season) --> D[Summer EDS Dust-Repel Mode<br/>15 Hz HV Electrostatic Wave Clears Dust]
    C --> E[All-Weather PV<br/>365-Day Yield<br/>& Self-Cleaning]
    D --> E
