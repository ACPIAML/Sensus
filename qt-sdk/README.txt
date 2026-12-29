Two libraries that make Qt apps easier.

App (Sensus::QtApp)
-------------------
Takes care of everything Volvo wants from an app: startup, opening and closing the tile, and
loading your page in the background so that the tile opens quickly. The rest is normal Qt.

Make a class (see include/sensus/app.h) and put your page in qml/main.qml:

    #include <sensus/app.h>

    class MyApp : public SensusApp {
    public:
        MyApp() : SensusApp("My app") {}
        virtual void called(const QString &name, const QVariant &value) {
            log("QML called %s", qPrintable(name));
        }
    };

    SENSUS_APP(MyApp)

And in CMakeLists.txt:

    project(MyApp LANGUAGES CXX)
    add_executable(MyApp MyApp.cpp)
    target_link_libraries(MyApp Sensus::QtApp)

    sensus_add_package(MyApp
        PACKAGE_ID 0x00000120
        PART_NUMBER MYAP0001AA
        NAME "My app"
        ICON icon.png
        TILE_ICON tile.png
        DIRECTORIES qml
    )

- main.qml fills the tile below its title. "app" is the tile: app.title and app.call(name, value).
- Q_OBJECT isn't supported, so use app.call to get from QML to C++. For the other way around, put
  a QQmlPropertyMap or a model in view()->rootContext(), in your constructor.
- The HMI draws the tile while it's minimized: your icon, the title and one more line that you can
  change with setStatus("...").
- The log is \UH10\<exe name>.txt, with the time since startup in front of every line.

See samples/qt for an example.

Notifications are shown by the HMI, also when the app is minimized:

    SensusNotification message("Could not start", "Restart your system");
    message.style = SensusNotification::Dialog;     // Banner is the default
    message.buttons << "Retry" << "Close";
    message.show();

notificationButton(id, button) in your class is called when a button is touched, the first one is 0.
See samples/notifications, where you can try all of the options.

To edit the QML in Qt Creator, open the .qmlproject (samples/qt/SampleQt.qmlproject, or Monitor's
and Coconut Dumper's) with a desktop kit:
- qml/main.qml is the page that goes in the car. Open that one in Design mode, and build the
  package again after saving.
- Run shows the page in its tile on your PC, using preview.qml in place of the C++.
- dummydata has what the C++ normally gives the page. counter.qml is "counter" in the page.
None of this goes in the package except for the qml folder. For your own app, copy
SampleQt.qmlproject, preview.qml and dummydata from the sample.
The car has Qt 5.1, so only import QtQuick 2.0 or 2.1 and don't use newer JavaScript (let, =>).

Monitor (Sensus::Monitor)
-------------------------
Sometimes, Qt dev is hard and all you want is just to do some random stuff!
In cases like this, Monitor gives you a log on the screen, and ways to ask for input.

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
