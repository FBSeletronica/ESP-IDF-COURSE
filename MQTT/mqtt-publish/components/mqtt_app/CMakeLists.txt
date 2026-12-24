set(requirements log)

# ESP-IDF 5.x: MQTT is part of ESP-IDF
# ESP-IDF 6.x: MQTT comes from the component registry (see idf_component.yml)
if(IDF_VERSION_MAJOR LESS 6)
    list(APPEND requirements mqtt)
endif()

idf_component_register(
    SRCS "mqtt_app.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES ${requirements}
)
