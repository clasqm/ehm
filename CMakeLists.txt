cmake_minimum_required(VERSION 3.5)

project(ehm_qt5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

set(EHM_SOURCES
    src/main.cpp
    src/ehm.cpp
    src/hakkinda.cpp
)

set(EHM_HEADERS
    src/ehm.h
    src/hakkinda.h
)

set(EHM_FORMS
    src/ehm.ui
    src/hakkinda.ui
)

add_executable(ehm_qt5
    ${EHM_SOURCES}
    ${EHM_HEADERS}
    ${EHM_FORMS}
)

target_include_directories(ehm_qt5 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(ehm_qt5 Qt5::Widgets)

find_library(MATH_LIBRARY m)
if(MATH_LIBRARY)
    target_link_libraries(ehm_qt5 ${MATH_LIBRARY})
endif()

# Çeviriler (.qm) çalışma zamanında uygulama dizinindeki translations/
# klasöründen okunur; derleme dizinine kopyalanır.
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/src/translations
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

install(TARGETS ehm_qt5 RUNTIME DESTINATION bin)
install(DIRECTORY src/translations DESTINATION share/ehm_qt5)
