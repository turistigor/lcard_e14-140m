#pragma once

#include <memory>
#include <stdexcept>
#include <vector>

// clang-format off
// because the order of includes is importatant
#ifdef _WIN64
#include <objbase.h>

#include <ioctl.h>
#include <ifc_ldev.h>
#elif __linux__
#include <ifc_ldev.h>
#include <ioctl.h>
#endif
// clang-format on

#include "LcardAdcSettings.h"

class LcardAdcReader {
public:
    using MeasureType = short;
    using OutDataType = std::vector<MeasureType>;

    LcardAdcReader() = delete;
    LcardAdcReader(const LcardAdcSettings&);
    ~LcardAdcReader();

    void start();
    void stop();
    OutDataType readAllChannelsLast();

private:
    // Инициализация устройства
    void initDriverAdc();

    // Установка параметров АЦП и настройка буфера чтения
    void configureAdc();

    // Инициализация параметров чтения
    void initParamADC();

    // Вызываем для корректного завешения работы устройства
    void closeADC(std::string msg);

private:
    // Работа с устройством
    std::unique_ptr<IDaqLDevice> ldev;

    // Разные настройки
    LcardAdcSettings cfg;

    // Буффер данных
    void* buffer;
    uint64_t bufferSize;

    // адрес переменной синхронизации (указатель на последний записанный байт в большом кольцевом буфере)
    ULONG* sync = nullptr;

    // Параметры сбора данных платы
    ADC_PAR adcPar;

    static constexpr uint8_t ADC_SAMPLES_COUNT { 32 };
};

struct LcardAdcReaderError : public std::runtime_error {
    LcardAdcReaderError(char const* const msg);
    virtual ~LcardAdcReaderError() = default;
};
