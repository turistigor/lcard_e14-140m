#include <LcardAdcReader.h>

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;
PYBIND11_MODULE(lcard, m) {
    m.doc() = "pybind11 lcard plugin";

    py::class_<LcardAdcReader>(m, "LCardAdc")
        .def(py::init<>())
        .def("initDriverAdc", &LcardAdcReader::initDriverAdc)
        .def("configureAdc", &LcardAdcReader::configureAdc)
        .def("getReadings", &LcardAdcReader::getReadings);
}
