#include "MathUtils.h"
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>




QString Utils::getSHPPath(QString root, QString type)
{
	if (root.isEmpty() || type.isEmpty())
        return QString();

    QDir rootDir(root);
    if (!rootDir.exists())
        return QString();

    QDirIterator it(
        root,
        QStringList() << "*.shp",
        QDir::Files,
        QDirIterator::Subdirectories
    );

    while (it.hasNext())
    {
        it.next();
        QFileInfo info = it.fileInfo();

        // 文件名（不含路径）包含 type
        if (info.fileName().contains(type, Qt::CaseInsensitive))
        {
            return info.absoluteFilePath(); // 找到第一个就返回
        }
    }

    return QString(); // 没找到
}


