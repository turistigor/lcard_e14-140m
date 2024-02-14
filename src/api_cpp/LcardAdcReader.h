#pragma once

#include <vector>
#include <memory>

#include <e140cmd.h>

#ifdef _WIN64
	#include <objbase.h>

	#include <ioctl.h>
	#include <ifc_ldev.h>
#elif __linux__
	#include <ifc_ldev.h>
	#include <ioctl.h>
#endif

#include "LcardAdcSettings.h"


class LcardAdcReader
{
public:
	using MeasureType = short;
	using OutDataType = std::vector<MeasureType>;

	LcardAdcReader() = delete;
	LcardAdcReader(const LcardAdcSettings&);
	~LcardAdcReader();

	// Чтение данных c датчиков
	OutDataType readAllChannelsLast();

private:
	// Инициализация устройства
	bool initDriverAdc();

	// Установка параметров АЦП и настройка буфера чтения
	bool configureAdc();

	// Инициализация параметров чтения
	void initParamADC();

	// Вызываем для корректного завешения работы устройства
	void closeADC(std::string msg);

private:
	// Указатель на интерфейс
	std::unique_ptr<IDaqLDevice> ldev;

	LcardAdcSettings settings;

	// Буффер данных
	void* buffer;
	uint64_t bufferSize;

	// адрес переменной синхронизации (указатель на последний записанный байт в большом кольцевом буфере)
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

	static constexpr uint8_t ADC_SAMPLES_COUNT {32};
};
