#include <LcardAdcReader.h>
#include <LcardAdcSettings.h>

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>


namespace py = pybind11;
PYBIND11_MODULE(lcard, m) {
    m.doc() = "pybind11 lcard plugin";

    py::class_<LcardAdcReader>(m, "LcardAdcE14")
        .def(py::init<const LcardAdcSettings&>())
        .def("initDriverAdc", &LcardAdcReader::initDriverAdc)
        .def("configureAdc", &LcardAdcReader::configureAdc)
        .def("getReadings", &LcardAdcReader::getReadings);

    py::class_<LcardAdcSettings>(m, "LcardAdcE14Settings")
        .def(py::init<bool, double>())
        .def_readwrite("auto_init", &LcardAdcSettings::auto_init)
        .def_readwrite("drate", &LcardAdcSettings::drate);
}
