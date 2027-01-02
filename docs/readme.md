REVIEWER NOTE: PLEASE read the clarifcation journal as it contains a lot of clarification

# BetterDesk

A workbench that can **see**, **understand** and **physically interact** with everything on your desk.
---

## What is BetterDesk?

BetterDesk is an interactive workbench designed to make building electronics, robotics, hardware projects, art, etc much easier and more importantly COOLER! ( i mean now there are some boring industrial applications if u scale it up but ehhh)

Instead of just sitting there like a normal desk, BetterDesk knows whats on your workspace using multiple cameras and computer vision. It can identify components, answer questions, guide you through builds, organize your parts and **move objects around the desk itself** using a custom built programmable motion surface.

Its a mix between an electronics workbench, an AI assistant like clawdbot (but tuffer) , a giant programmable trackpad, and a pnp machine but with conveyer built technology for real world objects.

I KNOW IT SOUNDS CONFUSING BUT TRUST ME you'll understand.

---

## Why?

We all have spend a lot of time building electronics projects and somehow always the desk, laptop and brain always jumble up into 1 confusing mess of switching between videos, pin outputs, code and the physical parts randomly getting lost in the jumble of jumper wires u refuse to untangle.

Current AIs can answer questions but they ofc can't actually interact with your physical workspace.

SO after not watching the iron man movie but instead watching a yt short summary about it. I realised...

**What if the desk could become jarvis?** 
not that the desk would start flying or whatever jarvis does. But what if it could see what you're building , help you by showing instructions ON the desk itself and move components for you. 

Instead of opening a krillion browser tabs, the desk should know what you're building, point at the correct components, organize everything automatically and move parts around for you.

---

# 4 main parts:

### 1. The software:

Ok so this is the part that makes the entire project smart. We use 2 cameras -> 1 ipad camera and 1 iphone camera (in reality you would use smaller independant cameras but we dont have budget lol) which can basically see the entire desk area. The 2 cameras are then calibrated together to create a single 3D grid using simple triangulation from calibration. This helps improve depth perception while keeping the images clear.

After getting these pics, we trained a big YOLOv11 model on approximately 4000 pictures of manually annotated electric component pics, by doing this the we find the position of the electric components on the desk as it gives cords relative to the camera visible area. So as we place 4 ArUco markers around the corners with some simple subtraction it knows the exact position. All of this with the image is sent to a GPT4o api call. It identifies whats generally happening and then we pair this with our voice assistant which is just a simple open AI whispr transcriber which sends the text to the same APi call and then the response is said outloud by elevenLabs.

BUT the main thing is since we have the position of the components we can draw bounding boxes around them and then draw boxes arrows and text to where the component should be placed/ already is placed and other instructions. Also i plan to implement a feature such that the AI can look up guides and show part of the website but before that i want the projector working first as it would be much easier to know where/when/how to place the instructions. SO all of this is planned to run on the main raspberry pi 5


UPDATE: WE ALSO ADDED CODE FOR THE ARDUINO , THE STM, THE PI 0 and Pi 5.

---

### 2. The Projector:

The projector is probably one of the weirdest parts of the project. Instead of buying a normal projector (way too expensive ), we're building one completely from scratch. It uses a 50W COB LED as the light source, which is bright enough to project onto roughly a 50cm × 50cm workspace even in a reasonably lit room. Since a 50W LED gets ridiculously hot, it's mounted to an aluminium heatsink with a CPU cooler so nothing melts. The image itself comes from the LCD panel salvaged from an old broken tablet. We literally took the tablet apart, removed the LCD (and removed it from its backlight) and use it as the projector's imaging panel. A Raspberry Pi Zero drives the LCD through a TTL display controller board.

Light from the LED passes through a condenser lens, then through the tablet LCD, before being focused by a collector lens and finally projected using a larger projection lens. Because the projector can't be mounted directly above the desk, the entire optical assembly is mounted on an adjustable mechanism with a ratchet-and-pawl locking system. A stepper motor adjusts distances between the projector and collector lens. Every mount for the lenses, LCD, LED, cooling system and adjustment mechanism is being custom designed in CAD so everything stays aligned while still being as compact (and cheap) as possible. Theres also a linear actuator which changes the angle of the projector lens to be able to focus the image using some random physics principle. It definitely isn't the easiest way to build a projector but it's a lot more fun. 

