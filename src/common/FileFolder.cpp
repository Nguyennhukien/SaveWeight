#include "include/common/FileFolder.h"
#include <QFile>

FileFolder::FileFolder()
{

}

bool FileFolder::isFolder(QString folder)
{
    bool result = false;

    const char* dir = folder.toStdString().c_str();
    struct stat sb;
    if (stat(dir, &sb) == 0) {
        qInfo() << "The path is valid!";
        result = true;
    } else {
        result = false;
    }

    return result;
}

bool FileFolder::createFolder(QString folder)
{
    qInfo() << "FileFolder::createFolder";
    if(isFolder(folder))
        return true;

    const char* nameFolder = folder.toStdString().c_str();
#ifdef unix
    if(mkdir(nameFolder, 0777) == -1) {
#else
    if(mkdir(nameFolder) == -1){
#endif
        qInfo() << "Error create folder " << strerror(errno);
        return false;
    }
    return true;
}

bool FileFolder::isFile(QString pathFile)
{
    return QFile::exists(pathFile);
}
