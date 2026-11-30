#include <LcardAdcReader.h>
#include <LcardAdcSettings.h>

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;
PYBIND11_MODULE(lcard, m)
{
    m.doc() = "pybind11 lcard plugin";

    py::class_<LcardAdcReader>(m, "LcardAdcE14")
        .def(py::init<const LcardAdcSettings&>())
        .def("start", &LcardAdcReader::start)
        .def("stop", &LcardAdcReader::stop)
        .def("readAllChannelsLast", &LcardAdcReader::readAllChannelsLast);

    py::register_local_exception<LcardAdcReaderError>(m, "LcardAdcE14Error");

    // Constructors were duplicated to implement defaults args in python
    py::class_<LcardAdcSettings>(m, "LcardAdcE14Settings")
        .def(py::init<DataAquisitionType, double, double, double, SyncType, SyncSensitivity, SyncMode, uint64_t, uint64_t, uint64_t, ChannelsArray, bool, bool, uint32_t, uint32_t>())
        .def(py::init<DataAquisitionType, double, double, double, SyncType, SyncSensitivity, SyncMode, uint64_t, uint64_t, uint64_t, ChannelsArray, bool, bool, uint32_t>())
        .def(py::init<DataAquisitionType, double, double, double, SyncType, SyncSensitivity, SyncMode, uint64_t, uint64_t, uint64_t, ChannelsArray, bool, bool>())

        .def_readwrite("sample_type", &LcardAdcSettings::samleType)
        .def_readwrite("frame_sample_rate_khz", &LcardAdcSettings::frameSampleRateKhz)
        .def_readwrite("between_frames_ms", &LcardAdcSettings::betweenFramesMs)
        .def_readwrite("timer_scale", &LcardAdcSettings::timerScale)

        .def_readwrite("sync_type", &LcardAdcSettings::syncType)
        .def_readwrite("sync_sensitivity", &LcardAdcSettings::syncSensitivity)
        .def_readwrite("sync_mode", &LcardAdcSettings::syncMode)
        .def_readwrite("sync_channel", &LcardAdcSettings::syncChannel)
        .def_readwrite("sync_thrashold", &LcardAdcSettings::syncThrashold)

        .def_readwrite("channelsCount", &LcardAdcSettings::channelsCount)
        .def_readwrite("channels", &LcardAdcSettings::channels)

        .def_readwrite("irq_enabled", &LcardAdcSettings::irqEnabled)
        .def_readwrite("adc_enabled", &LcardAdcSettings::adcEnabled)

        .def_readwrite("slot", &LcardAdcSettings::slot)
        .def_readwrite("buffer_pages_count", &LcardAdcSettings::bufferPagesCount);

    py::enum_<DataAquisitionType>(m, "DataAquisitionType")
        .value("SINGLE", DataAquisitionType::SINGLE)
        .value("CYCLIC", DataAquisitionType::CYCLIC);

    py::enum_<SyncType>(m, "SyncType")
        .value("DIGITAL_SYNC", SyncType::DIGITAL_SYNC)
        .value("RATE_SYNC", SyncType::RATE_SYNC)
        .value("ANALOG_SYNC", SyncType::ANALOG_SYNC)
        .value("NO_SINK", SyncType::NO_SINK);

    py::enum_<SyncSensitivity>(m, "SyncSensitivity")
        .value("ANALOG_SYNC_BY_LEVEL", SyncSensitivity::ANALOG_SYNC_BY_LEVEL)
        .value("ANALOG_SYNC_BY_EDGE", SyncSensitivity::ANALOG_SYNC_BY_EDGE);

    py::enum_<SyncMode>(m, "SyncMode")
        .value("HIGHER_OR_RISING", SyncMode::HIGHER_OR_RISING)
        .value("LOWER_OR_FALLING", SyncMode::LOWER_OR_FALLING);
}