---

### 3. The Desk:

The desk movement system is THE Most complex part of this project. It uses a 10x10 grid of pp balls. Each ball sits inside an acrylic tube housing and is controlled by a pneumatic cylinder underneath it, which moves it up n down to engage with the drive rods.

Each cell has rods arranged around the ball, made from 6mm mild steel. These are arranged in opposing pairs, with one rod in each pair being motor driven and the other rotating freely on a bearing. They pinch the ball between them to provide enough friction to transfer motion. The motors rotate the rods, allowing the balls to move objects across the desk.

The vertical movement of each ball is controlled using a pneumatic xy grid. There are 10 X and 10 Y  pipes running underneath the rod system. At each intersection, the pressure combination controls the pneumatic cylinder, ie when both directions have the same pressure state, the ball moves up or down, while opp pressure states keep it stationary.

The entire 10x10 mechanism is supported by a  HUGE AND STRONG  10x10 mm aluminium extrusion frame (it costs so much 😭😭😭😭😭) .  The extrusions provide support for EVERYTHING and probably can support the weight of eshant and arpith combined.

---

### 4. The Control Panel:

Ok so for some basic controls like controlling volume and switching between modes. We are going to build a small control panel which will connect directly to the raspberry pi. Its made up of a touch sensor layer + the LCD screen from my ender3 + arduino uno.

---

# How to assemble?

build the main frame acc to CAD using 10x10 aluminium Tslot extrusions and Ljoints. (good luck screwing in like 8000 screws!!) Assemble 1 cell with its 1 ball, 1 spring, pneumatic cylinder, acrylic housing, 3Dp parts and rods (6mm MS) (uh pls dont hurt urself with the rods , they are poky) , and test that the rods spin properly (u can only test this if u build 2 edge cells) , the ball moves and the spring returns everything to its original position before building all 100 cells, otherwise ull be left with 100 not working ones so dont slime me out. Then assemble the remaining units and mount the internals directly onto the frame (its a lot of piping). Install the top frame (do this last otherwise it will be too rigid) , long rods, pneumatic pipes, pumps, pressure sensors, motors and controllers according to CAD and wiring diagram , ull have to connect stuff to the STM and connect the STM to the pi 5, see the wiring diagram. Set up the cams with ArUco markers for calibration (u can use any 2 cameras, i used an iPad and a phone), YOLOv11 for object detection and the rest of the software from the repo so we can track objects and project boxes, arrows and instructions onto the workspace, also u would have to put ur ai key to use the ai features. The projector uses a 50W COB LED, condenser lens, tablet LCD, collector lens and projector lens, so cooling is VERY important unless u want some tasty melted plastic. Add the Arduino Uno touchscreen control panel, to finish it off install the acrylic panels after the electronics are in place to make it look beautiful , put it in the case , and once all 4 parts work individually, connect the full system, calibrate it. ENJOY!

if u want in a bit more detail pls read https://github.com/Daksh-Saksena/Better_Desk/blob/main/docs/How_To_Assemble%3F.md

---

# Gallery

---

## Full CAD Assembly of Desk
![Desk_Top](images/Desk_top.png)
![Desk_Tubing](images/Desk_tubing.png)
![Tubing_Top](images/tubing_2.png)
![Tubing_Bottom](images/tubing_3.png)

---


## Full CAD Assembley of Projector
<img width="1912" height="1432" alt="image" src="https://github.com/user-attachments/assets/9c2ddf58-7d94-4004-8763-385ba87c8044" />


---

## FULL Wiring Diagram

![Wiring](images/Wiring.png)

---

## Current Software
<p align="center">
  <img src="images/software.png" width="45%" />
  <img src="images/software2.png" width="45%" />
</p>

