# 3D Models

The STL files cover two assemblies. [PCB Cover](PCB%20Cover/) holds the upper shell for the controller PCB enclosure. [Sensor Holder](Sensor%20Holder/) holds the sensor case, cable plates, probe mounts, and calibration plug.

## PCB Cover

| Model | Purpose | Bounding box (mm) |
| --- | --- | --- |
| [Upper PCB Cover](PCB%20Cover/Upper%20PCB%20Cover.stl) | Upper shell for the controller PCB enclosure, with openings for controls and connections. | 195.3 × 98.3 × 24.5 |

The controller enclosure pairs this upper shell with the original lower shell. Use the original CAD export for the lower shell and place it in this folder as `Lower PCB Cover.stl` when available. Dry-fit both shells around the board and check clearance for the USB-C plugs, buttons, and wiring. [PCB port and LED map](../PCB%20Design/Documentation/Port%20And%20LED%20Map.pdf)

## Sensor Holder

The sensor case and fittings retain their original assembly coordinates.

| Model | Purpose | Bounding box (mm) |
| --- | --- | --- |
| [Sensor Case Body](Sensor%20Holder/Sensor%20Case%20Body.stl) | Main sensor housing with mounting feet and openings for the cable plates. | 180 × 157.2 × 56 |
| [Sensor Case Lid](Sensor%20Holder/Sensor%20Case%20Lid.stl) | Labelled top lid for the sensor case. | 184.6 × 114.6 × 9 |

### Cable Plates

Each opening in the sensor case uses a matching pair of small inserts. The dry and vented PCB plate pairs fit around the cable connections to the controller.

| Opening | Lower piece | Upper piece |
| --- | --- | --- |
| Dry PCB connection | [Lower Dry PCB Plate](Sensor%20Holder/Lower%20Dry%20PCB%20Plate.stl) | [Upper Dry PCB Plate](Sensor%20Holder/Upper%20Dry%20PCB%20Plate.stl) |
| Vented PCB connection | [Lower Vented PCB Plate](Sensor%20Holder/Lower%20Vented%20PCB%20Plate.stl) | [Upper Vented PCB Plate](Sensor%20Holder/Upper%20Vented%20PCB%20Plate.stl) |
| pH BNC | [Lower pH BNC Plate](Sensor%20Holder/Lower%20pH%20BNC%20Plate.stl) | [Upper pH BNC Plate](Sensor%20Holder/Upper%20pH%20BNC%20Plate.stl) |
| TDS | [Lower TDS Plate](Sensor%20Holder/Lower%20TDS%20Plate.stl) | [Upper TDS Plate](Sensor%20Holder/Upper%20TDS%20Plate.stl) |

### Sensor Mounts And Accessories

| Model | Purpose |
| --- | --- |
| [pH Probe Holder](Sensor%20Holder/pH%20Probe%20Holder.stl) | Mount for the pH probe. |
| [pH Calibration Plug](Sensor%20Holder/pH%20Calibration%20Plug.stl) | Removable plug for the lid's calibration opening. |
| [TDS Probe Clip](Sensor%20Holder/TDS%20Probe%20Clip.stl) | Clip for the TDS probe. |
| [DS18B20 Holder](Sensor%20Holder/DS18B20%20Holder.stl) | Holder for the water-temperature probe. |
| [HC-SR04 Bracket](Sensor%20Holder/HC-SR04%20Bracket.stl) | Bracket for the ultrasonic distance sensor. |

## Printing And Fit

1. Import the STL files at 100% scale in millimetres. Check the bounding boxes against your printer's build area.
2. To view the sensor case assembled in CAD, import its parts together and keep their original coordinates. For printing, orient each part on the build plate in your slicer.
3. Inspect the case body's inner corners in the slicer's layer preview. The original STL has eight non-manifold edges there, where four triangles share an edge. If the slicer flags the body, use its mesh repair and check the corner walls and mounting features in the resulting toolpath.
4. Dry-fit the plate pairs, mounts, calibration plug, and lid before installing the electronics.
