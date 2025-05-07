#include <iostream>
#include <vector>
#include "E101.h"

using namespace std;
vector<int> whiteVector; //setting up a vector to store all the white pixels.
int directionArray[13];

//function defining what a white pixel is will return either true or false
//the threshold value will be used to compare the the current pixel with the current pixel is above the threshold it'll be classified as white.
bool isWhite(int row, int col, int threshold){
	if((int)get_pixel(row, col, 0)>threshold && (int)get_pixel(row, col, 1)>threshold && (int)get_pixel(row, col, 2)>threshold){
		return true;
		}
	else{return false;}
}

//function defining what red pixel is, will return either true or false
bool isRed(int row, int col){
	if((int)get_pixel(row, col, 0)>(int)get_pixel(row, col, 1)*1.5) && (int)get_pixel(row, col, 0)>(int)get_pixel(row, col, 2)*1.5{
		return true;
		}
	else{return false;}
}
//for determining the quadrent, will return either 1,2,3 or 4 for each different quadrent.
int whichQuadrent(){
	//currently leaving blank just for testing.
	int connect = 0;
	String message;
	while (connect != 1){
	connect = connect_to_server("130.195.3.53", 1024);
    }
	send_to_server("Please");
	message = receive_from_server();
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
	hardware_exchange();
	}



int main() {
	
	int count = -6;
	//setting up the array to compare to the vector to figure out whether something is left or right.
	for(int i=0; i<=12; i++){
		directionArray[i] = count;
		count++;
		}
	int init(int debug_level);
	int motor1=65;//both placeholder values
	int motor2=65;
	int motorCamera=0;//again just a placeholder value 
	
	int err = init();
	cout<<"Error: "<<err<<endl;
	open_screen_stream();
	update();//intializing the array.
	
	bool continueLoop = true;
  
  
  // will continue forever for now.
	while (continueLoop == true) {
		set_motors(1,motor1);
		set_motors(2,motor2);
		//set_motors(3, motorCamera); -this has been commented out as im scared we are going to turn it on and it'll suddenly start moving and break.
		update();
		int totWhite = 0;
		int totRed = 0;
		int totBlack = 0;
    // for all pixels in latest image
    for (int row = 70 ; row < 240 ; row++) {	
		for (int col = 0; col < 320; col++) {
			if(isWhite(row,col, 225) == true){
				totWhite+=1;
				whiteVector.push_back(0);
				
				}
			else if(isRed(row,col) == true){
				totRed+=1;
				}
			else{
				totBlack+=1;
				whiteVector.push_back(1);
				}
			
		}	
	}
	cout<<whiteVector.size()<<endl;
	//couts just for testing, will most likely change later.
	cout<<" Total Blackness: "<<totBlack<<endl;
	cout<<" Total Whiteness: "<<totWhite<<endl;
	cout<<" Total Redness:" <<totRed<<endl;
	sleep1(1000/60); // slow down a bit to make display easier
	
  }  
  close_screen_stream();
  
  return 0;
}
