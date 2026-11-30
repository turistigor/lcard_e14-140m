#include <iostream>

#include <dlfcn.h>

#include "../bindings.h"
#include "../utils/converter.h"


CreateInstanceType getCreateInstance()
{
	static constexpr const char* lcomp_so {"liblcomp.so"};
	void* handle = dlopen(lcomp_so, RTLD_LAZY);
	if(!handle)
      std::cout << "Can't open '" << lcomp_so << "' (" << dlerror() << ")." << std::endl;

   	auto func = dlsym(handle, createInstanceName);
	char* error {};
   	if((error = dlerror()) != nullptr) {
      	std::cout << "Can't load '" << createInstanceName << "' (" << error << ")." << std::endl;
		return nullptr;
	}

   	return FarProc2StdFunc<void*, IDaqLDevice*, ULONG>::cast(func);
}
