Sometimes, Qt dev is hard and all you want is just to do some random stuff!
In cases like this, qt-sdk contains a helper library called Monitor that you can link to.

Put your code in AppMain (see include/sensus/monitor.h) and use sensus_add_package_monitor
instead of sensus_add_package. It links to Sensus::Monitor for you:

    project(MyApp LANGUAGES CXX)
    add_executable(MyApp Main.cpp)

    sensus_add_package_monitor(MyApp
        PACKAGE_ID 0x00000120
        PART_NUMBER MYAP0001AA
        NAME "My App"
        ICON icon.png
        TILE_ICON tile.png
    )

See tools/NORDumper for an example.
