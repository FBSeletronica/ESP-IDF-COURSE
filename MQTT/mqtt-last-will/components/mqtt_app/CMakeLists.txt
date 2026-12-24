set(dependencias log)

# ESP-IDF 5.x: o MQTT faz parte do ESP-IDF
# ESP-IDF 6.x: o MQTT vem do registro de componentes (ver idf_component.yml)
if(IDF_VERSION_MAJOR LESS 6)
    list(APPEND dependencias mqtt)
endif()

idf_component_register(
    SRCS "mqtt_app.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES ${dependencias}
)
