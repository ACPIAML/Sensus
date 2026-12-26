project(SensusMonitor LANGUAGES CXX)

# qt monitor thingy
add_library(SensusMonitor STATIC Host.cpp Monitor.cpp)
add_library(Sensus::Monitor ALIAS SensusMonitor)

target_compile_definitions(SensusMonitor PUBLIC QT_NO_EXCEPTIONS)

target_link_libraries(SensusMonitor PUBLIC
    minicrt
    Sensus::QtHeaders
    Sensus::Qt5Core
    Sensus::Qt5Gui
    Sensus::Qt5Qml
    Sensus::Qt5Quick
    Sensus::QtVictoriaIF
)
