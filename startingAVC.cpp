#include <iostream>
#include "E101.h"
#include <vector>
#include <algorithm>

using namespace std;

//Configuration
int pixPerSide = 80; //pixel detection range per side
int pixAtCentre = 50; //pixels at the centre
int rednessThresh = 30; //minimum number of red pixels to signal quadrant change



void stopMoving(){
	set_motors(5, 48);
	set_motors(3, 48);
	hardware_exchange();
}

void turnLeft(double speedMulti){
	stopMoving();
	double speed = 48 - 3 - (-3*speedMulti);
	set_motors(3, speed); //turn right motor forward
	hardware_exchange();
}

void turnRight(double speedMulti){
	stopMoving();
	double speed = 48 + 3 + (3*speedMulti);
	set_motors(5, speed); //turn left motor forward
	hardware_exchange();
}

void moveForward(double speedMulti){
	double speedL = 48 + (17*speedMulti);
	double speedR = 48 - (17*speedMulti);
	set_motors(5, speedL);
	set_motors(3, speedR);
	hardware_exchange();
}

//run motors
void motorsGo(vector<double>& spdMult, vector<bool>& sidePixels, double baseSpeedMult){
	if (baseSpeedMult < 0.0 || baseSpeedMult > 1.0){baseSpeedMult = 0.0;}
	
	vector<bool>::iterator lK = find_if (sidePixels.begin(), sidePixels.end() - pixPerSide, [](bool k){return k;});
	int l_i = lK - sidePixels.begin();
	if (l_i < pixPerSide - 1){
		turnLeft(spdMult[l_i]); 
		return;}
	
	vector<bool>::reverse_iterator rK = find_if (sidePixels.rbegin(), sidePixels.rend() - pixPerSide, [](bool k){return k;});
	int r_i = sidePixels.rend() - rK - 1;
	if (r_i > pixPerSide){
		turnRight(spdMult[r_i]);
		return;}
	
	moveForward(baseSpeedMult); 
	return;
	
}

//create a vector of speed multipliers for turning
void setSpeedMulti(vector<double>& spdMult){
	int vectorSize = pixPerSide*2;
	for (int i = 0; i < vectorSize; i++){
			double speedMult = 1.0/(pixPerSide) * (i - pixPerSide + ((i<pixPerSide)?1:0 ));
			spdMult.push_back(speedMult);
	}
}

//check for red pixels;
bool checkRed(vector<bool>& Pixels){
	if (Pixels.size() > pixAtCentre){
		return false;
	}

	int sum = 0;
	for (bool i : Pixels){sum += i;}

	return (sum > pixAtCentre/2);
}

//function to create pixel vector
void pixVector(vector<bool>& Pixels, bool getRed){
	int refY = 239;
	int colourThresh = 50;
	int vectorSize = pixPerSide*2;
	int Bound = ((320 - pixAtCentre) - vectorSize)/2;
	if (getRed){
		Bound += pixPerSide;
		vectorSize = pixAtCentre;
		colourThresh = 20;
	}

	for (int pix = 0; pix < vectorSize; pix++){
		int red =  get_pixel(refY, Bound + pix + ((pix>=pixPerSide && !getRed)?pixAtCentre:0), 0);
		int green = get_pixel(refY, Bound + pix + ((pix>=pixPerSide && !getRed)?pixAtCentre:0), 1);
		int blue = get_pixel(refY, Bound + pix + ((pix>=pixPerSide && !getRed)?pixAtCentre:0), 2);
		
		if (red < 50 && green < 50 && blue < 50 && !getRed){
			Pixels.push_back(1);
			set_pixel(refY, Bound + pix + ((pix>=pixPerSide)?pixAtCentre:0), 0, 0, 0);}
		else if (red > green + colourThresh && red > blue + colourThresh){
			Pixels.push_back(1);
			set_pixel(refY, Bound + pix, 255, 0, 0);}
		else {
			Pixels.push_back(0);
			set_pixel(refY, Bound + pix + ((pix>=pixPerSide)?pixAtCentre:0), 255, 255, 255);}
		
	 }
	 update_screen();
}

