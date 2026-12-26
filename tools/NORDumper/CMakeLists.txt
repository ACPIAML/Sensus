project(NORDumper LANGUAGES CXX)

add_executable(NORDumper Main.cpp BackupData.cpp)

sensus_add_package_monitor(NORDumper
    PACKAGE_ID 0x00000114
    PART_NUMBER NORD0001AA
    NAME "NORDumper"
    VERSION 100101
    ICON icon.png
    TILE_ICON tile.png
)
