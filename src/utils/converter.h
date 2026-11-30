#pragma once
#include <functional>

template <typename RawFunc, typename Ret, typename... Args>
struct FarProc2StdFunc {
    // To convert functions invoked from dll/so to std::function.
    // from:
    // https://gist.github.com/r-lyeh-archived/2382135ab89d1e6e99d2
    // https://itecnote.com/tecnote/c-dynamically-load-arbitrary-function-from-dll-into-stdfunction/)

    using funcType = Ret (*)(Args...);
    using stdFuncType = std::function<Ret(Args...)>;

    static stdFuncType cast(const RawFunc farProc)
    {
        funcType funcPtr { reinterpret_cast<funcType>(farProc) };
        return stdFuncType(funcPtr);
    }
};
