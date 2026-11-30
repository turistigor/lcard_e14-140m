#include "LcardAdcSettings.h"

LcardAdcSettings::LcardAdcSettings(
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

    uint32_t slot,
    uint32_t bufferPagesCount)
    : samleType(samleType)
    , frameSampleRateKhz(frameSampleRateKhz)
    , betweenFramesMs(betweenFramesMs)
    , timerScale(timerScale)
    , syncType(syncType)
    , syncSensitivity(syncSensitivity)
    , syncMode(syncMode)
    , syncChannel(syncChannel)
    , syncThrashold(syncThrashold)
    , channelsCount(channelsCount)
    , channels(channels)
    , irqEnabled(irqEnabled)
    , adcEnabled(adcEnabled)
    , slot(slot)
    , bufferPagesCount(bufferPagesCount)
{
}
