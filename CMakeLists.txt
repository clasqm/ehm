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

# Çeviriler: .qm dosyaları uygulama dizinindeki translations/ klasöründen
# okunur. lrelease varsa .ts dosyalarından derlenir (İngilizce her zaman
# temel/yedek dildir), yoksa depoda hazır duran .qm dosyaları kopyalanır.
set(EHM_TRANSLATIONS
    ehm_en
    ehm_es
    ehm_tr
)

set(EHM_TRANSLATION_DIR ${CMAKE_CURRENT_BINARY_DIR}/translations)
find_program(LRELEASE_EXECUTABLE NAMES lrelease lrelease-qt5)

set(EHM_QM_FILES "")
foreach(dil ${EHM_TRANSLATIONS})
    set(ts_file ${CMAKE_CURRENT_SOURCE_DIR}/src/translations/${dil}.ts)
    set(qm_file ${EHM_TRANSLATION_DIR}/${dil}.qm)
    if(LRELEASE_EXECUTABLE)
        add_custom_command(OUTPUT ${qm_file}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${EHM_TRANSLATION_DIR}
            COMMAND ${LRELEASE_EXECUTABLE} ${ts_file} -qm ${qm_file}
            DEPENDS ${ts_file}
            COMMENT "Çeviri derleniyor: ${dil}.ts"
            VERBATIM)
    else()
        set(kaynak_qm ${CMAKE_CURRENT_SOURCE_DIR}/src/translations/${dil}.qm)
        add_custom_command(OUTPUT ${qm_file}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${EHM_TRANSLATION_DIR}
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${kaynak_qm} ${qm_file}
            DEPENDS ${kaynak_qm}
            COMMENT "Çeviri kopyalanıyor: ${dil}.qm"
            VERBATIM)
    endif()
    list(APPEND EHM_QM_FILES ${qm_file})
endforeach()

add_custom_target(ceviriler ALL DEPENDS ${EHM_QM_FILES})
add_dependencies(ehm_qt5 ceviriler)

install(TARGETS ehm_qt5 RUNTIME DESTINATION bin)
install(FILES ${EHM_QM_FILES} DESTINATION share/ehm_qt5/translations)
