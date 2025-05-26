#include <iostream>
#include <vector>
#include "E101.h"

using namespace std;
vector<int> whiteVector; //setting up a vector to store all the white pixels.
vector<int> compareVector;
vector<int> directionArray;
//vectors to store red object
vector<int> redObject;
vector<int> compareRed;
vector<int> directionRed;
int changeDegree = 0; //the direction it's currently going 0 for straigh 1 for left 2 for right.
//function defining what a black pixel is will return either true or false
//the threshold value will be used to compare the the current pixel with the current pixel is below the threshold it'll be classified as black.
bool isBlack(int row, int col, int threshold){
	if((int)get_pixel(row, col, 0)<threshold && (int)get_pixel(row, col, 1)<threshold && (int)get_pixel(row, col, 2)<threshold){
		return true;
		}
	else{return false;}
}
bool quadrent = true;
bool quadrent2 = false;
bool quadrent3 = false;
bool quadrent4 = false;
bool gateOpen = false;
//function defining what red pixel is, will return either true or false
bool isRed(int row, int col){
	if(((int)get_pixel(row, col, 0)>(int)get_pixel(row, col, 1)*1.5) && (int)get_pixel(row, col, 0)>(int)get_pixel(row, col, 2)*1.5){
		return true;
		}
	else{return false;}
}

int quadrent2() {
	char message[15] = "Please";
	int port=1023;
	char address[15]="130.195.3.53";
	connect_to_server(address, port);
	send_to_server(message);
	receive_from_server(message);
	send_to_server(message);
	gateOpen = true;
	return 0;
}

int quadrent3() {
	//Code for quadrent 3
}

//code to detect red object and move towards it
int quadrent4(int col, int totRedPix) {
	if (pixAv > 80000) {
		quadrent4 = false;
		}
	pixAv = col / totRedPix;
	if (pixAv > 40000) {
		turn(redCorrection, totRedPix);
	}
	
	if (row == 0) {
		compareRed = redObject;
		}
	
	for (i = 0; i<directionRed.size();i++){
			if(redObject.at(i) !=0 && compareRed.at(i) == 0) {
				compareRed.at(i) = redObject.at(i);
				}
		}
		redObject.clear();
		
	for (i = 0; i<directionRed.size(); i++) {
		redCorrection += redObject * compareRed;
		}
}

//for determining the quadrent, will return either 1,2,3 or 4 for each different quadrent.
int whichQuadrent(){
	if (quadrent2){
		return 2;
	}
	if (quadrent3) {
		return 3;
	}
	if (quadrent4) {
		return 4;
	}
	else {
		return 1;
	}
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
	doMotors(56, 46, 30); //turn right
}
void turnLeft(){
	doMotors(50, 35, 30); //turn Left
	}
void turn(int error, int black){
	changeDegree = abs(error)/100;
		if (error > 10) {
		turnRight();
		cout<<"right"<<endl;
  }

  else if (error < -10) {
	turnLeft();
	cout<<"left"<<endl;
  }
  else if(error == 0){
	  doMotors(55, 45, 30);
	  }
  else if (black < 300) {
	  doMotors(45, 57, 30);
	  }
	hardware_exchange();
}

int quadrent2f() {
	char message[15] = "Please";
	int port=1023;
	char address[15]="130.195.3.53";
	connect_to_server(address, port);
	send_to_server(message);
	receive_from_server(message);
	send_to_server(message);
	gateOpen = true;
	return 0;
}

int quadrent3f() {
	//Code for quadrent 3
}

int quadrent4f(int col, int totRedPix) {
	/*
	int pixAv = col / totRedPix;
	if (pixAv > 40000) {
		turn(errorCorrection, totBlack);
	}
	vector<int> redObject;
	vector<int> compare;
	return 0;
	*/
}


//for determining the quadrent, will return either 1,2,3 or 4 for each different quadrent.
int whichQuadrentf(){
	if (quadrent2){
		return 2;
	}
	if (quadrent3) {
		return 3;
	}
	if (quadrent4) {
		return 4;
	}
	else {
		return 1;
	}
}

int main() {
	for (int i = -100; i<99; i++){
		if(i < 0){directionArray.push_back(-1);}
		else{directionArray.push_back(1);}
		}
		
	for (int j = -100; i<99; i++) {
		if(i < 0){directionRed.pushback(-1);}
		else{directionRed.pushback(1);}
		}
	int err = init(0);
	cout<<"Error: "<<err<<endl;
	open_screen_stream();
	doMotors(30, 30, 30);//setting the motors.
	update();//intializing the array.
	bool continueLoop = true;
  	bool quadrent3 = false;
  
  // will continue forever for now.
	while (continueLoop == true) {
		whiteVector.clear();
		redObject.clear();
		update();
		int totWhite = 0;
		int totRed = 0;
		int totBlack = 0;
		int errorCorrection = 0;
		int redCorrection = 0;
    // for all pixels in latest image
    cout<<"array size: " <<directionArray.size()<<endl;
    for (int row = 0; row < 240; row++) {	
		for (int col = 100; col < 300; col++) {
			if(whichQuadrentf() == 4) {
				quadrent4f(col, totRed);
			}
			if(isBlack(row,col, 30) == true){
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
		if(row == 0){
			compareVector = whiteVector;
			}
		for (int i = 0; i<directionArray.size(); i++){
			if(whiteVector.at(i) != 0 && compareVector.at(i) == 0){
				compareVector.at(i) = whiteVector.at(i);
				}
	}
				whiteVector.clear();
}
	

	//stuff
	
	//couts just for testing, will most likely change later.
	cout<<" Total Blackness: "<<totBlack<<endl;
	cout<<" Total Whiteness: "<<totWhite<<endl;
	cout<<" Total Redness:" <<totRed<<endl;
	double left = 0;
	double right = 0;
	  for(int i = 0; i<directionArray.size(); i++){
		  errorCorrection += directionArray.at(i) * compareVector.at(i);
	  }
	 cout<<"left: " <<left<<endl;
	 cout<<"right: " <<right<<endl;
	 cout<<"error: "<<errorCorrection<<endl;
	 if(totBlack>31000){
		 doMotors(48, 48, 48);
		 }
	else if (whichQuadrentf() == 2){
		if (!gateOpen) {
		quadrent2f();
		}
		turn(errorCorrection, totBlack);
	}
	else if (whichQuadrentf() == 3){
		//intersection code
		turn(errorCorrection, totBlack);
	}
	else if(whichQuadrent() != 4) {
		turn(errorCorrection, totBlack);
	}

	//timer for quadrant 2 gate
 		int i =0;
 		int timer = 10000;
		bool quadrent2 = false;
		if (i>= timer) {
			quadrent2 = true;
		}
		i++;

	//Trigger for quadrent 3 intersections
	if (totRed>10000) {
		quadrent3 = true;
	}
	sleep1(100); // slow down a bit to make display easier
  }
  close_screen_stream();
  
  return 0;
}
