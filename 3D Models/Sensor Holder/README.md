# Verdyra sensor holder

The sensor case keeps the small circuit boards together and holds the
probes on the outside. The plug in the lid gives you access for pH
calibration. Before printing the body, check the
[inner corners in your slicer](#mesh-check).

![Sensor case with the lid set aside and the cable plates and mounts in position](../../Documentation/Images/Sensor%20Holder%20CAD.png)

## Body and lid

These are the outside dimensions of each STL, including protruding parts.
Compare them with the sizes shown in your slicer.

| STL file | What to look for | X × Y × Z (mm) |
| --- | --- | ---: |
| [Sensor case body](Sensor%20Case%20Body.stl) | Mounting feet, compartments, board supports and slots for the cable plates | 180 × 157.16 × 56 |
| [Sensor case lid](Sensor%20Case%20Lid.stl) | Recessed labels and the calibration opening | 184.6 × 114.6 × 9 |

## Cable plates

Each cable opening takes two pieces. Keep the upper and lower parts from
each row together as you take them off the printer. The pH opening fits
the round connector on the probe cable, called a BNC connector.

| Opening | Lower piece | Upper piece |
| --- | --- | --- |
| Dry PCB | [Lower dry PCB plate](Lower%20Dry%20PCB%20Plate.stl) | [Upper dry PCB plate](Upper%20Dry%20PCB%20Plate.stl) |
| Vented PCB | [Lower vented PCB plate](Lower%20Vented%20PCB%20Plate.stl) | [Upper vented PCB plate](Upper%20Vented%20PCB%20Plate.stl) |
| pH BNC | [Lower pH BNC plate](Lower%20pH%20BNC%20Plate.stl) | [Upper pH BNC plate](Upper%20pH%20BNC%20Plate.stl) |
| TDS | [Lower TDS plate](Lower%20TDS%20Plate.stl) | [Upper TDS plate](Upper%20TDS%20Plate.stl) |

## Mounts and accessories

| STL file | Where it goes |
| --- | --- |
| [pH probe holder](pH%20Probe%20Holder.stl) | Holds the pH probe outside the case. |
| [TDS probe clip](TDS%20Probe%20Clip.stl) | Holds the probe that estimates total dissolved solids (TDS). |
| [DS18B20 holder](DS18B20%20Holder.stl) | Holds the water temperature probe. |
| [HC-SR04 bracket](HC-SR04%20Bracket.stl) | Supports the ultrasonic sensor that measures the gap above the water. |
| [pH calibration plug](pH%20Calibration%20Plug.stl) | Closes the access opening in the lid. Keep it removable. |

## Print preparation

Import the STLs in millimetres at 100% scale. Start with the body upright,
feet on the build plate. Preview the lid with its outside face down and
check the recessed labels and opening. Orient each clip, plate and bracket
separately so you can inspect the small features that hold it in place.

### Mesh check

Your slicer may flag **eight non-manifold edges** in the case body. An STL
describes a surface with triangles. At these inner corners, four triangles
meet along one edge, which can confuse the slicer about where a wall ends.

If you see a warning, run the slicer's repair tool on a copy. Step through
the layers around the corners. Check that the walls are continuous, the
plate slots are open and the board supports are still there before printing.

## Dry fit

Use the numbered drawing to match the boards and mounts to their positions.
Keep the electronics unpowered for this check.

![Numbered positions for pH and TDS boards, sensor compartments, temperature probe and ultrasonic sensor](../../Documentation/Images/Sensor%20Holder%20Assembly.png)

1. Slide the four pairs of cable plates into their openings. Each pair
   should sit fully in its slot.
2. Fit the probe mounts and calibration plug. Try the lid before adding
   electronics so you can spot any issues with the printed parts alone.
3. Place the boards and probes. Check that the BNC connector, probe leads
   and ultrasonic sensor have room in their openings.
4. Route the leads and close the lid again. If the lid now lifts on one
   side, check for a trapped cable. Make sure you can still remove the plug.

[Sensor measurements and power](../../README.md#measurements-and-power) ·
[Probe calibration](../../BluetoothControlApp/Readme.md#calibrate-a-probe) ·
[All 3D models](../README.md)
