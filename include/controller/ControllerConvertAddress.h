#ifndef CONTROLLERCONVERTADDRESS_H
#define CONTROLLERCONVERTADDRESS_H

#include <QObject>
#include <QString>
#include <include/common/appenum.h>

class ControllerConvertAddress : public QObject
{
    Q_OBJECT
    Q_PROPERTY(AppEnum::typeData type READ type WRITE setType NOTIFY typeChanged)
    Q_PROPERTY(QString textOutput READ textOutput WRITE setTextOutput NOTIFY textOutputChanged)
    Q_PROPERTY(QString textOutputAddrScada READ textOutputAddrScada WRITE setTextOutputAddrScada NOTIFY textOutputAddrScadaChanged)
    Q_PROPERTY(AppEnum::typeChoose typeChoose READ typeChoose WRITE setTypeChoose NOTIFY typeChooseChanged)

public:
    ControllerConvertAddress();
    virtual ~ControllerConvertAddress();

    static ControllerConvertAddress *getInstance();

    AppEnum::typeData type() const;

    Q_INVOKABLE void convert(QString textInput);

    QString textOutput() const;

    AppEnum::typeChoose typeChoose() const;

    QString textOutputAddrScada() const;


public slots:
    void setType(AppEnum::typeData type);

    void setTextOutput(QString textOutput);

    QString convertData(AppEnum::typeData type);

    void setTypeChoose(AppEnum::typeChoose typeChoose);

    void setTextOutputAddrScada(QString textOutputAddrScada);

signals:
    void typeChanged(AppEnum::typeData type);

    void textOutputChanged(QString textOutput);

    void typeChooseChanged(AppEnum::typeChoose typeChoose);

    void textOutputAddrScadaChanged(QString textOutputAddrScada);

private:
    static ControllerConvertAddress *m_instance;

    AppEnum::typeData m_type;
    QString m_textOutput;
    AppEnum::typeChoose m_typeChoose;
    QString m_textOutputAddrScada;
};

#endif // CONTROLLERCONVERTADDRESS_H
