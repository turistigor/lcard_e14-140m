#pragma once

#include <stdexcept>
#include <array>


enum class SyncType {
    DIGITAL_SYNC=0,
    RATE_SYNC,
    ANALOG_SYNC,
    NO_SINK,
};

enum class SyncSensitivity {
    ANALOG_SYNC_BY_LEVEL=0,
    ANALOG_SYNC_BY_EDGE
};

enum class SyncMode {
    HIGHER_OR_RISING=0,
    LOWER_OR_FALLING
};

enum class DataAquisitionType {
    SINGLE=0,
    CYCLIC
};

using ChannelsArray = std::array<uint64_t, 128>;

struct LcardAdcSettings {
    LcardAdcSettings() = delete;
    explicit LcardAdcSettings(
        DataAquisitionType samleType,
        double frameSampleRateKhz,
        double betweenFramesMs,
        double timerScale,

        SyncType syncType,
        SyncSensitivity syncSensitivity,
        SyncMode syncMode,
        uint64_t syncChannel,
        uint64_t syncThrashold,

        uint64_t channelsCount,
        ChannelsArray channels,

        bool irqEnabled,
        bool adcEnabled,

        uint32_t slot = 0,
        uint32_t bufferPagesCount = 2
    );
    ~LcardAdcSettings() = default;

    // params from ADC_PAR
    DataAquisitionType samleType;       // AutoInit
    double frameSampleRateKhz;          // dRate
    double betweenFramesMs;             // dKadr
    double timerScale;                  // dScale

    SyncType syncType;                  // SynchroType
    SyncSensitivity syncSensitivity;    // SynchroSensitivity
    SyncMode syncMode;                  // SynchroMode
    uint64_t syncChannel;               // AdChannel
    uint64_t syncThrashold;             // AdPorog

    uint16_t channelsCount;             // NCh
    std::array<uint64_t, 128> channels; // Chn

    bool irqEnabled;                    // IrqEna
    bool adcEnabled;                    // AdcEna

    // other params
    uint32_t slot;
    uint32_t bufferPagesCount;
};
