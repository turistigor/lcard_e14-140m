#include <LcardAdcReader.h>
#include <iostream>

LcardAdcReader::LcardAdcReader(
	const LcardAdcSettings & settings
):
	settings(settings)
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

void LcardAdcReader::initParamADC()
{
	// настроим параметры сбора
	adcPar.t1.s_Type = L_ADC_PARAM;
	adcPar.t1.AutoInit = this->settings.auto_init ? 1 : 0;
	adcPar.t1.dRate = this->settings.drate;
	adcPar.t1.dKadr = 0.01;
	adcPar.t1.dScale = 0;
	adcPar.t1.SynchroType = 0;//0
	adcPar.t1.SynchroSensitivity = 0;
	adcPar.t1.SynchroMode = 0;
	adcPar.t1.AdChannel = 0;
	adcPar.t1.AdPorog = 0;
	adcPar.t1.NCh = countChanel;
	adcPar.t1.Chn[0] = 0x20;
	adcPar.t1.Chn[1] = 0x21;
	adcPar.t1.Chn[2] = 0x22;
	adcPar.t1.FIFO = sizeBuffer;
	adcPar.t1.IrqStep = sizeBuffer;
	adcPar.t1.Pages = sizeBuffer;
	adcPar.t1.IrqEna = 1;
	adcPar.t1.AdcEna = 1;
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

	DWORD tm = sizeBuffer;
	status = pI->RequestBufferStream(&tm,L_STREAM_ADC);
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