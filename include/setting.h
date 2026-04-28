#ifndef SETTING_H
#define SETTING_H

#include <QObject>

class Setting : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int offsetModbus READ offsetModbus WRITE setOffsetModbus NOTIFY offsetModbusChanged)
    Q_PROPERTY(QString pathKepServer READ pathKepServer WRITE setPathKepServer NOTIFY pathKepServerChanged)

public:
    explicit Setting(QObject *parent = nullptr);
    virtual ~Setting();

    int offsetModbus() const;

    static Setting *getInstance();

    QString pathKepServer() const;

    QString getBrowserPathScada() const;

    QString getNodeIdScada() const;

public slots:
    void setOffsetModbus(int offsetModbus);

    void setPathKepServer(QString pathKepServer);

signals:

    void offsetModbusChanged(int offsetModbus);

    void pathKepServerChanged(QString pathKepServer);

private:
    static Setting *m_instance;
    int m_offsetModbus;
    QString m_pathKepServer;
    QString m_browserPathScada;
    QString m_nodeIdScada;
};

#endif // SETTING_H
