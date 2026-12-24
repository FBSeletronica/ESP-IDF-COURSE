# For more information about build system see
# https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html
# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(mpu6050)

# The mpu6050 component (1.2.1) uses the legacy I2C driver but does not declare it,
# so the dependency is added here.
idf_component_get_property(mpu6050_lib espressif__mpu6050 COMPONENT_LIB)
idf_component_get_property(driver_lib driver COMPONENT_LIB)
target_link_libraries(${mpu6050_lib} PRIVATE ${driver_lib})
