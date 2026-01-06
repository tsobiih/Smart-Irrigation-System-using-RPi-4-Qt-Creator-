# Specify CMAKE version
cmake_minimum_required(VERSION 3.16)

# Define the project name and the language used
project(SmartIrrigationSystem CXX)

# tell the CMAKE to generate MOC files automatically required for QObject
set(CMAKE_AUTOMOC ON)

# Specify that the project use c++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==========================================
# Native Build Setup
# ==========================================
# شيلنا المسارات الهارد كود، CMake هيدور في مسارات النظام الطبيعية

# Find Qt component
find_package(Qt5 REQUIRED COMPONENTS Core Network DBus)

# Find Raspberry Pi libraries
# شيلنا CMAKE_SYSROOT وحطينا المسارات الطبيعية
find_library(PIGPIOD_IF2_LIBRARY 
    NAMES pigpiod_if2
    PATHS 
    /usr/local/lib
    /usr/lib
    NO_DEFAULT_PATH
)

if(NOT PIGPIOD_IF2_LIBRARY)
    message(FATAL_ERROR "pigpiod_if2 library not found!")
endif()

# ضيفنا مسار الهيدر الطبيعي
include_directories(/usr/local/include)

# ------------------- Common Sensor Libraries -------------------
set(SENSOR_LIBS Qt5::Core Qt5::DBus pthread rt pigpio ${PIGPIOD_IF2_LIBRARY})

# =============================================================
# 1. تعريف المكتبات (AdsLib) لازم يكون الأول قبل أي حد يستخدمها
# =============================================================

# ------------------- ADS1115 Component (Library) -------------------
add_library(AdsLib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/component/ADS1115/ADSControl.cpp
)

target_link_libraries(AdsLib PRIVATE Qt5::Core Qt5::DBus)
target_include_directories(AdsLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/component/ADS1115)


# =============================================================
# 2. تعريف البرامج (Executables)
# =============================================================

# ------------------- Server -------------------
add_executable(serverf
    ${CMAKE_CURRENT_SOURCE_DIR}/server/DbusServices.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/server/MultiThreadServer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/server/server_main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/client/Client_Handler.cpp
    
    # Interface files
    ${CMAKE_CURRENT_SOURCE_DIR}/component/dht_sensor/dhtsensor_interface.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/rain_sensor/rainsensor_interface.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/soil_moisture/soilmoisture_interface.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/water_bump/waterbump_interface.cpp
)

# AdsLib متعرفة فوق، فدلوقتي ينفع نربطها هنا
target_link_libraries(serverf PRIVATE Qt5::Core Qt5::Network Qt5::DBus AdsLib)
target_include_directories(serverf PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/server
    ${CMAKE_CURRENT_SOURCE_DIR}/component/dht_sensor
    ${CMAKE_CURRENT_SOURCE_DIR}/component/rain_sensor
    ${CMAKE_CURRENT_SOURCE_DIR}/component/soil_moisture
    ${CMAKE_CURRENT_SOURCE_DIR}/component/water_bump
)

# ------------------- DHT Sensor -------------------
add_executable(dhtf
    ${CMAKE_CURRENT_SOURCE_DIR}/component/dht_sensor/dhtsensor_main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/dht_sensor/DHTSensor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/dht_sensor/dhtsensor_adaptor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/dht_sensor/dhtsensor_interface.cpp
)
target_link_libraries(dhtf PRIVATE ${SENSOR_LIBS})
target_include_directories(dhtf PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/component/dht_sensor)

# ------------------- Rain Sensor -------------------
add_executable(rainf
    ${CMAKE_CURRENT_SOURCE_DIR}/component/rain_sensor/rainsensor_main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/rain_sensor/RainSensor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/rain_sensor/rainsensor_adaptor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/rain_sensor/rainsensor_interface.cpp
)
target_link_libraries(rainf PRIVATE ${SENSOR_LIBS})
target_include_directories(rainf PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/component/rain_sensor)

# ------------------- Soil Moisture Sensor -------------------
add_executable(soilf
    ${CMAKE_CURRENT_SOURCE_DIR}/component/soil_moisture/soilmoisture_main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/soil_moisture/SoilMoisture.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/soil_moisture/soilmoisture_adaptor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/soil_moisture/soilmoisture_interface.cpp
)
# AdsLib مربوطة هنا برضو
target_link_libraries(soilf PRIVATE ${SENSOR_LIBS} AdsLib)
target_include_directories(soilf PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/component/soil_moisture)

# ------------------- Water Bump / Motor -------------------
add_executable(motorf
    ${CMAKE_CURRENT_SOURCE_DIR}/component/water_bump/waterbump_main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/water_bump/WaterBump.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/water_bump/waterbump_adaptor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/component/water_bump/waterbump_interface.cpp
)
target_link_libraries(motorf PRIVATE ${SENSOR_LIBS})
target_include_directories(motorf PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/component/water_bump)
