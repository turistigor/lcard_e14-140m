#include <iostream>

#include <LcardAdcReader.h>

int main(int argc, char* argv[])
{
    LcardAdcSettings settings(
        DataAquisitionType::CYCLIC,
        1,
        0.01,
        0,

        SyncType::DIGITAL_SYNC,
        SyncSensitivity::ANALOG_SYNC_BY_LEVEL,
        SyncMode::HIGHER_OR_RISING,
        0,
        0,

        6,
        { 0x20, 0x21, 0x22, 0x23, 0x24, 0x25 },

        true,
        true);
    LcardAdcReader adc(settings);
    adc.start();

    while (true) {
        LcardAdcReader::OutDataType measures { adc.readAllChannelsLast() };
        for (const auto& value : measures)
            std::cout << value << ", ";
        std::cout << std::endl;
    }

    system("pause");
    return 0;
}
