project(SampleQt LANGUAGES CXX)

add_executable(SampleQt Sample.cpp)
target_link_libraries(SampleQt Sensus::QtApp)

sensus_add_package(SampleQt
    PACKAGE_ID 0x00000121
    PART_NUMBER SMPL0001AA
    NAME "Qt sample"
    VERSION 100101
    ICON icon.png
    TILE_ICON tile.png
    DIRECTORIES qml
)
