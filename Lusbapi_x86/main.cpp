#include <LcardAdcReader.h>

#include <iostream>

int main(int argc, char *argv[])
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
	
 	system("pause");
	return 0;
}