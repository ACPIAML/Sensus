project(NORDumper LANGUAGES CXX)

add_executable(NORDumper Main.cpp BackupData.cpp)

sensus_add_package_monitor(NORDumper
    PACKAGE_ID 0x0000011A
    PART_NUMBER NORD0001AA
    NAME "NORDumper2"
    VERSION 100108
    ICON icon.png
    TILE_ICON tile.png
)
