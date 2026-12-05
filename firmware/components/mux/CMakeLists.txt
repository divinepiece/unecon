idf_component_register(
    SRCS "mux.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES esp_driver_gpio esp_adc
)