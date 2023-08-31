#pragma once
#pragma comment(lib, "Lusbapi")
#include "Lusbapi.h"
#include <string>
#include <array>

class LcardAdcReader
{
public:
	LcardAdcReader();
	~LcardAdcReader();

	// Инициализация устройства 
	bool initDriverAdc();
	// Установка параметров АЦП и настройка буфера чтения
	bool configureAdc();
	// Чтение данных c датчиков
	std::array<float, 3> getReadings();
	
private:
	// Перевод значений полученных от ADC в давление
	float adcToBar(SHORT AdcData) const;
	// Инициализация параметров чтения
	void initParamADC();
	// Вызываем для корректного завешения работы устройства
	void closeADC(std::string msg);

private:
	// указатель на интерфейс модуля
	ILE140* pModule = nullptr;
	// буфер данных
	SHORT* readBuffer;
	// кол-во получаемых отсчетов (кратное 32) для Ф. ReadData()
	DWORD dataStep;
	// структура с параметрами запроса на ввод/вывод данных
	IO_REQUEST_LUSBAPI readData;
	// структура параметров работы АЦП модуля
	ADC_PARS_E140 paramADC;
	// флаг возникновения ошибки
	bool error = false;
};

