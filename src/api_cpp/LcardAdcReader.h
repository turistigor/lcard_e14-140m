#pragma once

#include <iomanip>
#include <objbase.h>
#include <array>
#include <memory>

#include <ioctl.h>
#include <ifc_ldev.h>
#include <e140cmd.h>
#include <create.h>

#include "LcardAdcSettings.h"


class LcardAdcReader
{
public:
	LcardAdcReader() = delete;
	LcardAdcReader(const LcardAdcSettings&);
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
	// Цказатель на интерфейс
	std::unique_ptr<IDaqLDevice> pI;
	// Буффер данных
	void * buffer = nullptr;
	const int countChanel = 3;
	const int sizeBuffer = 32*countChanel;
	// адрес переменной синхронизации
	ULONG* sync = nullptr;
	// Номер слота, для которого создается объект
	ULONG slot = 0;
	ULONG status;
	// Параметры виртуалльного слота
	SLOT_PAR sl;
	PLATA_DESCR_U2 pd;
	// Параметры сбора данных платы
	ADC_PAR adcPar;
	bool error = false;

	LcardAdcSettings settings;
};
