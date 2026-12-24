# The legacy I2S driver (driver/i2s.h) was removed in ESP-IDF 6
if(IDF_VERSION_MAJOR GREATER_EQUAL 6)
    message(FATAL_ERROR "This example needs ESP-IDF 5.5. With ESP-IDF 6, use I2S/i2s_mic_inmp441_read")
endif()

idf_component_register(SRCS "main.c"
                    INCLUDE_DIRS ".")
