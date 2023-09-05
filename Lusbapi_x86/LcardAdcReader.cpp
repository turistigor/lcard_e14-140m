#include <LcardAdcReader.h>
#include <iostream>

LcardAdcReader::LcardAdcReader()
{
	dataStep = 32 * 3;
	readBuffer = new SHORT[dataStep];
}

LcardAdcReader ::~LcardAdcReader()
{
	closeADC("Close programm");
	delete readBuffer;
}

bool LcardAdcReader::initDriverAdc()
{
	// проверим версию используемой библиотеки Lusbapi.dll
	if (GetDllVersion() != CURRENT_VERSION_LUSBAPI) {
		closeADC("Error version DLL");
		return false;
	}

	// получим указатель на интерфейс модуля
	pModule = static_cast<ILE140*>(CreateLInstance("e140"));
	if (!pModule) {
		closeADC("Error create instance");
		return false;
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

	if (numSlot == maxVirtualSoltsQuantity){
		closeADC("Can't find any module E14-140 in first 127 virtual slots");
		return false;
	}

	// прочитаем название модуля
	char ModuleName[7];	// название модуля
	if (!pModule->GetModuleName(ModuleName)) {
		closeADC("Error get name module");
		return false;
	}
	if (strcmp(ModuleName, "E140")) {
		closeADC("This no E140 open");
		return false;
	}

	// попробуем прочитать информацию о модуле
	MODULE_DESCRIPTION_E140 md; // структура c информацией о модуле
	if (!pModule->GET_MODULE_DESCRIPTION(&md))
	{
		closeADC("Error DESCRIPTION_E140");
		return false;
	}
	std::cout << "Serial number: " << md.Module.SerialNumber << std::endl;
	return true;
}

bool LcardAdcReader::configureAdc()
{
	if (!error){
		// Прочитаем параметры работы АЦП
		if (!pModule->GET_ADC_PARS(&paramADC)) {
			closeADC("Error get ADC params");
			return false;
		}

		initParamADC();

		// передадим требуемые параметры работы АЦП в модуль
		if (!pModule->SET_ADC_PARS(&paramADC)) {
			closeADC("Error set param");
			return false;
		}else {
			std::cout << "Set param is OK" << std::endl;
		}

		// Заполним структуру параметров чтения
		readData.Buffer = readBuffer;
		readData.NumberOfWordsToPass = dataStep;
		readData.NumberOfWordsPassed = 0x0;
		readData.Overlapped = NULL;

		// Запустим ADC
		pModule->STOP_ADC();

		if (!pModule->START_ADC()) {
			return false;
		}
	}
	return true;
}

std::array<float, 3> LcardAdcReader::getReadings()
{
	pModule->ReadData(&readData);
	return {adcToBar(readData.Buffer[0]), adcToBar(readData.Buffer[1]), adcToBar(readData.Buffer[2])};
}

void LcardAdcReader::closeADC(std::string msg)
{
	error = true;
	std::cout << msg << std::endl;

	// подчищаем интерфейс модуля
	if (pModule)
	{
		// освободим интерфейс модуля
		if (!pModule->ReleaseLInstance()) {
			std::cout << "Error close interface" << std::endl;
		}else {
			std::cout << "Close interface" << std::endl;
		}

		// обнулим указатель на интерфейс модуля
		pModule = NULL;
	}
}

float LcardAdcReader::adcToBar(SHORT AdcData) const
{
	return ((10.0f / 8191.0f) * static_cast<float>(AdcData)) - 0.5f;
}

void LcardAdcReader::initParamADC()
{
	paramADC.ClkSource = INT_ADC_CLOCK_E140;							// внутренний запуск АЦП
	paramADC.EnableClkOutput = ADC_CLOCK_TRANS_DISABLED_E140;			// без трансляции тактовых импульсо АЦП
	paramADC.InputMode = NO_SYNC_E140;									// без синхронизации ввода данных
	paramADC.ChannelsQuantity = (WORD)0x3;						// кол-во активных каналов

	for (WORD i = 0x0; i < paramADC.ChannelsQuantity; i++) {
		paramADC.ControlTable[i] = (WORD)(i | 0x20);
	}

	paramADC.AdcRate = 2.9851;								// частота работы АЦП в кГц
	paramADC.InterKadrDelay = 0.01;							// межкадровая задержка в мс
}
