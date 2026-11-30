from lcard_e14_140m.lcard import LcardAdcE14, LcardAdcE14Error, LcardAdcE14Settings, DataAquisitionType, SyncType, SyncSensitivity, SyncMode


if __name__ == '__main__':
	channels = [0] * 128
	channels[0] = 0x20
	channels[1] = 0x21
	channels[2] = 0x22
	channels[3] = 0x23
	channels[4] = 0x24
	channels[5] = 0x25

	settings = LcardAdcE14Settings(
		DataAquisitionType.CYCLIC,
		1,
		0.01,
		0,

        SyncType.DIGITAL_SYNC,
        SyncSensitivity.ANALOG_SYNC_BY_LEVEL,
        SyncMode.HIGHER_OR_RISING,
        0,
        0,

        6,
        channels,

        True,
        True,
	)

	try:
		adc = LcardAdcE14(settings)
		adc.start()
	except LcardAdcE14Error as ex:
		print(ex)
	else:
		while True:
			data = adc.readAllChannelsLast()
			print(data)