---
| Item | Specific part | Unit Price (inr) | Quantity | Total Price ₹ | Total Price \$ | URL | Running Total ₹ | Running Total \$ |
|----|----|----|----|----|----|----|----|----|
| Balls | Polypropylene Balls (100 pieces) | ₹399.00 | 1 | ₹399.00 | \$4.27 | https://www.amazon.in/EEOVEE-Yellow-Plastic-BPA-Free-Non-Toxic/dp/B0GTV7WTRD?th=1 | ₹399.00 | \$4.27 |
| Rollers | 6mm MS rods (1 meter) | ₹45.00 | 80 | ₹3,600.00 | \$38.52 | Local Supplier | ₹3,999.00 | \$42.78 |
| Mosfets, Schottky diodes, Resistors | Alr have | ₹0.00 | 10 | ₹0.00 | \$0.00 |  | ₹3,999.00 | \$42.78 |
| Motors | NEMA 17 STEPPER (already have from ender) | ₹0.00 | 1 | ₹0.00 | \$0.00 |  | ₹3,999.00 | \$42.78 |
| Springs | OD 10mm, 10mm length ,compression springs | ₹2.00 | 110 | ₹220.00 | \$2.35 | Local Supplier | ₹4,219.00 | \$45.14 |
| Motor driver | A4988 motor driver with heat sink | ₹65.00 | 4 | ₹260.00 | \$2.78 | https://ebhoot.com/products/a4988-stepper-motor-driver-module-with-heatsink?variant=43460703387766&country=IN&currency=INR&utm_medium=product_sync&utm_source=google&utm_content=sag_organic&utm_campaign=sag_organic&srsltid=AYCX9vJCp197jXzxALijt2s7xpo2bGkTgACn6uYnaE2squkB6e8_1VBaQpI | ₹4,479.00 | \$47.92 |
| Piping | Flexible Pipe for pnuematics | ₹600.00 | 1 | ₹600.00 | \$6.42 | https://kyzo.in/products/flexible-pipe?variant=08fdba2d-b67c-46f3-b2c1-1e0fd105745e&srsltid=AYCX9vIhHU4AZrfEVL1-SKc7C2tYON7JkONzXMsetBOrI_D128qePUn-H7c | ₹5,079.00 | \$54.34 |
| Pumps | 3-6 V Mini DC pump | ₹35.00 | 20 | ₹700.00 | \$7.49 | https://www.rhydolabz.com/submersible-mini-water-pump-3-6v-dc?srsltid=AYCX9vJ6fcpmqHALiIuUVZKjY0Ppi6Mkh-A25DXgl1wHBxrRcwMExFvCezo | ₹5,779.00 | \$61.83 |
| Pressure Sensor | BMP280 | ₹34.00 | 20 | ₹680.00 | \$7.28 | https://www.flyrobo.in/bmp280-barometric-pressure-and-altitude-sensor-i2c-spi-module?srsltid=AfmBOopaK0VeQkgpDOZl1-qdyk8WUkgL2_zQ5x4lKVd9bb6Lktvidx93 | ₹6,459.00 | \$69.10 |
| Stepper Motors + Ball Valve Motors | 8BYJ-48 Stepper Motor + ULN2003 Driver | ₹65.00 | 24 | ₹1,560.00 | \$16.69 | https://probots.co.in/28byj-48-stepper-motor-and-uln2003-stepper-motor-driver.html?gad_source=1&gad_campaignid=15283483193&gclid=CjwKCAjwj7HTBhBiEiwA8s35OrzTDwpKqhs8q5qIXjCfNBawpBMg9aN4UWgQbE17EbHu-wku3NBP2hoCDxgQAvD_BwE | ₹8,019.00 | \$85.79 |
| Acrylic tubing | OD 20mm & 100 peices of 25mm | ₹900.00 | 1 | ₹900.00 | \$9.63 | Local Supplier | ₹8,919.00 | \$95.42 |
| LED | 50W 32V Natural White SMD COB LED | ₹699.00 | 1 | ₹699.00 | \$7.48 | https://probots.co.in/50w-32v-natural-white-smd-cob-led-rectangle-light.html | ₹9,618.00 | \$102.90 |
| Cooler | Cooler Master i30 CPU Cooler | ₹655.00 | 1 | ₹655.00 | \$7.01 | https://www.amazon.in/Cooler-Master-i30-CPU-Aluminum/dp/B09V4PN9MX?source=ps-sl-shoppingads-lpcontext&smid=A1A1JBOUJEFFNA&th=1 | ₹10,273.00 | \$109.91 |
| Condensor Lens | High Power LED 20-100W Lens | ₹300.00 | 1 | ₹300.00 | \$3.21 | https://roboman.in/product/high-power-led-20-100w-lamp-bead-lens-44mm-optical-glass-lens-50-mm-reflective-collimator-fixed-bracket-60-120-degree-led-lens/ | ₹10,573.00 | \$113.12 |
| Collector Lens | Convex Lens F20 D100 | ₹300.00 | 1 | ₹300.00 | \$3.21 | https://www.amazon.in/ERH-India-Magnifier-Convex-Length/dp/B09BNTC9F5?source=ps-sl-shoppingads-lpcontext&psc=1&smid=A1KKHARUWH0JG | ₹10,873.00 | \$116.33 |
| Projector Lens | Convex Lens F10 D75 | ₹270.00 | 1 | ₹270.00 | \$2.89 | https://www.amazon.in/Diameter-75-Science-Experiments-Projects-Microscopes/dp/B0C576XYVT?crid=378DJOR5RDQTX&dib=eyJ2IjoiMSJ9.jJLF1iHCvtPAbifj-IEcJvwmZKhfyjBUhp-5MPEKz8TykW9M1-aSITZ-6le2cAi5KoS2zFdlW54zPszDfxvu-MuEE7ZhdbVp4fCCVVYk7S1i1pGUlJTYhuSBYRYok8GqzpzrfwTCUk5D3NmVbHC-zPPoFq6ldOuNXy05ZWoQ9iwYUq6rrTB9mlPNi2SfBsWO.pA4xyLO7_SKg6Qjny2UQc4vraaFKkMVhhSD85HOlWA4&dib_tag=se&keywords=100+mm+focal+length+biconvex+lens&qid=1782578343&sprefix=100+mm+focal+length+biconvex+le,aps,273&xpid=PNhMk0UkOY3Z4 | ₹11,143.00 | \$119.22 |
| LCD display without backlight | Extracted from eshants tablet | ₹0.00 | 1 | ₹0.00 | \$0.00 |  | ₹11,143.00 | \$119.22 |
| LED driver | 50W LED driver | ₹150.00 | 1 | ₹150.00 | \$1.60 | https://makerbazar.in/products/50w-led-driver-1500ma-300ma-750ma | ₹11,293.00 | \$120.82 |
| 60 pin RGB TTL breakout board | FPC FFC 60 Pin Adapter | ₹101.00 | 1 | ₹101.00 | \$1.08 | https://roboticsdna.in/product/fpc-60pin-cable-pitch-0-5mm-to-dip-pitch-2-54mm-smt-adapter-pcb-board/?srsltid=AfmBOor3ykh8ym4aLEzaiyzvzlYi7wKRnOwV8cFBtz1cFzFLhiNlyNFLD7E | ₹11,394.00 | \$121.90 |
| Controller of LCD screen | Raspberry Pi 0 | ₹1,299.00 | 1 | ₹1,299.00 | \$13.90 | https://robu.in/product/raspberry-pi-zero-v1-3-development-board/?gad_source=1&gad_campaignid=17416544847&gclid=CjwKCAjwj7HTBhBiEiwA8s35OqpUuB_Rtrcf12BnWGZDf_nnS0EhUMToca90b4wwzxZxcTHOLFYC0xoCoKQQAvD_BwE | ₹12,693.00 | \$135.80 |
| Control Board for motors | ESP32 | ₹589.00 | 2 | ₹1,178.00 | \$12.60 | https://www.amazon.in/SquadPixel-ESP-32-Bluetooth-Development-Board/dp/B071XP56LM/ref=sr_1_2?crid=1DB18TWXHT64F&dib=eyJ2IjoiMSJ9.7tHski1_or_OvY6xQRgEf-AJs3OUhV7ZdzXc0Obc9YP4kvPpc1oLBq0zUI2L6Bp2U_VBEFeNf9hIrVxYdYFe37K9e0VbkSfFIqD6Y6qCfsuLKl8qhbuVtdeVOSWtOHLXVzhu2JNyNZH3XD5hzKNjKkNla6ZplYY5n4-MmLigt0Ebb92oEwiiH8Z1q0imSLV6gGBSj-8CMLMVlhlh0b4zoU0ahL15BUr0T4PDxCMF5Z_Oq-o4XBN4enprlz70zeRl6wINhQ2hitzAz5Ve_2aCB6IWtbic5sHp5GqzxWZrpX8.1SIQMXip-dlcwOIPKbZg0adfgNB8zQz2CRSgbj2aqoQ&dib_tag=se&keywords=esp32+devkit+v1&qid=1782751207&s=industrial&sprefix=esp32+dev%2Cindustrial%2C314&sr=1-2 | ₹13,871.00 | \$148.40 |
| Main Control Board | Raspberry pi 5 | ₹0.00 | 1 | ₹0.00 | \$0.00 |  | ₹13,871.00 | \$148.40 |
| Camera | Phone camera + ipad camera (already have) | ₹0.00 | 1 | ₹0.00 | \$0.00 |  | ₹13,871.00 | \$148.40 |
| 3D Printing | PLA ourselves (9.12Kg) | ₹600.00 | 9.12 | ₹5,472.00 | \$58.54 | 3D printed ourselves | ₹19,343.00 | \$206.95 |
| Extrusions | 1010 extrusions for the frame1 | ₹15,711.00 | 1 | ₹15,711.00 | \$168.09 | Local supplier | ₹35,054.00 | \$375.04 |
| Nuts and screws | 5k m3, 3k nuts, 1k inserts, 1k thumbscrews | ₹7,300.00 | 1 | ₹7,300.00 | \$78.10 | Local supplier | ₹42,354.00 | \$453.14 |
| Acrylic Sheet | 2 mm 16 m\^2 x2 | ₹250.00 | 2 | ₹500.00 | \$5.35 | https://www.aajjo.com/product/acrylic-transparent-sheet-thickness-2-mm-size-4x4-feet-in-bengaluru-royal-hardware-mart | ₹42,854.00 | \$458.49 |
| Control Panel Board | Arduino Uno (alr have) | ₹0.00 | 1 | ₹0.00 | \$0.00 |  | ₹42,854.00 | \$458.49 |
| Control Panel Display | Scrapped from Ender 3 LCD | ₹0.00 | 1 | ₹0.00 | \$0.00 |  | ₹42,854.00 | \$458.49 |
| Control Panel Touchscreen | 3.5 inch 4 Wire Resistive Touch Screen Panel | ₹150.00 | 1 | ₹150.00 | \$1.60 | https://kitsguru.com/products/3-5-inch-4-wire-resistive-touch-screen-panel?variant=40708852580533&country=IN&currency=INR.com | ₹43,004.00 | \$460.09 |
| Control Panel Touch controller | 5767 TSC2046 SPI Resistive Touch | ₹581.00 | 1 | ₹581.00 | \$6.22 | https://www.fabtolab.com/adafruit-5767-tsc2046-spi-resistive-touch-screen-controller | ₹43,585.00 | \$466.31 |
|  |  |  |  | 0 | \$0.00 |  | ₹43,585.00 |  |


---

# Future Plans

Ofc build the full thing in build review but also make software more capable than simply drawing boxes and arrows. But as i mentioned id prefer to do that after the projector is built so i can get a feel of how the instructions will look best

If You Want to run the code ,in the .env Please put an OpenAi key and a elevenlabs key and then run python src/core/detector.py
