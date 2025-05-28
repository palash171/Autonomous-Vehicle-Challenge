#include <iostream>
#include <vector>
#include "E101.h"
//this is the final version.
using namespace std;
vector<int> whiteVector; //setting up a vector to store all the white pixels.
vector<int> compareVector;
vector<int> directionArray;
vector<int> snapShot; 
vector<int> whichDirection = {1, 1, 2};
int changeDegree = 0; //the direction it's currently going 0 for straigh 1 for left 2 for right.
//function defining what a black pixel is will return either true or false
//the threshold value will be used to compare the the current pixel with the current pixel is below the threshold it'll be classified as black.
 bool quadrent = true;
	bool quadrent2 = false;
	bool quadrent3 = false;
	bool quadrent4 = false;
	bool gateOpen = false;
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
	set_motors(1, m1s);
	set_motors(5, m2s);
	set_motors(3, m3s);
	}
void turnRight(int errorDegree){
	doMotors(54, 47, 30);
}
void turnLeft(int errorDegree){
	doMotors(49, 43, 30);
	}
void turn(int error, int black){
	  if (black < 10) {
	  doMotors(45, 52, 30);
	  cout<<"reverse"<<endl;
	  }
	 	 else if (black > 25000) {
			 if(whichDirection[0] == 1){
				 turnLeft(error);
				 whichDirection.erase(whichDirection.begin());
				 update();
				 sleep1(1000);
			 }
			 else if(whichDirection[0] == 2){
				 turnRight(error);
				 whichDirection.erase(whichDirection.begin());
				 update();
				 sleep1(1000);
				 }
	  cout<<"CROSSROAD!!!!!!"<<endl;
	  }
	else if (error > 1000) {
		turnRight(error);
		cout<<"right"<<endl;
  }

  else if (error < -1100) {
	turnLeft(error);
	cout<<"left"<<endl;
  }
  else{
	  doMotors(52, 42, 30);
	  cout<<"straight"<<endl;
	  }

	hardware_exchange();
}

int quadrent2f() {
	char message[15] = "Please";
	int port=1024;
	char address[15]="130.195.3.53";
	connect_to_server(address, port);
	cout<<"connected"<<endl;
	send_to_server(message);
	cout<<"sending"<<endl;
	receive_from_server(message);
	cout<<"receiveced"<<endl;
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

int main() {
	for (int i = -110; i<110; i++){
		directionArray.push_back(i);
		}
	bool firstLoop = true;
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
		int totRed = 0;
		int totBlack = 0;
		int totWhite =0;
		int errorCorrection = 0;
    // for all pixels in latest image
    cout<<"array size: " <<directionArray.size()<<endl;
    for(int row = 0; row < 240; row++){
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
		if(row == 0){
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
		if(firstLoop == false){
				//quadrent2f();
			}
		firstLoop = false;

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
	else {
		turn(errorCorrection, totBlack);
	}

	//timer for quadrant 2 gate
 		int i =0;
 		int timer = 10000;
		bool quadrent2 = false;
		if (i>= timer) {
			quadrent2 = true;
			std::cout<<"timer triggered."<<endl;
		}
		i++;

	//Trigger for quadrent 3 intersections
	if (totRed>10000) {
		quadrent3 = true;
	}
	sleep1(1); // slow down a bit to make display easier
  }
  close_screen_stream();
  
  return 0;
}
