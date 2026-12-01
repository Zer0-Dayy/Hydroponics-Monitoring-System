# Sensor Holder

The sensor housing provides compartments for interface electronics, paired
cable plates, and external mounts for the pH, TDS, temperature, and
ultrasonic sensors. The lid includes a removable calibration plug.

![CAD render of the sensor case with the lid removed and the cable plates and mounts in position](../../Documentation/Images/Sensor%20Holder%20CAD.png)

*Technical view rendered from the supplied STLs in their assembly positions,
with the lid set aside.*

## Body And Lid

Dimensions are bounding boxes measured from the STLs in millimetres.

| Part | Purpose | X × Y × Z |
| --- | --- | ---: |
| [Sensor Case Body](Sensor%20Case%20Body.stl) | Housing with mounting feet, compartments, standoffs, and cable plate slots | 180 × 157.16 × 56 |
| [Sensor Case Lid](Sensor%20Case%20Lid.stl) | Top cover with recessed markings and a calibration opening | 184.6 × 114.6 × 9 |

## Cable Plates

Each port uses a matching lower and upper insert.

| Port | Lower Insert | Upper Insert |
| --- | --- | --- |
| Dry PCB | [Lower Dry PCB Plate](Lower%20Dry%20PCB%20Plate.stl) | [Upper Dry PCB Plate](Upper%20Dry%20PCB%20Plate.stl) |
| Vented PCB | [Lower Vented PCB Plate](Lower%20Vented%20PCB%20Plate.stl) | [Upper Vented PCB Plate](Upper%20Vented%20PCB%20Plate.stl) |
| pH BNC | [Lower pH BNC Plate](Lower%20pH%20BNC%20Plate.stl) | [Upper pH BNC Plate](Upper%20pH%20BNC%20Plate.stl) |
| TDS | [Lower TDS Plate](Lower%20TDS%20Plate.stl) | [Upper TDS Plate](Upper%20TDS%20Plate.stl) |

## Mounts And Accessories

| Part | Purpose |
| --- | --- |
| [pH Probe Holder](pH%20Probe%20Holder.stl) | Holds the pH probe on the outside of the housing. |
| [TDS Probe Clip](TDS%20Probe%20Clip.stl) | Holds the TDS probe. |
| [DS18B20 Holder](DS18B20%20Holder.stl) | Holds the water-temperature probe. |
| [HC-SR04 Bracket](HC-SR04%20Bracket.stl) | Carries the ultrasonic distance sensor. |
| [pH Calibration Plug](pH%20Calibration%20Plug.stl) | Closes the removable calibration opening in the lid. |

## Print Preparation

Import at 100% scale in millimetres. Start with the case body upright and
its mounting feet on the build plate. Preview the lid with its outer face
down and inspect the opening and recessed markings. Orient each insert and
bracket separately and check the retention features in the layer preview.

### Mesh Check

The original body STL has eight non-manifold edges at its inner corners,
where four triangles share an edge. If your slicer flags the mesh, use its
repair function and inspect the repaired corner walls, plate slots, and
mounting features in the resulting toolpath.

## Dry Fit

1. Match the four cable plate pairs to their openings and check that they
   seat fully.
2. Fit the mounts and calibration plug, then check the lid alignment.
3. Place the unpowered boards and probes. Check that the BNC connection,
   probe leads, and ultrasonic module clear their openings and holders.
4. Fit the lid with the leads routed. Check for pinched wiring and make
   sure the calibration plug remains removable.

![Numbered CAD view identifying pH and TDS interface mounts, sensor compartments, and the DS18B20 and HC-SR04 holders](../../Documentation/Images/Sensor%20Holder%20Assembly.png)

*Mounting reference from the case STLs and lid markings. Use the dry-fit
steps above to verify module clearance and cable routing with your parts.*

[Sensor measurements and power](../../README.md#measurements-and-power) ·
[Probe calibration](../../BluetoothControlApp/Readme.md#calibrate-a-probe)
