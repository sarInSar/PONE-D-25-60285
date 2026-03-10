#include "DataClassify.h"


QList<QString> DataClassify::getFilePathForFilter(QString inputPath, const QStringList& suffixList, QList<QString> textList)
{
	
    QList<QString> result;

    QDir dir(inputPath);
    if (!dir.exists())
        return result;

    // 1. 获取当前目录下符合后缀的文件
    QFileInfoList fileList = dir.entryInfoList(
        suffixList,
        QDir::Files | QDir::NoSymLinks
    );

    for (const QFileInfo& fi : fileList)
    {
        QString fileName = fi.fileName();

        // 2. 文件名关键字过滤（如果提供了）
        bool matchText = textList.isEmpty();
        for (const QString& key : textList)
        {
            if (fileName.contains(key, Qt::CaseInsensitive))
            {
                matchText = true;
                break;
            }
        }

        if (matchText)
            result.append(fi.absoluteFilePath());
    }

    // 3. 递归遍历子目录
    QFileInfoList subDirList = dir.entryInfoList(
        QDir::Dirs | QDir::NoDotAndDotDot
    );

    for (const QFileInfo& subDir : subDirList)
    {
        result.append(
            getFilePathForFilter(
                subDir.absoluteFilePath(),
                suffixList,
                textList
            )
        );
    }

    return result;
}

