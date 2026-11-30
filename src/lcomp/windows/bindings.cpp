#include <iostream>

#include "../bindings.h"
#include "../utils/converter.h"


CreateInstanceType getCreateInstance()
{
	static constexpr const  char* lcomp64_dll {"lcomp64.dll"};
   	HINSTANCE hComponent = ::LoadLibrary(strdup(lcomp64_dll));
   	if(!hComponent) {
		std::cout << "Can't open '" << lcomp64_dll << "'" << std::endl;  
		return nullptr;
	}

	FARPROC farProc = ::GetProcAddress(hComponent, createInstanceName);
	if (!farProc) {
		std::cout << "Can't find '"<< createInstanceName << "' in the '"<< lcomp64_dll << "'." << std::endl;  
		return nullptr;
	}

	return FarProc2StdFunc<FARPROC, IDaqLDevice*, ULONG>::cast(farProc);
}
