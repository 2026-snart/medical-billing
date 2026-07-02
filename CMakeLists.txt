cmake_minimum_required(VERSION 3.16)
project(MedicalBillingSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets Sql REQUIRED)

add_executable(MedicalBillingSystem
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/Database.cpp
    src/Database.h
    src/InvoiceGenerator.cpp
    src/InvoiceGenerator.h
)

target_link_libraries(MedicalBillingSystem PRIVATE Qt6::Widgets Qt6::Sql)

# Put the .exe and the database right next to each other so the whole
# thing stays portable on a flash drive.
set_target_properties(MedicalBillingSystem PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
