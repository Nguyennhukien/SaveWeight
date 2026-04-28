#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include "include/common/defineCommon.h"
#include "include/common/appenum.h"
#include "include/setting.h"

class Controller : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString path READ path WRITE setPath NOTIFY pathChanged)
    Q_PROPERTY(QString scanGroup READ scanGroup WRITE setScanGroup NOTIFY scanGroupChanged)
    Q_PROPERTY(QString pathTxt READ pathTxt WRITE setPathTxt NOTIFY pathTxtChanged)
    Q_PROPERTY(QString pathXml READ pathXml WRITE setPathXml NOTIFY pathXmlChanged)
    Q_PROPERTY(QString pathFolderTxt READ pathFolderTxt WRITE setPathFolderTxt NOTIFY pathFolderTxtChanged)
    Q_PROPERTY(QString pathFolderXml READ pathFolderXml WRITE setPathFolderXml NOTIFY pathFolderXmlChanged)
    Q_PROPERTY(QString station READ station WRITE setStation NOTIFY stationChanged)
    Q_PROPERTY(QString prefix READ prefix WRITE setPrefix NOTIFY prefixChanged)
    Q_PROPERTY(QString addressDulication READ addressDulication WRITE setAddressDulication NOTIFY addressDulicationChanged)
    Q_PROPERTY(bool isCheckAddressDulication READ isCheckAddressDulication WRITE setIsCheckAddressDulication NOTIFY isCheckAddressDulicationChanged)
    Q_PROPERTY(QString inputText READ inputText WRITE setInputText NOTIFY inputTextChanged)
    Q_PROPERTY(QString outputText READ outputText WRITE setOutputText NOTIFY outputTextChanged)
    Q_PROPERTY(QString outputText2 READ outputText2 WRITE setOutputText2 NOTIFY outputText2Changed)
    Q_PROPERTY(QString outputText3 READ outputText3 WRITE setOutputText3 NOTIFY outputText3Changed)
public:
    explicit Controller(QObject *parent = nullptr);
    virtual ~Controller();

    static Controller *getInstance();

    Q_INVOKABLE bool createFromTxt();
    Q_INVOKABLE bool createFromXML();
    Q_INVOKABLE bool createTextToText(int type, QString data);
    Q_INVOKABLE void getBrowser();
    Q_INVOKABLE bool savePath();
    QString path() const;
    QString scanGroup() const;
    QString pathTxt() const;
    QString pathXml() const;
    QString pathFolderTxt() const;
    QString pathFolderXml() const;
    QString station() const;
    QString prefix() const;
    QString addressDulication() const;

    bool isCheckAddressDulication() const;

    QString outputText() const;

    QString inputText() const;

    QString outputText2() const;

    QString outputText3() const;

signals:
    void pathChanged(QString path);
    void scanGroupChanged(QString scanGroup);
    void pathTxtChanged(QString pathTxt);
    void pathXmlChanged(QString pathXml);
    void pathFolderTxtChanged(QString pathFolderTxt);
    void pathFolderXmlChanged(QString pathFolderXml);  
    void stationChanged(QString station);

    void prefixChanged(QString prefix);

    void addressDulicationChanged(QString addressDulication);

    void isCheckAddressDulicationChanged(bool isCheckAddressDulication);

    void outputTextChanged(QString outputText);

    void inputTextChanged(QString inputText);

    void outputText2Changed(QString outputText2);

    void outputText3Changed(QString outputText3);

public slots:
    void setPath(QString path);
    void setScanGroup(QString scanGroup);
    void setPathTxt(QString pathTxt);
    void setPathXml(QString pathXml);
    void setPathFolderTxt(QString pathFolderTxt);
    void setPathFolderXml(QString pathFolderXml);

    void pathXMLChange(QString path);       // for test
    void setStation(QString station);
    void setPrefix(QString prefix);

    void setAddressDulication(QString addressDulication);

    void setIsCheckAddressDulication(bool isCheckAddressDulication);

    void setOutputText(QString outputText);
    void setInputText(QString inputText);
    void setOutputText2(QString outputText2);
    void setOutputText3(QString outputText3);

private:
    QString createOutputTextKEPserver(const QList<SptrRawData> &listData);
    QString createOutputTextScadaAndKEPServer(const QList<SptrRawData> &listData);
    QString convertTypeForKEPServer(const QString &type);
    QList<SptrRawData> convertRawDataApplicationToRawData(const QList<SptrRawDataApplication> &listRawDataApplication);
    static Controller *m_instance;


    QString m_path;
    QString m_scanGroup;
    QString m_pathTxt;
    QString m_pathXml;
    QString m_pathFolderTxt;
    QString m_pathFolderXml;
    QString m_station;
    QString m_prefix;
    QString m_addressDulication;
    bool m_isCheckAddressDulication;
    QString m_outputText;
    QString m_inputText;
    QString m_outputText2;
    QString m_outputText3;
};

#endif // CONTROLLER_H
