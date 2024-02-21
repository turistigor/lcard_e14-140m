#pragma once
#include <functional>

#ifdef _WIN64
	#include <objbase.h>

	#include <ioctl.h>
	#include <ifc_ldev.h>
#elif __linux__
	#include <ifc_ldev.h>
	#include <ioctl.h>
#endif

using CreateInstanceType = std::function<IDaqLDevice*(ULONG Slot)>;
static constexpr const char* createInstanceName {"CreateInstance"};

CreateInstanceType getCreateInstance();
