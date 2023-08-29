#pragma comment(lib, "Lusbapi")

#include <iostream>
#include <memory>
#include "Lusbapi.h"

ILE140* pModule;
ADC_PARS_E140 paramADC;


void closeADC(std::string msg)
{
	std::cout << msg << std::endl;

	// подчищаем интерфейс модуля
	if (pModule)
	{
		// освободим интерфейс модуля
		if (!pModule->ReleaseLInstance()) {
			std::cout << "Error close interface" << std::endl;
		}
		else {
			std::cout << "Close interface" << std::endl;
		}

		// обнулим указатель на интерфейс модуля
		pModule = NULL;
	}
}


// Перевод значений полученных от АЦП в давление (Бар)
float adcToBar(SHORT AdcData)
{
	return ((10.0f / 8191.0f) * static_cast<float>(AdcData)) - 0.5f;
}

void readADC() {

	pModule->STOP_ADC();

	if (!pModule->START_ADC()) {
		closeADC("Error start read");
		return;
	}

	DWORD dataStep = 32 * 3;
	SHORT* readBuffer = new SHORT[dataStep];
	IO_REQUEST_LUSBAPI readData;

	readData.Buffer = readBuffer;
	readData.NumberOfWordsToPass = dataStep;
	readData.NumberOfWordsPassed = 0x0;
	readData.Overlapped = NULL;

	float pressureSensor1;
	float pressureSensor2;
	float pressureSensor3;

	while (true) {

		pModule->ReadData(&readData);

		pressureSensor1 = adcToBar(readData.Buffer[0]);
		pressureSensor2 = adcToBar(readData.Buffer[1]);
		pressureSensor3 = adcToBar(readData.Buffer[2]);

		std::cout << "Sensor 1 -> " << pressureSensor1 <<
			", Sensor 2 -> " << pressureSensor2 <<
			", Sensor 3 -> " << pressureSensor3 << std::endl;
	}

	pModule->STOP_ADC();


}

bool initADC()
{
	// проверим версию используемой библиотеки Lusbapi.dll
	if (GetDllVersion() != CURRENT_VERSION_LUSBAPI) {
		closeADC("Error version DLL");
		return 0;
	}

	// получим указатель на интерфейс модуля
	pModule = static_cast<ILE140*>(CreateLInstance("e140"));
	if (!pModule) {
		closeADC("Error create instance");
		return 0;
	}


	// попробуем обнаружить модуль E14-140 в первых 127 виртуальных слотах
	int numSlot;
	const WORD maxVirtualSoltsQuantity = 127;
	for (numSlot = 0; numSlot < maxVirtualSoltsQuantity; ++numSlot) {
		if (pModule->OpenLDevice(numSlot)) {
			std::cout << "Devece is open" << std::endl;
			break;
		}
	}

	if (numSlot == maxVirtualSoltsQuantity) {
		closeADC("Can't find any module E14-140 in first 127 virtual slots");
		return 0;
	}

	// прочитаем название модуля
	char ModuleName[7];	// название модуля
	if (!pModule->GetModuleName(ModuleName)) {
		closeADC("Error get name module");
		return 0;
	}
	if (strcmp(ModuleName, "E140")) {
		closeADC("This no E140 open");
		return 0;
	}

	// попробуем прочитать информацию о модуле
	MODULE_DESCRIPTION_E140 md; // структура c информацией о модуле
	if (!pModule->GET_MODULE_DESCRIPTION(&md))
	{
		closeADC("Error DESCRIPTION_E140");
		return 0;
	}
	std::cout << "Serial number: " << md.Module.SerialNumber << std::endl;


	return 1;
}

// Настройка конфигурации АЦП
void initParamADC(ADC_PARS_E140* paramADC)
{
	paramADC->ClkSource = INT_ADC_CLOCK_E140;							// внутренний запуск АЦП
	paramADC->EnableClkOutput = ADC_CLOCK_TRANS_DISABLED_E140;			// без трансляции тактовых импульсо АЦП
	paramADC->InputMode = NO_SYNC_E140;									// без синхронизации ввода данных
	paramADC->ChannelsQuantity = (WORD)0x3;						// кол-во активных каналов

	for (WORD i = 0x0; i < paramADC->ChannelsQuantity; i++) {
		paramADC->ControlTable[i] = (WORD)(i | 0x20);
	}

	paramADC->AdcRate = 2.9851;								// частота работы АЦП в кГц
	paramADC->InterKadrDelay = 0.01;							// межкадровая задержка в мс
}

// Установка конфигурации АЦП
bool settingsADC()
{
	// Прочитаем параметры работы АЦП
	if (!pModule->GET_ADC_PARS(&paramADC)) {
		closeADC("Error get ADC params");
		return 0;
	}

	initParamADC(&paramADC);

	// передадим требуемые параметры работы АЦП в модуль
	if (!pModule->SET_ADC_PARS(&paramADC)) {
		closeADC("Error set param");
		return 0;
	}
	else {
		std::cout << "Set param is OK" << std::endl;
	}

	return 1;
}

int main()
{
	bool bSetting = false;

	if (initADC()) {
		bSetting = settingsADC();
	}

	if (bSetting) {
		readADC();
	}

	return 0;
}