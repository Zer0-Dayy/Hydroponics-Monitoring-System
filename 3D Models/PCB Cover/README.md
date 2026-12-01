# PCB Cover

The two-piece enclosure houses the Rev 2.0 controller PCB. The lower shell
provides board supports and mounting feet. The upper shell provides access
to the board's controls and connections.

![CAD render of the empty lower shell and upper cover, shown apart](../../Documentation/Images/PCB%20Cover%20CAD.png)

*Technical view rendered from the two supplied STLs.*

## Parts And Dimensions

Dimensions are bounding boxes measured from the STLs in millimetres.

| Part | Purpose | X × Y × Z |
| --- | --- | ---: |
| [Lower PCB Cover](Lower%20PCB%20Cover.stl) | Base, PCB supports, and mounting feet | 226.5 × 98.3 × 12.5 |
| [Upper PCB Cover](Upper%20PCB%20Cover.stl) | Lid with openings for ports and service controls | 195.3 × 98.3 × 24.5 |

## Print Preparation

Import at 100% scale in millimetres. Start with the lower shell's flat outer
face on the build plate. For the upper shell, preview the top face down and
check whether your slicer requires supports for the openings and recessed
features. Compare both orientations if surface finish or connector clearance
is critical. Keep the original STL coordinates when inspecting the assembly
in CAD.

## Dry Fit

1. Check that the four PCB mounting holes align with the lower shell
   supports. The nominal hole positions align in the design files.
2. Place the unpowered PCB on the supports. Check the clearance for the
   board edges, taller components, and cable exits.
3. Fit the upper cover and check that BOOT, RST, J1 USB-C data, and J3 USB-C
   power remain accessible. Test with the actual USB-C plugs and harness you
   intend to use.
4. Confirm the shells close without trapping wires. Use the
   [Rev 2.0 port map](../../PCB%20Design/Documentation/Port%20And%20LED%20Map.pdf)
   to verify each opening before connecting anything.

![CAD fit drawing showing the Rev 2.0 PCB layout seated in the lower shell, with J1 and J3 labeled](../../Documentation/Images/PCB%20Cover%20Assembly.png)

*Fit drawing based on the lower shell STL, the Rev 2.0 board outline, and
the KiCad component-side drawing.*