QString  DataClassify::classifyXlsx(const QString allDataPath, QString outputTopDir)
{
    //获取断面表格
    QStringList suffix;
    suffix << "*.xlsx" << "*.slx";
    QList<QString> textList;
    textList << QString::fromLocal8Bit("断面表");
    QList<QString> xlsxList = DataClassify::getFilePathForFilter(allDataPath, suffix, textList);

    qDebug() << "sectionNum:" << xlsxList.size();

    QList<QString> countyInfoList;
    DataClassify::clearDirectory(outputTopDir);
    int processed = 0;

    //-------------------------------照片分类信息-------------
    QString dirName = QString::fromLocal8Bit("阻水建筑物照片");
    QList<QString> allPicPathList = getSubDirForDirname(allDataPath, dirName);


    //获取照片
    QStringList suffixPic;
    suffixPic << "*.jpg" << "*.JPG"
        << "*.png" << "*.PNG"
        << "*.jpeg" << "*.JPEG"
        << "*.bmp" << "*.BMP"
        << "*.tif" << "*.TIF"
        << "*.tiff" << "*.TIFF"
        << "*.gif" << "*.GIF"
        << "*.webp" << "*.WEBP";
    QList<QString> textListPic;
    QList<QString> picList;
    for (int i = 0; i < allPicPathList.size(); i++)
    {
        picList.append( DataClassify::getFilePathForFilter(allPicPathList[i], suffixPic, textListPic));
    }
    

    qDebug() << "PicNum:" << picList.size();
    int processedPic = 0;
    //----------------------------------------照片分类信息-----------------------
    

    //对断面表进行分类
    for (int i = 0; i < xlsxList.size(); i++)
    {
        QString fullSectionCode = xlsxList[i].split("/").last().split("-").last().left(20);
        QString code = xlsxList[i].split("/").last().split("-").last().left(6);
        QString name = xlsxList[i].split("/").last().split("-").first().left(3);
        //获取流域代码
        QStringList parts = xlsxList[i].split("/");
        QString oldRvCode = parts.at(parts.size() - 2).split("_").last().left(18);

        if (name == QString::fromLocal8Bit("红花岗") || code == QString::fromLocal8Bit("520302"))
        {
            name = QString::fromLocal8Bit("红花岗区");
        }
        if (name == QString::fromLocal8Bit("务川仡"))
        {
            name = QString::fromLocal8Bit("务川县");
        }
        if (name == QString::fromLocal8Bit("凤岗县"))
        {
            name = QString::fromLocal8Bit("凤冈县");
        }
        if (name == QString::fromLocal8Bit("沿河土"))
        {
            name = QString::fromLocal8Bit("沿河县");
        }
        if (name == QString::fromLocal8Bit("松桃苗"))
        {
            name = QString::fromLocal8Bit("松桃县");
        }
        if (code == QString::fromLocal8Bit("522631"))
        {
            name = QString::fromLocal8Bit("黎平县");
        }
        if (name == QString::fromLocal8Bit("三都水"))
        {
            name = QString::fromLocal8Bit("三都县");
        }
        if (code == QString::fromLocal8Bit("520523"))
        {
            name = QString::fromLocal8Bit("金沙县");
        }

        QString countyNameAndCode = code + "_" + name + "/" + oldRvCode;

        if (!countyInfoList.contains(countyNameAndCode))
        {
            countyInfoList.append(countyNameAndCode);//不存在则添加，同时创建目录
            QDir countyDir(outputTopDir);
            countyDir.mkpath(countyNameAndCode);


            
            //复制文件
            QString dstFile = countyDir.absolutePath() + "/" + countyNameAndCode + "/" + QFileInfo(xlsxList[i]).fileName();
            if (!QFile::copy(xlsxList[i], dstFile)) {
                QString baseName = QFileInfo(xlsxList[i]).completeBaseName();
                QString suffixTmp = QFileInfo(xlsxList[i]).suffix();
                QString dstFile = countyDir.absolutePath() + "/" + baseName + "_" + QString::number(i) + "." + suffixTmp;
                QFile::copy(xlsxList[i], dstFile);
                processed++;
                qDebug() << "fileNameRepeat:" << xlsxList[i];
            }
            else
            {
                processed++;
            }
            //找到对应的照片并复制
            //for (int k = 0; k < picList.size(); k++)
            //{
            //    QString picCode = picList[k].split("/").last().left(20);
            //    if (picCode == fullSectionCode)
            //    {
            //        QString dstFilePic = countyDir.absolutePath() + "/" + countyNameAndCode + "/" + QFileInfo(picList[k]).fileName();
            //        if (!QFile::copy(picList[k], dstFilePic)) {
            //            QString baseName = QFileInfo(picList[k]).completeBaseName();
            //            //QString suffixTmp = QFileInfo(picList[k]).suffix();
            //            QString dstFilePic = countyDir.absolutePath() + "/" + baseName + "_" + QString::number(i) + ".jpg" ;
            //            QFile::copy(picList[k], dstFilePic);
            //            processedPic++;
            //            qDebug() << "fileNameRepeat:" << picList[k];
            //        }
            //        else
            //        {
            //            processedPic++;
            //        }
            //    
            //    }
            //   
            //}


        }
        else
        {
            //获取所属目录
            QString countyDir = outputTopDir + "/" + countyNameAndCode;
            //复制文件
            QString dstFile = countyDir + "/" + QFileInfo(xlsxList[i]).fileName();
            if (!QFile::copy(xlsxList[i], dstFile)) {
                QString baseName = QFileInfo(xlsxList[i]).completeBaseName();
                QString suffixTmp = QFileInfo(xlsxList[i]).suffix();
                QString dstFile = countyDir + "/" + baseName + "_" + QString::number(i) + "." + suffixTmp;
                QFile::copy(xlsxList[i], dstFile);
                processed++;
                qDebug() << "fileNameRepeat:" << xlsxList[i];
            }
            else
            {
                processed++;
            }


            //找到对应的照片并复制
            //for (int k = 0; k < picList.size(); k++)
            //{
            //    QString picCode = picList[k].split("/").last().left(20);
            //    if (picCode == fullSectionCode)
            //    {
            //        QString dstFilePic = countyDir + "/" + QFileInfo(picList[k]).fileName();
            //        if (!QFile::copy(picList[k], dstFilePic)) {
            //            QString baseName = QFileInfo(picList[k]).completeBaseName();
            //            //QString suffixTmp = QFileInfo(picList[k]).suffix();
            //            QString dstFilePic = countyDir + "/" + baseName + "_" + QString::number(i) + ".jpg";
            //            QFile::copy(picList[k], dstFilePic);
            //            processedPic++;
            //            qDebug() << "fileNameRepeat:" << picList[k];
            //        }
            //        else
            //        {
            //            processedPic++;
            //        }

            //    }

            //}

        }

    }

    

    QString info1 = QString::number(processed) + "/" + QString::number(xlsxList.size()) + " section data classify complete!";
    QString info2 = QString::number(processedPic) + "/" + QString::number(picList.size()) + " section pic classify complete!";
    return info1+"\n"+info2;
    
}

