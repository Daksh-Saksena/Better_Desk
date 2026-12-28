How to Use (written by tuff boi arpith)


BetterDesk works like an AI powered workbench for all tinkerers, powered by computer vision, advanced motion technology, and Artificial Intelligence. First, you hook up the software and the hardware that it needs. Then you set the cameras up at 2 different spots so they can see the desk area clearly. Then, put the ArUco markers around the workspace. The cameras send in what they see, and the detection system uses it. The markers give the system a map of the workspace. That way, it can link where it spots a component to a spot on the desk.
Open the BetterDesk software from the project setup and set up the camera feed. The computer vision process keeps looking at the camera frames. It hunts for parts it has learned to spot, using the trained YOLOv11 object detection model. When a part shows up, BetterDesk draws a box around it and it tells you what the part is. The rest of the system can then use that detection data, for moving parts, finding and projecting tutorials, etc. This way it knows what is on the workspace and where each item sits.
If you want to check a part, just point to it with your finger. The interface will pick up the detected part. It shows a panel with the parts name, a picture, a description, its specs, any warnings and examples of projects that use it. The screen also shows the systems status and the processing FPS. The bar at the bottom tells you what the system is doing now. When the system is tidying the workspace, the interface shows an "Organising Desk…" message. 
BetterDesk also lets you use your voice. Say a question or command into the microphone. The voice system writes down what you say. Then it sends that text, along with the workspace data the system has found, to the AI system.
You can also ask about parts or the current workspace without pointing out each piece. The system can answer through the voice interface. You can also use gestures. You can make hand signs, like the peace sign or the ‘devil horns’ sign. These signs set off actions like tidying the workspace or moving objects.
To interact with the workspace, the coordinates of each detected part are turned into desk-space positions. The system uses camera calibration and the ArUco markers to do this. These coordinates let BetterDesk know where each object sits and where each object should go. The programmable desk can then move each of its ball units using the X/Y motion system. The physical system uses an ESP32 chip to run the motors and the pressure system. This lets the desk move objects across the workspace.
The projection system projects parts of the interface onto the workspace. After you connect and calibrate the projector, the system can shine cues like boxes, arrows, labels and placement instructions onto the desk. This means you do not have to keep looking at a screen. The projection subsystem includes an ArUco calibration helper, an overlay manager, a renderer and a server. These parts manage the projected overlays.

A usual BetterDesk session SHUD tend to follow this workflow:

Prepare the workspace

Start the software

Place components on the desk

Allow detection

Inspect components

Ask questions by voice

Follow visual guidance

Organise the workspace

Build and Interact.

or atleast thats how we hope it works.
