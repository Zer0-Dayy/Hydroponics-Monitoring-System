# Verdyra PCB cover

These two pieces fit around the Rev 2.0 controller board. The lower shell
supports the board at its four mounting holes. The lid leaves room to
reach the buttons and plug in the USB-C cables.

![Lower shell with mounting feet and the matching lid with access openings](../../Documentation/Images/PCB%20Cover%20CAD.png)

## Parts and dimensions

The sizes below include each part's outermost features. The lower shell
is longer because its mounting feet extend past the lid. Check that your
printer has room for the **226.5 mm** base before you start.

| STL file | What it does | X × Y × Z (mm) |
| --- | --- | ---: |
| [Lower PCB cover](Lower%20PCB%20Cover.stl) | Holds the board and provides mounting feet | 226.5 × 98.3 × 12.5 |
| [Upper PCB cover](Upper%20PCB%20Cover.stl) | Covers the board and leaves the ports and buttons accessible | 195.3 × 98.3 × 24.5 |

## Print preparation

Import both files in millimetres at 100% scale. For a preview in CAD, keep
the original coordinates so you can see how the parts line up.

In your slicer, place the flat outside face of the base on the build plate.
For the lid, try the top face down first. Preview the layers around the
openings and recesses. Compare both orientations if supports would leave
rough edges where a plug needs to fit.

## Dry fit

Keep the board unpowered while you try the pieces together. Use this
drawing to find the mounting posts and the two USB-C sockets.

![Rev 2.0 board in the lower shell with a mounting hole, J1 data and J3 power marked](../../Documentation/Images/PCB%20Cover%20Assembly.png)

1. Rest the board on the supports. Check that all four mounting holes
   line up and that the board sits flat without forcing it.
2. Lay the cables along their intended routes. Set the lid in place and
   check that it clears the tallest components and the board edges.
3. Check that you can press **BOOT** and **RST** and reach **J1** (data)
   and **J3** (external 5 V). Try the plugs you'll use, with the cables
   disconnected at the other end. A wide plug can catch on the lid even
   when the socket lines up.
4. Check for trapped wires around the seam. Compare the openings with the
   [Rev 2.0 port map](../../PCB%20Design/Documentation/Port%20And%20LED%20Map.pdf)
   before you connect power.

[All 3D models](../README.md) · [Back to Verdyra](../../README.md)
