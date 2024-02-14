#include <algorithm>
#include <iostream>

#define INITGUID

#ifdef __linux__
	#include <dlfcn.h>
#endif

#include <LcardAdcReader.h>

typedef IDaqLDevice* (*CREATEFUNCPTR)(ULONG Slot);


LcardAdcReader::LcardAdcReader(const LcardAdcSettings& settings):
	cfg(settings),
	buffer(nullptr),
	bufferSize(ADC_SAMPLES_COUNT * this->cfg.channelsCount)
{
	this->initDriverAdc();
	this->configureAdc();
}

LcardAdcReader::~LcardAdcReader()
{
	closeADC("Close programm");
}

#ifdef _WIN64
LUnknown* CallCreateInstance(ULONG slot)
{
   	HINSTANCE hComponent = ::LoadLibrary(strdup("lcomp64.dll"));
   	if(!hComponent)
		return nullptr;

	CREATEFUNCPTR CreateInstance = (CREATEFUNCPTR)::GetProcAddress(hComponent,"CreateInstance");
	if(!CreateInstance)
		return nullptr;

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

void LcardAdcReader::initDriverAdc()
{
	// Load library
	LUnknown* pIUnknown = CallCreateInstance(this->cfg.slot);

	if(!pIUnknown) {
		closeADC("FAILED  -> CreateInstance");
		throw LcardAdcReaderError {"Lcard ADC: can't create device instance."};
	}

	HRESULT hr = pIUnknown->QueryInterface(IID_ILDEV, (void**)&ldev);
	if(hr) {
		closeADC("Get IDaqLDevice failed");
		throw LcardAdcReaderError {"Lcard ADC: can't get device interface."};
	}
	pIUnknown->Release();

	// открываем устройство
	HANDLE hVxd = ldev->OpenLDevice(); 
	if(hVxd == INVALID_HANDLE_VALUE) { 
		closeADC("Fail OpenLDevice");
		throw LcardAdcReaderError {"Lcard ADC: can't open device."};
	} else {
		std::cout << "OK is OpenLDevice" << std::endl;
	}
}

void LcardAdcReader::start()
{
// Запускаем сбор в драйвере
	auto status = ldev->StartLDevice();
	if(status != L_SUCCESS) {
		closeADC("Fail StartLDevice");
		throw LcardAdcReaderError {"Lcard ADC: data reading start failed."};
	}
	
	std::cout << "Data reading has been started" << std::endl;
}

void LcardAdcReader::stop() {
	auto status = ldev->StopLDevice();
	if(status != L_SUCCESS) {
		std::cout << "Fail StopLDevice" << std::endl;
		throw LcardAdcReaderError {"Lcard ADC: data reading stop failed."};
	} else {
		std::cout << "Lcard ADC: has been stopped." << std::endl;
	}
}

LcardAdcReader::OutDataType LcardAdcReader::readAllChannelsLast()
{
	OutDataType measures (this->cfg.channelsCount, 0); 
	uint64_t offset {*this->sync/sizeof(SHORT)};
	if (!offset) return {};

	for (uint64_t ch_num {this->cfg.channelsCount}; ch_num > 0 ; --ch_num) {
		--offset;
		measures.at(ch_num - 1) = *((SHORT*)buffer + offset);
	}

	return measures;
}

void LcardAdcReader::closeADC(std::string msg)
{
	std::cout << msg << std::endl;

	if(ldev) {
		this->stop();

		auto status = ldev->CloseLDevice();
		if(status != L_SUCCESS) {
			std::cout << "Fail CloseLDevice" << std::endl;
			throw LcardAdcReaderError {"Lcard ADC: closing failed."};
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
	static_cast<target_type>(this->cfg.setting_name);

#define CAST_SETTING_UINT64(setting_name) CAST_SETTING(uint64_t, setting_name);


void LcardAdcReader::initParamADC()
{
	// Аппаратный буфер (АБ) - буфер с данными в устройстве.
	// Большой кольцевой буфер (БКБ) - буфер с данными в ОЗУ ПК.
	// Шаг прерывания - размер данных, которые пачкой скидываются из АБ в БКБ, после чего возникает прерывание.

	adcPar.t1.s_Type = L_ADC_PARAM;
	adcPar.t1.AutoInit = CAST_SETTING_UINT64(samleType);  // 1

	adcPar.t1.dRate = this->cfg.frameSampleRateKhz;  // 2.9851
	adcPar.t1.dKadr = this->cfg.betweenFramesMs;     // 0.01
	adcPar.t1.dScale = this->cfg.timerScale;         // 0

	adcPar.t1.SynchroType = CAST_SETTING_UINT64(syncType);                // 0
	adcPar.t1.SynchroSensitivity = CAST_SETTING_UINT64(syncSensitivity);  // 0
	adcPar.t1.SynchroMode = CAST_SETTING_UINT64(syncMode);                // 0
	adcPar.t1.AdChannel = this->cfg.syncChannel;                          // 0
	adcPar.t1.AdPorog = this->cfg.syncThrashold;                          // 0

	adcPar.t1.NCh = this->cfg.channelsCount;                     // 3
	const auto& channels = this->cfg.channels;
	std::copy(channels.begin(), channels.end(), adcPar.t1.Chn);  // 0x20, 0x21, 0x22

	adcPar.t1.IrqStep = this->bufferSize;           // размер шага прерывания БКБ, кратен количеству каналов
	adcPar.t1.FIFO = this->bufferSize;              // размер АБ, должен быть равен IrqStep большого кольцевого буфера 
	adcPar.t1.Pages = this->cfg.bufferPagesCount;  // число IrqStep в большом кольцевом буфере

	adcPar.t1.IrqEna = CAST_SETTING_UINT64(irqEnabled);  // 1
	adcPar.t1.AdcEna = CAST_SETTING_UINT64(adcEnabled);  // 1
}

void LcardAdcReader::configureAdc()
{
	SLOT_PAR sl;
	auto status = ldev->GetSlotParam(&sl);
	if(status != L_SUCCESS) {
		closeADC("Fail GetSlotParam");
		throw LcardAdcReaderError {"Lcard ADC: can't get slot param."};
	}

	PLATA_DESCR_U2 pd ;
	status = ldev->ReadPlataDescr(&pd); // считываем данные о конфигурации платы/модуля. 
	// ОБЯЗАТЕЛЬНО ДЕЛАТЬ! (иначе расчеты параметров сбора данных невозможны тк нужна информация о названии модуля и частоте кварца )
	if(status != L_SUCCESS) { 
		closeADC("Fail ReadPlataDescr");
		throw LcardAdcReaderError {"Lcard ADC: can't read device description."};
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
		throw LcardAdcReaderError {"Lcard ADC: can't get buffer."};
	}

	initParamADC();

	status = ldev->FillDAQparameters(&adcPar.t1);
	if(status != L_SUCCESS) { 
		closeADC("Fail FillDAQparameters");
		throw LcardAdcReaderError {"Lcard ADC: fill data aquisition params."};
	}

	status = ldev->SetParametersStream(&adcPar.t1, &tm, (void **)&buffer, (void **)&sync);
	if(status != L_SUCCESS) {
		closeADC("Fail SetParametersStream");
		throw LcardAdcReaderError {"Lcard ADC: can't set stream parameters."};
	}

	// Инициализируем внутренние переменные драйвера
	status = ldev->InitStartLDevice();
	if(status != L_SUCCESS) {
		closeADC("Fail InitStartLDevice");
		throw LcardAdcReaderError {"Lcard ADC: can't init data reading."};
	}
}


LcardAdcReaderError::LcardAdcReaderError(
	char const* const msg
): std::runtime_error(msg) {

};