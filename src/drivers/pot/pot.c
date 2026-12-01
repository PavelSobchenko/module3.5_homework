#include "pot.h"

#define POT_EMA_ALPHA 0.15f

void initPot(Pot *p) {
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = p->unit,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &p->handle));

    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = p->atten,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(p->handle, p->channel, &chan_cfg));

    p->filtered = readPotRaw(p);
}

int32_t readPot(Pot *p) {
    int raw = readPotRaw(p);
    p->filtered += POT_EMA_ALPHA * (raw - p->filtered);
    return (int32_t)(p->filtered * (p->outMaxVal - p->outMinVal) / POT_IN_MAX + p->outMinVal + 0.5f);
}

int32_t readPotRaw(Pot *p) {
    int sum = 0, raw;
    for (int i = 0; i < 16; i++) {
        ESP_ERROR_CHECK(adc_oneshot_read(p->handle, p->channel, &raw));
        sum += raw;
    }
    return sum / 16;
}