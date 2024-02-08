#pragma once


struct LcardAdcSettings {
    LcardAdcSettings() = delete;
    explicit LcardAdcSettings(bool auto_init, double drate);
    ~LcardAdcSettings() = default;

    bool auto_init;
    double drate;
};
