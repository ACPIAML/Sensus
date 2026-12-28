project(SensusMonitor LANGUAGES CXX)

# qt monitor thingy
add_library(SensusMonitor STATIC Monitor.cpp)
add_library(Sensus::Monitor ALIAS SensusMonitor)

target_link_libraries(SensusMonitor PUBLIC Sensus::QtApp)
