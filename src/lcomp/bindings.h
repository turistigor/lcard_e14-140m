#pragma once
#include <functional>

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

using CreateInstanceType = std::function<IDaqLDevice*(ULONG Slot)>;
static constexpr const char* createInstanceName { "CreateInstance" };

CreateInstanceType getCreateInstance();
