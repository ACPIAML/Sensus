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

// Text for the HMI is UTF-8, and Length includes the terminator
struct QVICIF_Notification_Text {
    const char *Text;
    unsigned int Length;
};

/*
 * A notification, see QVICIFBuiltInSystemUI::RequestNotificationMessage.
 * Volvo's names for these are from the logs in QtArbiter.exe and HMIManager.exe.
 */
struct QVICIF_BuiltInSystemUI_Message_Param {
    unsigned char NotificationId;       // the app picks this, using it again replaces the old one
    signed char Priority;
    unsigned int ShowTrigger;           // 0 or 1
    unsigned int HideTrigger;           // 0 to 2, Duration only counts for 2
    unsigned int Duration;              // 0 short, 1 medium, 2 long, 3 extra long, 4 disclaimer
    unsigned int NotificationMethod;    // 0 banner, 1 dialog, 2 and 3 only in the notification center
    unsigned int PresentationType;      // 0 to 4. Buttons need 0, 2 or 4 and ExtraText needs 2, 3 or 4
    QVICIF_Notification_Text ButtonText[3];
    QVICIF_Notification_Text MainText;
    QVICIF_Notification_Text SubText;
    QVICIF_Notification_Text ExtraText;
    bool HistoryStacking;
    unsigned int TapAction;             // 0 or 1
    unsigned int IndicatorIconType;     // 0 none, 1 to 6 built in, 15 uses IndicatorIconPath
    unsigned char IndicatorLevel;       // 0 to 100
    QVICIF_Notification_Text IndicatorIconPath;
};

/*
 * What the tile shows while the app is minimized. It's blank until the app sends this.
 * None of the texts can be NULL. The HMI takes the icon from the package (IconPathMinimized).
 */
struct QVICIF_BuiltInSystemUI_App_Descriptions {
    QVICIF_Notification_Text MainText;
    QVICIF_Notification_Text SubText;
    QVICIF_Notification_Text ImagePath; // cover art, can be empty
    unsigned int SliderType;            // 0 to 2, 0 is no slider
    unsigned int ContentId;
    unsigned int PlayingTime;
    unsigned int Duration;
    bool Scrobbing;
};

typedef char QVICIF_App_Descriptions_Size[sizeof(QVICIF_BuiltInSystemUI_App_Descriptions) == 0x2C ? 1 : -1];
typedef char QVICIF_Message_Param_Size[sizeof(QVICIF_BuiltInSystemUI_Message_Param) == 0x60 ? 1 : -1];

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
    virtual void notifyPopupButtonID(unsigned char NotificationId, int ButtonId) {} // 0 to 2 are ButtonText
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
    bool RegisterAppDescriptions(QVICIF_BuiltInSystemUI_App_Descriptions &Descriptions) const;
    bool RequestNotificationMessage(QVICIF_BuiltInSystemUI_Message_Param &Param) const;
    bool RequestDiscardNotification(unsigned char NotificationId) const;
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
