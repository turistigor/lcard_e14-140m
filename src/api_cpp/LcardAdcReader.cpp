#include <algorithm>
#include <iostream>

#include <LcardAdcReader.h>


LcardAdcReader::LcardAdcReader(
	const LcardAdcSettings & settings
):
	settings(settings),
	bufferSize(32 * this->settings.frameChannelsCount)
{ }

LcardAdcReader ::~LcardAdcReader()
{
	closeADC("Close programm");
}

bool LcardAdcReader::initDriverAdc()
{
	// Load library
	HINSTANCE hComponent = CallCreateInstance(strdup("lcomp64.dll"));

	// Call CreateInstance	
	LUnknown* pIUnknown = CreateInstance(slot);
	if(!pIUnknown) {
		closeADC("FAILED  -> CreateInstance");
		return false; 
	}

	// Get IDaqLDevice interface
	HRESULT hr = pIUnknown->QueryInterface(IID_ILDEV, (void**)&pI);
	if(!SUCCEEDED(hr)) {
		closeADC("Get IDaqLDevice failed");
		return false;
	}
	pIUnknown->Release();

	// открываем устройство
	HANDLE hVxd = pI->OpenLDevice(); 
	if(hVxd == INVALID_HANDLE_VALUE) { 
		closeADC("Fail OpenLDevice");
		return false;
	} else {
		std::cout << "OK is OpenLDevice" << std::endl;
	}
	return true;
}

std::array<float, 3> LcardAdcReader::getReadings()
{
	// Из буффера заберем только первые 3 значения
	std::array<SHORT, 3> pressure;
	pressure[0] = *(SHORT*)buffer;
	pressure[1] = *((SHORT*)buffer+1);
	pressure[2] = *((SHORT*)buffer+2);

	return {adcToBar(pressure[0]), adcToBar(pressure[1]), adcToBar(pressure[2])};
}

void LcardAdcReader::closeADC(std::string msg)
{
	error = true;
	std::cout << msg << std::endl;

	// подчищаем интерфейс модуля
	if (pI)
	{
		// Остановили сбор
		status = pI->StopLDevice(); 
		if(status != L_SUCCESS) { 
			std::cout << "Fail StopLDevice" << std::endl;
		} else{
			std::cout << "OK is StopLDevice" << std::endl;
		}

		status = pI->CloseLDevice();
		if(status != L_SUCCESS) {
			std::cout << "Fail CloseLDevice" << std::endl;
		} else{
			std::cout << "OK is CloseLDevice" << std::endl;
		}

		status = pI->Release();
		std::cout << "Release IDaqLDevice" << std::endl;
		std::cout << ".......... Ref: " << status << std::endl;
	}

	buffer = nullptr;
	sync = nullptr;
}

float LcardAdcReader::adcToBar(SHORT AdcData) const
{
	return ((10.0f / 8191.0f) * static_cast<float>(AdcData)) - 0.5f;
}

#define CAST_SETTING(target_type, setting_name) \
	static_cast<target_type>(this->settings.setting_name);

#define CAST_SETTING_UINT64(setting_name) CAST_SETTING(uint64_t, setting_name);


void LcardAdcReader::initParamADC()
{
	// настроим параметры сбора
	adcPar.t1.s_Type = L_ADC_PARAM;
	adcPar.t1.AutoInit = CAST_SETTING_UINT64(samleType);  // 1

	adcPar.t1.dRate = this->settings.frameSampleRateKhz;  // 2.9851
	adcPar.t1.dKadr = this->settings.betweenFramesMs;  // 0.01
	adcPar.t1.dScale = this->settings.timerScale;  // 0

	adcPar.t1.SynchroType = CAST_SETTING_UINT64(syncType);  // 0
	adcPar.t1.SynchroSensitivity = CAST_SETTING_UINT64(syncSensitivity);  // 0
	adcPar.t1.SynchroMode = CAST_SETTING_UINT64(syncMode);  // 0
	adcPar.t1.AdChannel = this->settings.syncChannel;  // 0
	adcPar.t1.AdPorog = this->settings.syncThrashold;  // 0

	adcPar.t1.NCh = this->settings.frameChannelsCount;  // 3
	const auto& channels = this->settings.channels;
	std::copy(channels.begin(), channels.end(), adcPar.t1.Chn);  // 0x20, 0x21, 0x22

	adcPar.t1.FIFO = this->bufferSize;  // 32 * Количество каналов
	adcPar.t1.IrqStep = this->bufferSize;
	adcPar.t1.Pages = this->bufferSize;

	adcPar.t1.IrqEna = CAST_SETTING_UINT64(irqEnabled);  // 1
	adcPar.t1.AdcEna = CAST_SETTING_UINT64(adcEnabled);  // 1
}

bool LcardAdcReader::configureAdc()
{
	if (error)
		return true;

	status = pI->GetSlotParam(&sl);
	if(status != L_SUCCESS) {
		closeADC("Fail GetSlotParam");
		return false;
	}

	status = pI->ReadPlataDescr(&pd); // считываем данные о конфигурации платы/модуля. 
	// ОБЯЗАТЕЛЬНО ДЕЛАТЬ! (иначе расчеты параметров сбора данных невозможны тк нужна информация о названии модуля и частоте кварца )
	if(status != L_SUCCESS) { 
		closeADC("Fail ReadPlataDescr");
		return false;
	}

	std::cout << ".......... SerNum       " << pd.t5.SerNum << std::endl;
	std::cout << ".......... BrdName      " << pd.t5.BrdName << std::endl;
	std::cout << ".......... Rev          " << pd.t5.Rev << std::endl;
	std::cout << ".......... DspType      " << pd.t5.DspType << std::endl;
	std::cout << ".......... IsDacPresent " << pd.t5.IsDacPresent << std::endl;
	std::cout << ".......... Quartz       " << pd.t5.Quartz << std::endl;	

	DWORD tm = this->bufferSize;
	status = pI->RequestBufferStream(&tm, L_STREAM_ADC);
	if(status != L_SUCCESS) { 
		closeADC("Fail RequestBufferStream");
		return false;
	}

	initParamADC();

	status = pI->FillDAQparameters(&adcPar.t1);
	if(status != L_SUCCESS) { 
		closeADC("Fail FillDAQparameters");
		return false;
	}

	status = pI->SetParametersStream(&adcPar.t1, &tm, (void **)&buffer, (void **)&sync, L_STREAM_ADC);
	if(status != L_SUCCESS) {
		closeADC("Fail SetParametersStream");
		return false;
	}

	// Инициализируем внутренние переменные драйвера
	status = pI->InitStartLDevice();
	if(status != L_SUCCESS) {
		closeADC("Fail InitStartLDevice");
		return false;
	}

	// Запускаем сбор в драйвере
	status=pI->StartLDevice();
	if(status != L_SUCCESS) {
		closeADC("Fail StartLDevice");
		return false;
	} else {
		std::cout << "StartLDevice" << std::endl;
	}

	return true;
}