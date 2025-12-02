# Metal-Oxide Interface Layer Feature

## Overview

This feature adds an explicit interface layer between the metal electrode and oxide in the memristor simulation. The interface layer allows for more accurate modeling of the metal-oxide junction and provides control over device variability through interface properties.

## Motivation

In real memristor devices, the metal-oxide interface is not ideal. There is typically:
- A native oxide or defect-rich layer at the interface
- Different dielectric properties near the interface compared to bulk oxide
- Interface traps and defects that affect conduction
- Variations in interface properties that contribute to device-to-device variability

This interface layer implementation allows researchers to:
1. Model more realistic device physics
2. Study the impact of interface quality on device performance
3. Investigate variability sources in memristor arrays
4. Optimize interface engineering for better device characteristics

## Parameters

The following parameters have been added to control the interface layer properties:

### Basic Control
- **`interface_enable`** (default: 0)
  - Enable/disable interface layer feature
  - 0 = disabled (backward compatible with existing simulations)
  - 1 = enabled

### Interface Geometry
- **`interface_thickness1`** (default: 1, units: lattice units)
  - Thickness of top electrode interface layer
  - Typical values: 1-3 lattice units (0.5-1.5 nm)

- **`interface_thickness2`** (default: 1, units: lattice units)
  - Thickness of bottom electrode interface layer
  - Can be different from top interface for asymmetric devices

### Electrical Properties
- **`interface_K1`** (default: 10)
  - Dielectric constant of top interface layer
  - Typically lower than bulk oxide (e.g., 10 vs 25 for HfO2)

- **`interface_K2`** (default: 10)
  - Dielectric constant of bottom interface layer
  - Models different oxide quality at each electrode

- **`interface_trap_density1`** (default: 1e26, units: m^-3)
  - Trap density in top interface layer
  - Higher values increase interface conductivity
  - Typical range: 1e25 - 1e28 m^-3

- **`interface_trap_density2`** (default: 1e26, units: m^-3)
  - Trap density in bottom interface layer

- **`interface_barrier1`** (default: 0.5, units: eV)
  - Additional barrier height at top interface
  - Adds to Schottky barrier (phi_sb1)
  - Models interface defect states

- **`interface_barrier2`** (default: 0.5, units: eV)
  - Additional barrier height at bottom interface
  - Adds to Schottky barrier (phi_sb2)

### Variability Control
- **`interface_variability`** (default: 0.0, range: 0-1)
  - Interface barrier variability factor
  - 0 = no variability (deterministic)
  - 0.1 = ±10% variation in effective barrier
  - 0.3 = ±30% variation (high variability)
  - Used to model device-to-device and cycle-to-cycle variations

- **`interface_defect_energy`** (default: 0.1, units: eV)
  - Interface defect formation energy
  - Reserved for future implementation of interface defect dynamics

## Physical Implementation

### Potential Distribution

When interface layer is enabled, the potential distribution is calculated using a capacitive voltage divider model:

```
Metal1 | Interface1 | Bulk Oxide | Interface2 | Metal2
```

The voltage drop across each region is proportional to its capacitance:
- C_interface = K_interface / thickness_interface
- C_bulk = K_bulk / thickness_bulk

This creates realistic electric field enhancement in low-k interface layers.

### Current Conduction

The interface layer affects current through multiple mechanisms:

1. **Tunneling Current**
   - Effective tunnel gap = oxide gap + interface_thickness
   - Effective barrier = phi_sb + interface_barrier

2. **Trap-Assisted Conduction**
   - Interface resistance depends on trap_density
   - Higher trap density → lower interface resistance

3. **Variability**
   - Random variation in effective barrier for each current calculation
   - Models interface roughness and defect distribution

## Usage Examples

### Example 1: TaOx with Pt/Ti Electrodes

```
# Enable interface layer
interface_enable            1

# Pt top electrode: high work function, thin interface
interface_thickness1        1
interface_K1               12
interface_trap_density1     5e25
interface_barrier1          0.3

# Ti bottom electrode: low work function, thicker native oxide
interface_thickness2        2
interface_K2               8
interface_trap_density2     1e27
interface_barrier2          0.6

# Add 10% variability
interface_variability       0.1
```

### Example 2: HfO2 with Symmetric TiN Electrodes

```
# Enable interface layer
interface_enable            1

# Symmetric interface layers
interface_thickness1        1
interface_thickness2        1
interface_K1               15
interface_K2               15
interface_trap_density1     1e26
interface_trap_density2     1e26
interface_barrier1          0.4
interface_barrier2          0.4

# Low variability for uniform TiN
interface_variability       0.05
```

### Example 3: Study Interface Quality Impact

To study how interface quality affects device performance:

```
# Poor interface (high defects, low k)
interface_K1               8
interface_trap_density1     1e28
interface_barrier1          0.7

# Good interface (low defects, higher k)
interface_K1               18
interface_trap_density1     5e25
interface_barrier1          0.3
```

## Expected Effects

### On Forming Process
- Thicker interface → higher forming voltage
- Lower interface K → higher electric field at interface
- Higher trap density → easier initial conduction

### On Switching Behavior
- Interface barrier affects SET/RESET voltages
- Interface resistance contributes to device resistance
- Variability creates cycle-to-cycle variations in switching

### On I-V Characteristics
- Additional voltage drop across interface layers
- Modified tunneling current at low voltages
- Interface trap conduction at high fields

## Backward Compatibility

The feature is fully backward compatible:
- Default `interface_enable = 0` disables all interface effects
- Existing PARA files work without modification
- When disabled, simulation behaves exactly as before

## Implementation Details

### Modified Files
1. **`src/parameter.h`** (lines 56-67)
   - Added 11 new interface layer parameters

2. **`src/calculation.cpp`** - `Calculate_elecfield()` (lines 51-90)
   - Modified potential distribution with interface capacitors
   - Three-region voltage divider model

3. **`src/calculation.cpp`** - `Calculate_Current()` (lines 388-457)
   - Added interface barrier to effective Schottky barrier
   - Interface resistance from trap density
   - Variability through random barrier modulation

### Physics Validation
The implementation is based on:
- Capacitive voltage divider for dielectric stacks
- WKB tunneling through composite barriers
- Trap-assisted conduction in defective oxides
- Standard models for interface physics in MIM structures

## Future Enhancements

Potential future additions:
1. Z-dependent interface defect density profiles
2. Interface trap dynamics (capture/emission)
3. Interface roughness scattering
4. Temperature-dependent interface properties
5. Interface defect generation during operation

## References

For physical background on metal-oxide interfaces in memristors:
- Waser et al., "Redox-Based Resistive Switching Memories", Adv. Mater. (2009)
- Lanza et al., "Recommended Methods to Study Resistive Switching Devices", Adv. Electron. Mater. (2019)
- Interface engineering papers for specific metal/oxide combinations

## Contact

For questions or suggestions about this feature, please open an issue in the repository.
