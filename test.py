from lcard import LCardAdc
import time


adc = LCardAdc()
adc.initDriverAdc()
adc.configureAdc()

while True:
    sensors_readings = adc.getReadings()
    print(sensors_readings)