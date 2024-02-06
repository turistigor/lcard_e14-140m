from lcard import LCardAdc


if __name__ == '__main__':
	dev = LCardAdc()
	dev.initDriverAdc()
	dev.configureAdc()

	while True:
		data = dev.getReadings()
		print(data)
