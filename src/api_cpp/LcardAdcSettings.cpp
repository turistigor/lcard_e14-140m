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

    uint64_t frameChannelsCount,
    ChannelsArray channels,

    bool irqEnabled,
    bool adcEnabled
): 
    samleType(samleType),
    frameSampleRateKhz(frameSampleRateKhz),
    betweenFramesMs(betweenFramesMs),
    timerScale(timerScale),
    syncType(syncType),
    syncSensitivity(syncSensitivity),
    syncMode(syncMode),
    syncChannel(syncChannel),
    syncThrashold(syncThrashold),
    frameChannelsCount(frameChannelsCount),
    channels(channels),
    irqEnabled(irqEnabled),
    adcEnabled(adcEnabled)
{ }
