#include <iostream>
#include <vector>
#include "E101.h"

using namespace std;
vector<int> whiteVector; //setting up a vector to store all the white pixels.
vector<int> compareVector;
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
	doMotors(57, 47, 30); //turn right
}
void turn(int left, int right, int black){
		if (right > 1000) {
		turnRight();
		cout<<"right"<<endl;
  }

  else if (left > 1000) {
	if (left >10000){
		doMotors(55, 35, 30);
		sleep1(1000/240);
		doMotors(50, 35, 30);
		}
	else{	doMotors(49, 41, 30);}
	cout<<"left"<<endl;
  }
  else if(left == 0 && right == 0){
	  doMotors(53, 43, 30);
	  }
  else if (black < 300) {
	  doMotors(43, 53, 30);
	  }
	hardware_exchange();
}


int main() {
	for (int i = -100; i<99; i++){
		directionArray.push_back(i);
		}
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
		update();
		int totWhite = 0;
		int totRed = 0;
		int totBlack = 0;
		int errorCorrection = 0;
    // for all pixels in latest image
    for (int row = 0; row < 240; row++) {	
		for (int col = 100; col < 300; col++) {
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
			compareVector = directionArray;
	}
	else{
		for (int i = 0; i<directionArray.size(); i++){
		directionArray.at(i) *= compareVector.at(i);
		errorCorrection += directionArray.at(i);
		cout<<errorCorrection;
	}
		}
				directionArray.clear();
				directionArray = compareVector;
				whiteVector.clear();
}

	

	//stuff
	
	cout<<directionArray.size()<<endl;
	//couts just for testing, will most likely change later.
	cout<<" Total Blackness: "<<totBlack<<endl;
	cout<<" Total Whiteness: "<<totWhite<<endl;
	cout<<" Total Redness:" <<totRed<<endl;
	cout<<"error: "<<errorCorrection<<endl;
	double left = 0;
	double right = 0;
	  for(int i = 0; i<directionArray.size(); i++){
		if(i<170 && i>10){
				left += directionArray.at(i);
			}
		if(i>190 && i<320){
			right +=  directionArray.at(i);
			}
	  }
	 cout<<"left: " <<left<<endl;
	 cout<<"right: " <<right<<endl;
	 if(totBlack>31000){
		 doMotors(48, 48, 48);
		 }
	else{
		if(left >9000 && right > 2000){
	 turn(left, right, totBlack);}
	 else{turn(0, 0, totBlack);}
 }

	sleep1(1); // slow down a bit to make display easier
  }
  close_screen_stream();
  
  return 0;
}
