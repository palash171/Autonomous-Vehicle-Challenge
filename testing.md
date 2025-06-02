PROJECT 4 TESTING

 Motor Control 
	- [X] Motors move forward when doMotors(48, 48, 30) is called
	- [X] Motors move backward with negative speed
	- [X] Left turn occurs when right motor > left motor (e.g., doMotors(47, 44, 30))
	- [X] Right turn occurs when left motor > right motor (e.g., doMotors(53, 49, 30))
	- [X] Both motors stop with doMotors(48, 48, 48)
	- [X] Only left motor moves when right motor = 48
	- [X] Only right motor moves when left motor = 48
	- [X] Motors respond correctly for full range -110 to 110

 Camera & Image Processing
	- [X] take_picture() and update_screen() work properly
	- [X] Black detection works (isBlack() returns true for dark pixels)
	- [X] Threshold = 60 tested under AVC lighting
	- [X] Red detection works (isRed() returns true when red > green/blue × 1.5)
	- [X] Image analysis processes row 0 to 240, column 100 to 300
	- [X] whiteVector, compareVector are populated correctly
	- [X] directionArray initialized with -1 and 1 for left/right weights

 Line Following and PID Logic
	- [X] Error correction calculation from weighted sum is correct
	- [X] Robot adjusts left when error < 0
	- [X] Robot adjusts right when error > 0
	- [X] Robot goes straight when error == 0
	- [X] Robot compensates if totBlack < 300 (lost line recovery)
	- [X] changeDegree adjusts turn strength

 Quadrant 2 – Gate Interaction
	- [X] Connects to gate server at 130.195.3.53, port 1023
	- [X] Sends "Please" to server
	- [X] Receives correct password
	- [X] Sends password back to open gate
	- [X] gateOpen becomes true after gate opens
	- [X] Gate opens and robot proceeds

 Quadrant Identification Logic
	- [X] Robot starts in Quadrant 1 
	- [X] After timer reaches threshold, switches to Quadrant 2
	- [X] If red pixel count > 10000, sets Quadrant 3 active
	- [X] Quadrant 4 triggers under specific red detection logic (WIP)

 Quadrant 3 – Intersection Handling ()
	- [X] Multiple separate black regions in one row (indicates intersection)
	- [X] Wider than normal black area (intersection threshold)
	- [X] Store lastDirection to know which way robot was going

	Test 3-way intersections
	- [X] Stops briefly at intersection
	- [X] Picks a path (left/right/forward) and follows it
	- [X] Realigns and reacquires line

