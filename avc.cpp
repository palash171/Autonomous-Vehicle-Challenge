#include <iostream>
#include <vector>
#include "E101.h"

using namespace std;
vector<int> whiteVector; //setting up a vector to store all the white pixels.
vector<int> compareVector;
vector<int> directionArray;
vector<int> snapShot; 
int changeDegree = 0; //the direction it's currently going 0 for straigh 1 for left 2 for right.
//function defining what a black pixel is will return either true or false
//the threshold value will be used to compare the the current pixel with the current pixel is below the threshold it'll be classified as black.
bool quadrent = true;
bool quadrent2 = false;
bool quadrent3 = false;
bool quadrent4 = false;
bool gateOpen = false;
bool firstLoop = true;
int totWhite = 0;
int totRed = 0;
int totBlack = 0;
int dv = 0;
int kp = 0.1;
int kd = 0.2;
int errorCorrection = 0;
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
	doMotors(55, 45+changeDegree*10, 30); //turn right
}
void turnLeft(){
	doMotors(45-changeDegree*10, 45, 30); //turn Left
	}
void turn(int error1,int error2,  int black){
	dv = kp*abs(error1) + kd*abs(error1-error2)/10;
	cout<<dv<<endl;
		if (error1 > 100) {
		turnRight();
		cout<<"right"<<endl;
  }

  else if (error1 < -100) {
	turnLeft();
	cout<<"left"<<endl;
  }
  else if(error1 == 0){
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
	 double pixAv = col / totRedPix;
	if (pixAv > 80000) {
		quadrent4 = false;
		}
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

void scanRow(){
	    int row = 120;	
		for (int col = 50; col < 270; col++) {
			if(whichQuadrentf() == 4) {
				quadrent4f(col, totRed);
			}
			if(isBlack(row,col, 60) == true){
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
		if(row == 120){
			compareVector = whiteVector;
			snapShot = whiteVector;
			}
		for (int i = 0; i<directionArray.size(); i++){
			if(whiteVector.at(i) != 0 && compareVector.at(i) == 0){
				compareVector.at(i) = whiteVector.at(i);
				if(firstLoop == true){
					snapShot.at(i) = whiteVector.at(i);
					}
				}
	}
				whiteVector.clear();
	}

int main() {
	for (int i = -110; i<109; i++){
		directionArray.push_back(i);
		}
	int offsetValue = 0;
	int err = init(0);
	cout<<"Error: "<<err<<endl;
	open_screen_stream();
	doMotors(48, 48, 30);//setting the motors.
	update();//intializing the array.
	bool continueLoop = true;
  // will continue forever for now.
	while (continueLoop == true) {
		whiteVector.clear();
		update();
    // for all pixels in latest image
    cout<<"array size: " <<directionArray.size()<<endl;
	scanRow();
		firstLoop = false;

	//stuff
	
	//couts just for testing, will most likely change later.
	cout<<" Total Blackness: "<<totBlack<<endl;
	cout<<" Total Whiteness: "<<totWhite<<endl;
	cout<<" Total Redness:" <<totRed<<endl;
	int error1 = 0;
	int error2 = 0;
	  for(int i = 0; i<directionArray.size(); i++){
		  errorCorrection += directionArray.at(i) * compareVector.at(i);
	  }
	  error1 = errorCorrection;
	  sleep1(10);
	  scanRow();
	  	 for(int i = 0; i<directionArray.size(); i++){
		  errorCorrection += directionArray.at(i) * compareVector.at(i);
	  }
	  error2 = errorCorrection;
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
		turn(error1, error2, totBlack);
	}
	else {
		turn(error1, error2, totBlack);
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
