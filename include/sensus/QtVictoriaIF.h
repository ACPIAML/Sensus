/**
 * @file include\sensus\QtVictoriaIF.h
 * @brief QTVictoriaIF.DLL
 */

#ifndef _QTVICTORIAIF_H
#define _QTVICTORIAIF_H 1

#include <windows.h>

namespace QtVictoriaIF_Common {
    // TODO: Expand on this!
    enum QVICIF_WIDGET_STATE {
        Maximized = 3,
        Suspend = 7
    };
};

class AbstractQVICIFBuiltInSystemUICallBack {
    // TODO: get the other names
public:
    virtual void unknown0() {}
    virtual void unknown1() {}
    virtual void unknown2() {}
    virtual void unknown3() {}
    virtual void unknown4() {}
    virtual void unknown5() {}
    virtual void notifyWillSetWidgetState() {}
    virtual void notifyDidSetWidgetState() {}
    virtual void unknown8() {}
    virtual void unknown9() {}
    virtual void unknown10() {}
    virtual void unknown11() {}
    virtual void unknown12() {}
    virtual void unknown13() {}
    virtual void unknown14() {}
};

class QVICIFBuiltInSystemUI {
public:
    enum QVICIF_PAUSING_RESULT {
        NoCapture = 1
    };

    enum QVICIF_DRAWING_RESULT {
        FirstDrawCompleted = 0,
        NoDraw = 1
    };

    static QVICIFBuiltInSystemUI *GetInstance();
    void Initialize();
    bool AddEventCallback(const AbstractQVICIFBuiltInSystemUICallBack *Callback);
    bool DeleteEventCallback(const AbstractQVICIFBuiltInSystemUICallBack *Callback);
    bool ReportWillSetWidgetStateCompleted(QVICIF_PAUSING_RESULT Result) const;
    bool ReportDidSetWidgetStateCompleted(QVICIF_DRAWING_RESULT Result) const;
};

class QVICIFUserInterface {
public:
    static QVICIFUserInterface *GetInstance();
    QtVictoriaIF_Common::QVICIF_WIDGET_STATE GetWidgetState() const;
};

class QVICIFQexecIdManager {
public:
    static QVICIFQexecIdManager *GetInstance();
    unsigned int GetQexecId() const;
};

#endif
