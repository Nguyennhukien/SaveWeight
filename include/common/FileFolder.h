#ifndef FILEFOLDER_H
#define FILEFOLDER_H


#ifdef unix
#include <unistd.h>
#else
#include <direct.h>     // create/delete folder
#endif
#include <sys/stat.h>       // check folder is exists

#include <QString>
#include <QDebug>

class FileFolder
{
public:
    FileFolder();
    static bool createFolder(QString folder);
    static bool isFile(QString pathFile);
private:
    static bool isFolder(QString folder);
};

#endif // FILEFOLDER_H
