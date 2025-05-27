#ifndef AVC_T18
#define AVC_T18

#include <vector>
#include <algorithm>

using namespace std;

class AVC18 {
	private:
		static vector<double> spdMult;
		vector<bool> sidePixels;
		vector<bool> centrePixels;
	public:
		static const int imgWidth = 320;
		static const int pixAtCentre = 20;
		static const int vectorSize = (imgWidth - pixAtCentre);
		static const int pixPerSide = vectorSize/2;
		double motorSpeed(double baseSpeed, bool R);
		static void setSpeedMultipiers();
	
	//constructor
	AVC18(){
	}
	
	//Identify if pixel is black or not and insert value into vector.
	void findBlackPixels(int red, int green, int blue){	
		if (red < 50 && green < 50 && blue < 50){
			this->sidePixels.push_back(1);}
		else {
			this->sidePixels.push_back(0);}
	}
};

//create vector of speed Multipliers
static void AVC18::setSpeedMultipiers(){
	for (int i = 0; i < vectorSize; i++){
		if (i < pixPerSide/2 || i > pixPerSide*1.5){//index is above max speed threshold
			spdMult.push_back(1.0);
		} else {
			double speedMult = 1.0/(pixPerSide/2) * (i - pixPerSide + ((i<pixPerSide)?1:0 ));
			spdMult.push_back(speedMult);
		}
	}
}

//Return speed of certain motor; right if R=true, left if R=false
//baseSpeedMult range is 0.0 - 1.0
double AVC18::motorSpeed(double baseSpeedMult, bool R){
	if (baseSpeedMult < 0.0 || baseSpeedMult > 1.0){baseSpeedMult = 0.0;}
	double baseSpeedIncr = 17*baseSpeedMult;
	double speedIncr = 17 - baseSpeedIncr;
	
	if (R){
		vector<bool>::reverse_iterator rK = find_if (this->sidePixels.rbegin(), this->sidePixels.rend() - pixPerSide, [](bool k){return k;});
		int r_i = this->sidePixels.rend() - rK - pixPerSide;
		double rightSpeed = (48 - baseSpeedIncr) - (speedIncr * spdMult[r_i]);
		return rightSpeed;
	} else {
		vector<bool>::iterator lK = find_if (this->sidePixels.begin(), this->sidePixels.end() - pixPerSide, [](bool k){return k;});
		int l_i = lK - this->sidePixels.begin();
		double leftSpeed = (48 + baseSpeedIncr) + (speedIncr * spdMult[l_i]);
		return leftSpeed;
	}
	
}


#endif
