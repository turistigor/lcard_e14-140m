from lcard import LcardAdcE14, LcardAdcE14Settings


if __name__ == '__main__':
	settings = LcardAdcE14Settings(True, 2.9851)

	dev = LcardAdcE14(settings)
	dev.initDriverAdc()
	dev.configureAdc()

	while True:
		data = dev.getReadings()
		print(data)
