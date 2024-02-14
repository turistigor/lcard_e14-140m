#include <algorithm>
#include <iostream>

#define INITGUID

#ifdef __linux__
	#include <dlfcn.h>
#endif

#include <LcardAdcReader.h>

typedef IDaqLDevice* (*CREATEFUNCPTR)(ULONG Slot);


LcardAdcReader::LcardAdcReader(const LcardAdcSettings& settings):
	settings(settings),
	buffer(nullptr),
	bufferSize(ADC_SAMPLES_COUNT * this->settings.channelsCount)
{
	this->initDriverAdc();
	this->configureAdc();
}

LcardAdcReader ::~LcardAdcReader()
{
	closeADC("Close programm");
}

#ifdef _WIN64
LUnknown* CallCreateInstance(ULONG slot)
{
   	HINSTANCE hComponent = ::LoadLibrary(strdup("lcomp64.dll"));
   	if(!hComponent)
		return 0;

	CREATEFUNCPTR CreateInstance = (CREATEFUNCPTR)::GetProcAddress(hComponent,"CreateInstance");
	if(!CreateInstance)
		return 0;

	return CreateInstance(slot);
}
#elif __linux__
LUnknown* CallCreateInstance(ULONG slot)
{
	void* handle = dlopen("./liblcomp.so", RTLD_LAZY);
	if(!handle)
      std::cout << "Can't open liblcomp.so!!! " << dlerror() << std::endl;

   	auto CreateInstance =(CREATEFUNCPTR) dlsym(handle,"CreateInstance");
	char* error {};
   	if((error = dlerror()) != nullptr) {
      	std::cout << error << std::endl;
		return nullptr;
	}

   	return CreateInstance(slot);
}
#endif

bool LcardAdcReader::initDriverAdc()
{
	// Load library
	LUnknown* pIUnknown = CallCreateInstance(this->slot);

	if(!pIUnknown) {
		closeADC("FAILED  -> CreateInstance");
		return false;
	}

	HRESULT hr = pIUnknown->QueryInterface(IID_ILDEV, (void**)&ldev);
	if(hr) {
		closeADC("Get IDaqLDevice failed");
		return false;
	}
	pIUnknown->Release();

	// открываем устройство
	HANDLE hVxd = ldev->OpenLDevice(); 
	if(hVxd == INVALID_HANDLE_VALUE) { 
		closeADC("Fail OpenLDevice");
		return false;
	} else {
		std::cout << "OK is OpenLDevice" << std::endl;
	}
	return true;
}

LcardAdcReader::OutDataType LcardAdcReader::readAllChannelsLast()
{
	OutDataType measures (this->settings.channelsCount, 0); 
	uint64_t offset {*this->sync/sizeof(SHORT)};
	if (!offset) return {};

	for (uint64_t ch_num {this->settings.channelsCount}; ch_num > 0 ; --ch_num) {
		--offset;
		measures.at(ch_num - 1) = *((SHORT*)buffer + offset);
	}

	return measures;
}

void LcardAdcReader::closeADC(std::string msg)
{
	error = true;
	std::cout << msg << std::endl;

	// подчищаем интерфейс модуля
	if(ldev) {
		// Остановили сбор
		status = ldev->StopLDevice();
		if(status != L_SUCCESS) {
			std::cout << "Fail StopLDevice" << std::endl;
		} else {
			std::cout << "OK is StopLDevice" << std::endl;
		}

		status = ldev->CloseLDevice();
		if(status != L_SUCCESS) {
			std::cout << "Fail CloseLDevice" << std::endl;
		} else {
			std::cout << "OK is CloseLDevice" << std::endl;
		}

		status = ldev->Release();
		std::cout << "Release IDaqLDevice" << std::endl;
		std::cout << ".......... Ref: " << status << std::endl;
	}

	buffer = nullptr;
	sync = nullptr;
}


#define CAST_SETTING(target_type, setting_name) \
	static_cast<target_type>(this->settings.setting_name);

#define CAST_SETTING_UINT64(setting_name) CAST_SETTING(uint64_t, setting_name);


void LcardAdcReader::initParamADC()
{
	// Аппаратный буфер (АБ) - буфер с данными в устройстве.
	// Большой кольцевой буфер (БКБ) - буфер с данными в ОЗУ ПК.
	// Шаг прерывания - размер данных, которые пачкой скидываются из АБ в БКБ, после чего возникает прерывание.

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

	adcPar.t1.NCh = this->settings.channelsCount;  // 3
	const auto& channels = this->settings.channels;
	std::copy(channels.begin(), channels.end(), adcPar.t1.Chn);  // 0x20, 0x21, 0x22

	adcPar.t1.IrqStep = this->bufferSize; // размер шага прерывания БКБ, кратен количеству каналов
	adcPar.t1.FIFO = this->bufferSize;    // размер АБ, должен быть равен IrqStep большого кольцевого буфера 
	adcPar.t1.Pages = 2;  				  // число IrqStep в большом кольцевом буфере

	adcPar.t1.IrqEna = CAST_SETTING_UINT64(irqEnabled);  // 1
	adcPar.t1.AdcEna = CAST_SETTING_UINT64(adcEnabled);  // 1
}

bool LcardAdcReader::configureAdc()
{
	if (error)
		return true;

	status = ldev->GetSlotParam(&sl);
	if(status != L_SUCCESS) {
		closeADC("Fail GetSlotParam");
		return false;
	}

	status = ldev->ReadPlataDescr(&pd); // считываем данные о конфигурации платы/модуля. 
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

	ULONG tm = this->bufferSize;
	status = ldev->RequestBufferStream(&tm, L_STREAM_ADC);
	if(status != L_SUCCESS) {
		closeADC("Fail RequestBufferStream");
		return false;
	}

	initParamADC();

	status = ldev->FillDAQparameters(&adcPar.t1);
	if(status != L_SUCCESS) { 
		closeADC("Fail FillDAQparameters");
		return false;
	}

	status = ldev->SetParametersStream(&adcPar.t1, &tm, (void **)&buffer, (void **)&sync);
	if(status != L_SUCCESS) {
		closeADC("Fail SetParametersStream");
		return false;
	}

	// Инициализируем внутренние переменные драйвера
	status = ldev->InitStartLDevice();
	if(status != L_SUCCESS) {
		closeADC("Fail InitStartLDevice");
		return false;
	}

	// Запускаем сбор в драйвере
	status=ldev->StartLDevice();
	if(status != L_SUCCESS) {
		closeADC("Fail StartLDevice");
		return false;
	} else {
		std::cout << "StartLDevice" << std::endl;
	}

	return true;
}
