#include <iostream>

#include <LcardAdcReader.h>


int main(int argc, char *argv[])
{
	LcardAdcSettings settings(
		DataAquisitionType::CYCLIC,
		2.9851,
		0.01,
		0,

        SyncType::DIGITAL_SYNC,
        SyncSensitivity::ANALOG_SYNC_BY_LEVEL,
        SyncMode::HIGHER_OR_RISING,
        0,
        0,

        3,
        {0x20, 0x21, 0x22},

        true,
        true
	);
	LcardAdcReader adc(settings);

	adc.initDriverAdc();
	adc.configureAdc();

	while(true) {
		LcardAdcReader::OutDataType v {adc.getReadings()};
		std::cout << v[0] << ", " << 
					 v[1] << ", " << 
					 v[2] << std::endl;
	}

 	system("pause");
	return 0;
}
