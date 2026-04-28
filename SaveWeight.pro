QT += quick
CONFIG += c++11
QT += xml

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Refer to the documentation for the
# deprecated API to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS
DEFINES += ENABLE_COMMENT

win32 {
    DEFINES += WIN_BUILD
}
OBJECTS_DIR     = .obj
MOC_DIR         = .moc
RCC_DIR         = .rcc
QMAKE_CLEAN     += $(TARGET) $(OBJECTS_DIR) $(MOC_DIR) $(RCC_DIR)

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        src/setting.cpp \
        src/main.cpp \
        src/AppEngine.cpp \
        src/WorkWithFile.cpp \
        src/XML.cpp \
        src/controller/Controller.cpp \
        src/common/FileFolder.cpp \
        src/controller/ControllerConvertAddress.cpp \
        src/controller/ControllerCommon.cpp




# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


HEADERS += \
    include/AppEngine.h \
    include/WorkWithFile.h \
    include/XML.h \
    include/common/defineCommon.h \
    include/controller/Controller.h \
    include/common/FileFolder.h \
    include/controller/ControllerConvertAddress.h \
    include/common/appenum.h \
    include/controller/ControllerCommon.h \
    include/setting.h
#release
#C:\Qt\Qt5.14.2\5.14.2\mingw73_64\bin\windeployqt.exe --qmldir C:\Users\CTCT\Documents\09_CrreateVariableDataSchneiderHMI\qml C:\Users\CTCT\Documents\build-CreateVariableDataSchneiderHMI-Desktop_Qt_5_14_2_MinGW_64_bit-Release\release\CreateVariableDataSchneiderHMI.exe
#C:\Qt\Qt5.14.2\5.14.2\mingw73_64\bin\windeployqt.exe --qmldir G:\01_Code\Qt\CreateVariableDataSchneider\qml G:\01_Code\Qt\build-CreateVariableDataSchneider-Desktop_Qt_5_14_2_MinGW_64_bit-Release\release\CreateVariableDataSchneider.exe
# Copy tách riêng từng dấu cách

RESOURCES += qml.qrc \
    image.qrc

#DISTFILES += \
#    qml/Base/BaseButtonHeader.qml

#DISTFILES += qml.qrc

#DISTFILES += \
#    qml/ScreenForConvertAddress.qml

#DISTFILES += \
#    qml/Base/BaseRadioButton.qml
