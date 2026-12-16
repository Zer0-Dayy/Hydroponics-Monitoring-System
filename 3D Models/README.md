# Verdyra 3D models

Verdyra has two separate cases. One holds the controller board. The other
holds the sensor electronics and gives each probe a place to sit. The
17 STL files in this folder describe the shapes of the individual parts.

| If you're building… | Open this guide | Parts |
| --- | --- | --- |
| The controller enclosure | [PCB cover](PCB%20Cover/README.md) | 2 shells |
| The sensor housing | [Sensor holder](Sensor%20Holder/README.md) | Body, lid, 8 cable plates, 4 mounts and a calibration plug |

## Enclosure previews

The lower shell supports the controller board. The openings in the upper
cover let you reach the buttons and connectors.

![Controller enclosure with the lower shell and upper cover separated](../Documentation/Images/PCB%20Cover%20CAD.png)

On the sensor housing, the small plates fit around the cables. Each
opening takes a matching upper and lower piece.

![Sensor housing with the lid set aside, cable plates fitted and probe mounts in place](../Documentation/Images/Sensor%20Holder%20CAD.png)

## Printing and fit

1. **Check the scale.** Import the STLs in millimetres at 100% scale.
   Compare the dimensions in the relevant guide with the sizes in your
   slicer, the program that turns a model into printable layers.
2. **See how the pieces fit.** For a digital preview, load the parts of one
   assembly together and keep their original coordinates.
3. **Prepare the print.** Place and orient each part separately on the
   build plate. Preview the layers around openings, clips and overhangs
   to decide where supports are needed. Read the
   [sensor body mesh check](Sensor%20Holder/README.md#mesh-check) before
   printing that part.
4. **Try a dry fit.** Put the printed pieces and unpowered electronics
   together before fastening anything. Make sure the lids close and the
   cables have room to bend without getting pinched.

[Find the board connectors](../PCB%20Design/README.md#connections-and-power) ·
[Back to Verdyra](../README.md)