QString DataClassify::classifyXlsx2(const QString allDataPath, QString outputTopDir)
{
    QString sectionDirName = QString::fromLocal8Bit("0断面成果");
    QList<QString> allSectionPathList = getSubDirForDirname(allDataPath, sectionDirName);
    int processed = 0;
	int processedPic = 0;
    //获取断面表格-----------------
    QStringList suffix;
    suffix << "*.xlsx" << "*.slx";
    QList<QString> textList;
    textList << QString::fromLocal8Bit("断面表");
    //获取照片目录-------------------
    QStringList suffixPic;
    suffixPic << "*.jpg" << "*.JPG"
        << "*.png" << "*.PNG"
        << "*.jpeg" << "*.JPEG"
        << "*.bmp" << "*.BMP"
        << "*.tif" << "*.TIF"
        << "*.tiff" << "*.TIFF"
        << "*.gif" << "*.GIF"
        << "*.webp" << "*.WEBP";
    QList<QString> textListPic;
    textListPic << QString::fromLocal8Bit("上")<<QString::fromLocal8Bit("下");
    QString endStr = QString::fromLocal8Bit("断面成果");
   



    DataClassify::clearDirectory(outputTopDir);//清除目录
	for (int t = 0; t < allSectionPathList.size(); t++)//遍历所有流域断面目录
    {
       //流域代码
        QString oldRvCode = allSectionPathList[t].split("/").last().split("_").last().left(18);
        QList<QString> xlsxList = DataClassify::getFilePathForFilter(allSectionPathList[t], suffix, textList);//获取该流域的断面

        qDebug() << "sectionNum:" << xlsxList.size();
        QString riverDirName = allSectionPathList[t].split("/").last().replace("断面成果","");

        QString riverAbsDir = outputTopDir + "/" + riverDirName+"/"+oldRvCode;
        QDir().mkpath(riverAbsDir);//创建目录
        //照片---------------------
        QString startStr=allSectionPathList[t].split("/").last();
        startStr.chop(endStr.length());//截取
        //原始照片目录
        QString rawPicDir = allSectionPathList[t] + "/" + startStr + QString::fromLocal8Bit("断面拍摄照片");
		QList<QString> picList = DataClassify::getFilePathForFilter(rawPicDir, suffixPic, textListPic);//获取该流域的断面照片
		QString picDstDir = riverAbsDir + "/" + QString::fromLocal8Bit("照片");
		QDir().mkpath(picDstDir);//创建目录
        

        //对断面表进行分类
        for (int i = 0; i < xlsxList.size(); i++)
        {
            //复制文件
            QString dstFile = riverAbsDir + "/" + QFileInfo(xlsxList[i]).fileName();
            if (!QFile::copy(xlsxList[i], dstFile))
            {
                QString baseName = QFileInfo(xlsxList[i]).completeBaseName();//文件名
                QString suffixTmp = QFileInfo(xlsxList[i]).suffix();//后缀名
                QString dstFile = riverAbsDir + "/" + baseName + "_" + QString::number(i) + "." + suffixTmp;
                //QFile::copy(xlsxList[i], dstFile);
                processed++;
                qDebug() << "fileNameRepeat:" << xlsxList[i];
            }
            else
            {
                processed++;
            }
        }
        //对照片分类
        for (int i = 0; i < picList.size(); i++)
        {
            QString dstFilePic = picDstDir + "/" + QFileInfo(picList[i]).fileName();
            //复制文件
			if (QFileInfo(picList[i]).suffix() != "jpg")//替换后缀为.JPG
            {
                dstFilePic = picDstDir + "/"+QFileInfo(picList[i]).completeBaseName()+".jpg";
			}
           
            if (!QFile::copy(picList[i], dstFilePic))//复制照片
            {
                QString baseName = QFileInfo(picList[i]).completeBaseName();//文件名
                //QString suffixTmp = QFileInfo(picList[i]).suffix();//后缀名
                QString dstFilePic = picDstDir + "/" + baseName + "_" + QString::number(i) + ".jpg";
                QFile::copy(picList[i], dstFilePic);
                processedPic++;
                qDebug() << "fileNameRepeat:" << picList[i];
            }
            else
            {
                processedPic++;
			}
        }

    }
    QString info1 = "["+QString::number(processed) + "] sections and  [" + QString::number(processedPic) + "] pictures classify complete!";
    return info1;
}



void DataClassify::clearDirectory(const QString& dirPath)
{
    QDir dir(dirPath);
    if (!dir.exists())
        return;

    // 删除所有文件
    QFileInfoList fileList = dir.entryInfoList(
        QDir::Files | QDir::NoDotAndDotDot
    );
    for (const QFileInfo& fi : fileList) {
        QFile::remove(fi.absoluteFilePath());
    }

    // 删除所有子目录
    QFileInfoList dirList = dir.entryInfoList(
        QDir::Dirs | QDir::NoDotAndDotDot
    );
    for (const QFileInfo& di : dirList) {
        QDir subDir(di.absoluteFilePath());
        subDir.removeRecursively();
    }
}

QList<QString> DataClassify::getSubDirForDirname(const QString& rootDir, QString dstDirName)
{
    QList<QString> result;
  
    QDirIterator it(rootDir,
        QDir::Dirs | QDir::NoDotAndDotDot,
        QDirIterator::Subdirectories);

    while (it.hasNext()) {
        it.next();

        QFileInfo info = it.fileInfo();
        QString dirName = info.fileName();   // 仅目录名

        if (dirName.contains(dstDirName)) {
            result.append(info.absoluteFilePath());
        }
    }

    return result;
}


