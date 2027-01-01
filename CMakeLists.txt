cmake_minimum_required(VERSION 3.22)
project(SensusSDK VERSION 1.0 LANGUAGES C CXX)

if (NOT ${CMAKE_SYSTEM_NAME} STREQUAL "Sensus")
    message(FATAL_ERROR "You should cross compile! Use -DCMAKE_TOOLCHAIN_FILE=\"cmake\\windows.cmake\"")
endif()

# include(cmake/windows.cmake)
message(STATUS "System:       ${CMAKE_SYSTEM_NAME}")
message(STATUS "Version:      ${CMAKE_SYSTEM_VERSION}")
message(STATUS "Processor:    ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "C compiler:   ${CMAKE_C_COMPILER}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Linker:       ${CMAKE_LINKER}")
message(STATUS "Archiver:     ${CMAKE_AR}")
message(STATUS "Cross:        ${CMAKE_CROSSCOMPILING}")
message(STATUS "Generator:    ${CMAKE_GENERATOR}")
message(STATUS "Platform:     ${CMAKE_GENERATOR_PLATFORM}")
message(STATUS "Toolset:      ${CMAKE_GENERATOR_TOOLSET}")
message(STATUS "SDK:          ${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}")

include_directories("include")

include(cmake/qt.cmake)
include(cmake/package.cmake)

# now the actual things
add_subdirectory("def")
add_subdirectory("crt")
add_subdirectory("qt-sdk")

option(SENSUS_BUILD_APPS "Build the samples and tools too" ON)
if (SENSUS_BUILD_APPS)
    add_subdirectory("samples")
    add_subdirectory("tools")

    # for some testing stuff I have available
    # these folders are not in the repository, see .gitignore
    file(GLOB APPS "apps/*/CMakeLists.txt" "local/*/CMakeLists.txt")
    foreach(APP_FILE ${APPS})
        get_filename_component(APP_DIR "${APP_FILE}" DIRECTORY)
        add_subdirectory("${APP_DIR}")
    endforeach()
endif()

# our end goal is to generate a full CMake package
include(CMakePackageConfigHelpers)
get_property(SDK_LIBRARIES GLOBAL PROPERTY SDK_LIBRARIES)
configure_package_config_file(
    cmake/SensusConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/SensusConfig.cmake"
    INSTALL_DESTINATION Lib/cmake/Sensus
)

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/SensusConfig.cmake" DESTINATION Lib/cmake/Sensus)
install(FILES
    cmake/package.cmake cmake/utf16.ps1 cmake/qt.cmake cmake/windows.cmake cmake/overrides.cmake
    DESTINATION Lib/cmake/Sensus
)
install(DIRECTORY cmake/Platform DESTINATION Lib/cmake/Sensus)
install(DIRECTORY include/ DESTINATION Include)
install(FILES "$<TARGET_FILE:minicrt>" "$<TARGET_FILE:SensusQtApp>" "$<TARGET_FILE:SensusMonitor>" DESTINATION Lib/arm)
install(DIRECTORY qt-sdk/monitor/qml qt-sdk/monitor/fonts DESTINATION Monitor)

# Only the headers of Qt are needed, include/ has files that point to the ones in src/
foreach(QT_MODULE qtbase qtdeclarative)
    if (QT_MODULE STREQUAL "qtbase")
        set(QT_SOURCE "${SENSUS_QT_DIR}")
    else()
        set(QT_SOURCE "${SENSUS_QTDECLARATIVE_DIR}")
    endif()
    install(DIRECTORY "${QT_SOURCE}/include" DESTINATION "Qt/${QT_MODULE}")
    install(DIRECTORY "${QT_SOURCE}/src" DESTINATION "Qt/${QT_MODULE}" FILES_MATCHING PATTERN "*.h")
    file(GLOB QT_LICENSES "${QT_SOURCE}/LICENSE*" "${QT_SOURCE}/LGPL*")
    install(FILES ${QT_LICENSES} DESTINATION "Qt/${QT_MODULE}")
endforeach()
