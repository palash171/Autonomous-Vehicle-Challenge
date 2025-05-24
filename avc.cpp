#include <iostream>
#include <vector>
#include "E101.h"

using namespace std;
vector<int> whiteVector; //setting up a vector to store all the white pixels.
vector<int> storeVector;
vector<int> directionArray;
int whichDirection = 0; //the direction it's currently going 0 for straigh 1 for left 2 for right.
//function defining what a black pixel is will return either true or false
//the threshold value will be used to compare the the current pixel with the current pixel is below the threshold it'll be classified as black.
bool isBlack(int row, int col, int threshold){
	if((int)get_pixel(row, col, 0)<threshold && (int)get_pixel(row, col, 1)<threshold && (int)get_pixel(row, col, 2)<threshold){
		return true;
		}
	else{return false;}
}

//function defining what red pixel is, will return either true or false
bool isRed(int row, int col){
	if(((int)get_pixel(row, col, 0)>(int)get_pixel(row, col, 1)*1.5) && (int)get_pixel(row, col, 0)>(int)get_pixel(row, col, 2)*1.5){
		return true;
		}
	else{return false;}
}
//for determining the quadrent, will return either 1,2,3 or 4 for each different quadrent.
int whichQuadrent(){
	char message[15] = "Please";
	int port=1023;
	char address[15]="130.195.3.53";
	connect_to_server(address, port);
	send_to_server(message);
	receive_from_server(message);
	send_to_server(message);
	return 0;
	}
//may not need this so its been commented out.
/*void whiteVector(){
	whiteVector = {};
	bool isItWhite = false;
	for(int row=0;row<240 && isItWhite == false; row++){
		for(int col=0; col<320 && isItWhite != true; col++){
				isItWhite = isWhite(row,col);
	}

	whiteVector.push_back(row);

}*/

//a update method which just updates the screen and intializes the hardware.

void update(){
	take_picture();
	update_screen();
	}
void doMotors(unsigned char m1s, unsigned char m2s, unsigned char m3s){
	set_motors(1,m1s);
	set_motors(5,m2s);
	set_motors(3, m3s);
	}
void turnRight(){
	doMotors(50, 45, 30); //turn right
	hardware_exchange();
	sleep1(1000/190);
	doMotors(60, 60, 30);
	}
void turn(int changeValue){
		if (changeValue > -5 && whichDirection != 2) {
		turnRight();
  }

  if (changeValue < -10 && changeValue > -90 && whichDirection != 1) {
	 whichDirection = 1;
	doMotors(50, 35, 30); //turn left
	cout<<"left"<<endl;
  }
  if (changeValue < -80 && changeValue > -10 && changeValue < 9){
	  doMotors(60, 30, 30);
	  }
	hardware_exchange();
}


int main() {
	int err = init(0);
	cout<<"Error: "<<err<<endl;
	open_screen_stream();
	doMotors(30, 30, 30);//setting the motors.
	update();//intializing the array.
	bool continueLoop = true;
  
  
  // will continue forever for now.
	while (continueLoop == true) {
		whiteVector.clear();
		directionArray.clear();
		std::fill_n(directionArray, 320, 0);
		update();
		int totWhite = 0;
		int totRed = 0;
		int totBlack = 0;
    // for all pixels in latest image
    for (int row = 0; row < 240; row++) {	
		for (int col = 0; col < 320; col++) {
			if(isBlack(row,col, 50) == true){
				totBlack+=1;
				whiteVector.push_back(1);
				}
			else if(isRed(row,col) == true){
				totRed+=1;
				whiteVector.push_back(0);
				}
			else{
				totWhite+=1;
				whiteVector.push_back(0);
				}
		}
		if (row == 0){
		for (int i = 0; i<whiteVector.size(); i++){
		directionArray.push_back(whiteVector.at(i));
	}
			}
		else{
		storeVector = directionArray;
		for (int i = 0; i<whiteVector.size(); i++){
		directionArray.insert(directionArray.begin() + i, (whiteVector[i] + storeVector[i]));
	}
}
	whiteVector.clear();
	}

	//stuff
	
	cout<<sizeof(directionArray)<<endl;
	//couts just for testing, will most likely change later.
	cout<<" Total Blackness: "<<totBlack<<endl;
	cout<<" Total Whiteness: "<<totWhite<<endl;
	cout<<" Total Redness:" <<totRed<<endl;
	int errorCorrection = 0;
	  for(int i = 0; i<directionArray.size(); i++){
		  cout<<directionArray.at(i);
		if(i<100 && directionArray.at(i) > 10){
				errorCorrection -= 1;
			}
		if(i>170 && directionArray.at(i) > 10){
			errorCorrection += 1;
			}
	  }
	 cout<<errorCorrection<<endl;
	 if(totBlack>50000){
		 turn(0);
		 }
	else{
	 turn(errorCorrection);
 }

	sleep1(1000/190); // slow down a bit to make display easier
  }
  close_screen_stream();
  
  return 0;
}
