#ifndef CLASSIFY_H
#define CLASSIFY_H
#include<qlist.h>
#include <filesystem>
#include <QDir>
#include <QFileInfo>
#include <QFileInfoList>
#include <QStringList>
#include<qdebug.h>
#include <QDirIterator>
#include <qmessagebox.h>
//按县将成果分类
class DataClassify
{
public:
	static QList<QString> DataClassify::getFilePathForFilter(QString inputPath, const QStringList& suffixList,QList<QString> textList);
	static QString classifyXlsx(const QString allDataPath, QString outputTopDir);
	static QString classifyXlsx2(const QString allDataPath, QString outputTopDir);
	//*static QString classifyPic(QString allDataPath, QString outputTopDir);
	static void clearDirectory(const QString& dirPath);
	static QList<QString> getSubDirForDirname(const QString& rootDir, QString dirName);
};






#endif // !CLASSIFY_H
