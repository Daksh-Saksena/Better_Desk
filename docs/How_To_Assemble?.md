# How to Assemble BetterDesk

## 1. What are we building?

BetterDesk has 5 main pieces:

1. Programmable moving part, a 10x10 grid of 100 balls that can move objects around.
2. Motor + rod system, motors spin rods which transfer motion through the mechanical cells.
3. AI/cv system, two cams + software.
4. Projection system, custom projector.
5. Control panel, a Arduino small touchscreen interface.

The Pi 5 is the main computer for everything, some microcontrollers (mostly esps and a nano) handle some specific system things.

The imp part is to get 1 cell working first. There is no point assembling 100 cells and then discovering that the ball aint correct size or denting or some other random issue.

---

# 2. Mechanical surface

## 2.1 Prepare the grid

Build the huge extrusion frame according to the CAD model using the 10x10 mm aluminium extrusions and L joints. Assemble the bottom frame and vertical beams first, leaving the top frame layer open so the mechanical units can be installed also as one u install the top units it becomes competely rigid and really hard to unscrew anything. also its easy to write this in 2 lines, but this will take a solid 5-6 hours of work, cus its around 8k screws so..............

The final surface has 100 cells, with ONE ball in each cell.

Each cell assembly should have:

- 1 ball
- 1 Spring
- Pneumatic cylinder underneath the ball
- Acrylic housing
- All the 3Dp stuff
- Tubing connections

Build the individual mechanical units and slide/drop them into their respective frame positions.

Do the same for the springs: install 1 spring per active cell and keep the remaining springs as spares (cus ur gonna break a lot).

Once the units are installed, attach the top frame layer. The transparent acrylic top plate has circular cutouts aligned with the balls, while the aluminium extrusion frame provides the structural support.

Use the CAD dimensions as the source of truth for spacing and alignment ( i hope eshants measurements are accurate)

## 2.2 Install the rods

Each cell has rods arranged around its ball, we chose 6mm ms rods, cus its cheap.

These are arranged in opposing pairs. 1 rod in each pair is motor driven, while the other rotates freely on a bearing. Together, they grip the ball and transfer motion through the mechanism.

Fit the rods and their supports acc to CAD, making sure the rods line up properly with the balls.

Before doing the whole surface, get 1 cell working first. Make sure the rods spin properly, the ball moves properly and the spring returns everything to its position. (ik i sound like a broken clock repeating the same stuff over and over again but it is REALLY imp)

## 2.3 Motors

Mount the motors to the frame and connect them to the rods.

The motor system rotates the driven rods, which grip the balls and allow them to transfer movement to objects on the desk.

Connect the motor drivers and ESP32 boards acc to the wiring diagram (ignore that its made in Canva).

---

# 3. Pneumatic system / piping system (adapted from eshants jorunals)

SO THIS IS divided into 2 main parts, the pneumatic thingabob and the piping madness.

The pneumatic cylinders sit underneath the balls and move them vertically, allowing them to engage with the rod mechanism.

For the piping madness, were printing 2 way into 1 way connectors which basically connect 1 X and 1 Y pipe.

SO now u do this for all 10 X + 10 Y pipes -> 20 pipes and then u have a XnY grid!

Install the pumps at the ends of the pipes and route the tubing through the relevant parts of the mechanism. The horizontal X Y manifold pipes sit underneath the desk and are supported by the frame.

Connect the pressure sensors to the pneumatic sections and make sure the tubing connections are secure.

---

# 4. Main electronics

The Pi 5 is the main computer for BetterDesk.

It handles the overall software, AI system, vision system and talks to all the diff parts.

The ESP32 boards handle the motor and pneumatic control side.

Connect the Pi, ESPs and motor drivers acc to the wiring diagram, PLEASE follow the wiring diagram, i sweated it for like 3 hours in canva (also it looks really nice RIGHT)

---

# 5. AI and vision system

Mount any phone camera or tablet camera or any other camera so they can see the whole workspace.

Calibrate the cameras together so the software can understand the workspace in 3D.

Place four ArUco markers around the corners of the workspace. These will give the software a reference for where objects are.

OR

u be an idiot like me and u manually take 50 pics for calibration EVERY TIME using some random ass python library

The software uses:

- Stereo camera calibration
- YOLOv11 <- the GOAT
- ArUco markers
- GPT-4o <- stinky (grok better /j)
- Whisper
- ElevenLabs

Once the software knows where objects are, those positions can also be used by the projector to show boxes, arrows, labels, instructions, guides, yt shorts ANYTHING.

---

# 6. Projector

The projector is built around a 50W COB LED.

The optical setup is:

LED -> condenser lens -> LCD -> collector lens -> projector lens

The LCD is taken from an Eshant's stinky farty old broken tablet and used without its original backlight.

## 6.1 LED and cooling

Mount the LED onto the aluminium cooling assembly (get it from ur uncle or js bend the metal with ur bare hands) and attach the CPU cooler.

The 50W LED produces a SHI TON of heat, so make sure the cooling system is properly mounted before running it.

## 6.2 LCD and lenses

Install the tablet LCD into its mount.

Current lenses:

- 100 mm diameter, 200 mm focal length collector lens
- 75 mm diameter, 100 mm focal length projector lens
- 100 mm diameter, 100 mm focal length condenser lens

Use the CAD dimensions for the exact spacing.

## 6.3 Projector mount

Mount the projector onto the adjustable mechanism.

The current design uses a ratchet and pawl mechanism to hold the projector angle. The optical assembly can then be adjusted to get the image aligned with the workspace.

---

# 7. Control panel

The control panel is another thing i scrapped and saved 0.00001$

It uses:

- Arduino Uno
- Ender 3 LCD (if u dont have this, uh get a normal LCD of similar size and adjust CAD accordingly)
- 3.5 inch 4 wire resistive touchscreen
- TSC2046 touch controller (needed for the above)

Mount the touchscreen on the 3dp part by sliding it in,  put the ender display from below and push it so it fits snug, then connect the touch ribbon cable to thetouch controller to the Arduino and the ender display to the arduino according to the wiring diagram, connect the arduino to the pi with any cable, (USB works)

The Arduino handles the control panel and communicates with the Pi.

---

# 8. Final assembly

Once the individual parts work:

1. Assemble the bottom aluminium extrusion frame and vertical beams with the L-joints.
2. Build the individual mechanical units and install them into the frame.
3. scream at eshants face
4. Attach the top frame layer.
5. Install the rods and their supports.
6. Install the pumps, pipes, tubing and pressure sensors underneath the desk.
7. Connect the ESP32 motor and pneumatic control system.
8. Connect the  Pi 5 and the rest of the electronics.
9. Install the cameras and ArUco markers.
10. Assemble and mount the projector.
11. Add the control panel.
12. Install the acrylic panels after the electronics are in place.
13. Run the software, calibrate the workspace and test the complete 10x10 grid.
