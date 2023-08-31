#include <iostream>
#include "LcardAdcReader.h"


int main()
{
	LcardAdcReader adc;

	adc.initDriverAdc();
	adc.configureAdc();

	while (true){
		std::array<float, 3> v = adc.getReadings();
		std::cout << v[0] << ", " << 
				v[1] << ", " << 
				v[2] << std::endl;
	}
	
	return 0;
}