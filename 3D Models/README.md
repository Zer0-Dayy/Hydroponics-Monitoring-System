# 3D Models

The 17 STL files cover the controller PCB enclosure and the separate sensor
housing. The assembly guides list the parts and explain how to prepare and
dry-fit them.

| Assembly | Contents |
| --- | --- |
| [PCB Cover](PCB%20Cover/README.md) | Lower shell with board supports and mounting feet, plus an upper shell with access openings. |
| [Sensor Holder](Sensor%20Holder/README.md) | Case body and lid, four pairs of cable plates, four sensor mounts, and a pH calibration plug. |

## Enclosure Previews

![CAD render of both controller enclosure shells](../Documentation/Images/PCB%20Cover%20CAD.png)

*Controller enclosure with the lower shell and upper cover.*

![CAD render of the sensor case body, lid, inserts, and probe mounts](../Documentation/Images/Sensor%20Holder%20CAD.png)

*Sensor housing with the lid, cable plates, and probe mounts.*

## Printing And Fit

Import the STL files at 100% scale in millimetres. To inspect an assembly,
load its parts together and retain the original coordinates. For printing,
place and orient each part on the build plate in the slicer. Check the
bounding box, support needs, and layer preview for each part.

Review the sensor body's inner corners in the slicer and follow the
[sensor case mesh check](Sensor%20Holder/README.md#mesh-check). Dry-fit the
printed parts and electronics before assembly.

[PCB design and port map](../PCB%20Design/README.md#connections-and-power)
