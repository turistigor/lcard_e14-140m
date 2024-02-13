#pragma once

#include <iomanip>
#include <objbase.h>
#include <vector>
#include <memory>

#include <ioctl.h>
#include <ifc_ldev.h>
#include <e140cmd.h>
#include <create.h>

#include "LcardAdcSettings.h"


class LcardAdcReader
{
public:
	using MeasureType = short;
	using OutDataType = std::vector<MeasureType>;

	LcardAdcReader() = delete;
	LcardAdcReader(const LcardAdcSettings&);
	~LcardAdcReader();

	// Инициализация устройства
	bool initDriverAdc();

	// Установка параметров АЦП и настройка буфера чтения
	bool configureAdc();

	// Чтение данных c датчиков
	OutDataType readAllChannelsLast();

private:
	// Инициализация параметров чтения
	void initParamADC();

	// Вызываем для корректного завешения работы устройства
	void closeADC(std::string msg);

	// Указатель на интерфейс
	std::unique_ptr<IDaqLDevice> pI;

private:
	LcardAdcSettings settings;

	// Буффер данных
	void* buffer;
	uint64_t bufferSize;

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

	static constexpr uint8_t ADC_SAMPLES_COUNT {32};
};
