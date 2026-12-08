if(CONFIG_SHIELD_TKL4 AND CONFIG_ZMK_HID_INDICATORS)
    target_sources(app PRIVATE tkl4_indicators.c)
endif()