bool findCrossroad(){
	int refY = 239;
	int vectorSize = pixPerSide*2 + pixAtCentre;
	int Bound = ((320 - pixAtCentre) - vectorSize)/2;
	int crossroadThresh = vectorSize*0.75;

	int sum = 0;

	for (int pix = 0; pix < vectorSize; pix++){
		int red =  get_pixel(refY, Bound + pix, 0);
		int green = get_pixel(refY, Bound + pix, 1);
		int blue = get_pixel(refY, Bound + pix , 2);
		
		if (red < 50 && green < 50 && blue < 50){
			sum += 1;
		}
			
	}

	return (sum >= crossroadThresh);
}

void yawTurn(int speedMulti){
	stopMoving();
	double speed = 48 + (17*speedMulti);
	set_motors(5, speed);
	set_motors(3, speed);
	hardware_exchange();
}

bool trackAhead(){
	int refY = 239;
	int vectorSize = pixPerSide*2 + pixAtCentre;
	int Bound = ((320 - pixAtCentre) - vectorSize)/2;

	int sum = 0;

	for (int pix = 0; pix < vectorSize; pix++){
		int red =  get_pixel(refY, Bound + pix, 0);
		int green = get_pixel(refY, Bound + pix, 1);
		int blue = get_pixel(refY, Bound + pix , 2);
		
		if (red < 50 && green < 50 && blue < 50){
			sum += 1;
		}
			
	}

	return (sum > 0);

}

//code for opening gate Quadrant 1.
void openGate(){
	  char IP[]="130.195.3.53";
	  char request[24] = "Please";
	  char serverMessage[24];
	  connect_to_server(IP, 1024);
	  cout<<"Connected to gate server"<<endl;
	  send_to_server(request);
	  receive_from_server(serverMessage);
	  send_to_server(serverMessage);
}

int main()
{
  int err;
  cout<<" Hello"<<endl;
  err = init(0);
  cout<<"After init() error="<<err<<endl;

  
  //open Quadrant 1 gate
  openGate();
  moveForward(1.0);
  sleep1(500);
  stopMoving();

  
 /* int connect_to_server(char server_addr[15], int port);
  int send_to_server(char message [24]);
  int receive_from_server (char message [24]);*/
  
  //Quadrant 2
  
  vector<double> speedMulti;
  setSpeedMulti(speedMulti);
  open_screen_stream();
  
  bool quadrantShift = false;

  while (!quadrantShift){
	 
	  take_picture();
	  update_screen();
	  
	  vector<bool> pixels;
	  
	  //fill pixels vector and detect black pixels around sides.
	  pixVector(pixels, false);
	  
	  //run motors
	  motorsGo(speedMulti, pixels, 0.2);
	  
	  //check for red pixels;
	  pixels.clear();
	  pixVector(pixels, true);
	  quadrantShift = checkRed(pixels);
  }

  stopMoving();
  moveForward(1.0);
  sleep1(500);
  stopMoving();
  quadrantShift = false;

  //Quadrant3

  while (!quadrantShift){
	take_picture();
	update_screen();
	
	//move robot along the track
	vector<bool> pixels;
	pixVector(pixels, false);
	motorsGo(speedMulti, pixels, 0.2);

	//check for crossroads
	if (findCrossroad()){
		moveForward(-1);
		sleep1(250);
		yawTurn(1);
		sleep1(500);
		stopMoving();
	}

	//if no crossroad, check for sharp turn

	//check if still on track, if not, backtrack
	if (!trackAhead){
		yawTurn(1);
		sleep1(1000);
		stopMoving();
	}

	//check for red
	pixels.clear();
	pixVector(pixels, true);
	quadrantShift = checkRed(pixels);
  }

  stopMoving();


  

	  
	close_screen_stream();
	stoph();
	
	return 0;
  }
  
  
  //just hiding the movement for now
  /**
   * int count = 0;
  while(count < 5 )
  {

     
     set_motors(5,30);
	 hardware_exchange();                                                                                    
	 take_picture();
	 update_screen();
	 sleep1(1000);
     set_motors(3,30);
     set_motors(5,65);
	 hardware_exchange();
	 sleep1(1000);
     set_motors(3,65);
     set_motors(5,30);
	 hardware_exchange();
	 sleep1(1000);
	 
	 //char fname[5]={'r','r','r','r','r'};
	 //save_picture(fname);
	 //display_picture(0,200000);
	 	
	 //sleep1(1,200); 
         std::cout<<count<<std::endl;
       count++;   
  }
    
    set_motors(3,48);//stop
    set_motors(5,48);
    hardware_exchange();
    * 
    * */
    //save_picture("file1");  
