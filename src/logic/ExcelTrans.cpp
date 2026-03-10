#include "ExcelTrans.h"


//从某行读取所有字符串
QStringList ExcelTrans::readRowTexts(QXlsx::Document& xlsx, int row)
{
    QStringList texts;
    int maxCol = xlsx.dimension().lastColumn();

    for (int col = 1; col <= maxCol; ++col)
    {
        auto cell = xlsx.cellAt(row, col);
        if (!cell)
            continue;

        QString text = cell->value().toString().trimmed();
        if (!text.isEmpty())
            texts << text;
    }
    return texts;
}

//根据关键字读取值
QString ExcelTrans::valueAfterKey(QXlsx::Document& xlsx, int row, const QString& key)
{
    int maxCol = xlsx.dimension().lastColumn();

    for (int col = 1; col <= maxCol; ++col)
    {
        auto cell = xlsx.cellAt(row, col);
        if (!cell)
            continue;

        QString text = cell->value().toString().trimmed();
        if (text.contains(key))
        {
            for (int c = col + 1; c <= maxCol; ++c)
            {
                auto vCell = xlsx.cellAt(row, c);
                if (vCell && !vCell->value().toString().trimmed().isEmpty())
                    return vCell->value().toString().trimmed();
            }
        }
    }
    return QString();
}

QString ExcelTrans::getNewSectionCode(QString comTable, QString oldSectionCode)
{
    QString newSectionCode = oldSectionCode;
    QXlsx::Document xlsx(comTable);
    if (!xlsx.load())
    {
        qDebug() << "no tbale open " << "\n";
        return newSectionCode;
    }
    int height = xlsx.dimension().lastRow();
    for (int i = 1; i <= height; i++)
    {

        QString newCode = xlsx.cellAt(i, 1)->value().toString().trimmed();

        if (oldSectionCode == newCode)
        {
            newSectionCode = xlsx.cellAt(i, 2)->value().toString().trimmed();
            break;
        }
    }
    return newSectionCode;
}

QString ExcelTrans::getNewRvName(QString comTable, QString oldSectionCode)
{

    QString newRvName = oldSectionCode;
    QXlsx::Document xlsx(comTable);
    if (!xlsx.load())
    {
        qDebug() << "no tbale open " << "\n";
        return newRvName;
    }
    int height = xlsx.dimension().lastRow();
    for (int i = 1; i <= height; i++)
    {

        QString newCode = xlsx.cellAt(i, 1)->value().toString().trimmed();

        if (oldSectionCode == newCode)
        {
            newRvName = xlsx.cellAt(i, 3)->value().toString().trimmed();
            break;
        }
    }
    return newRvName;
}

void ExcelTrans::trans(const InSectionData_Z& inSectionData_Z, OutSectionData_Z& outSectionData_Z, QString newSectionCode, QString newRvName)
{
    QString newRvCode = newSectionCode.left(17);
    outSectionData_Z.meta.location = inSectionData_Z.meta.location;
    outSectionData_Z.meta.sectionType = "A";
    outSectionData_Z.meta.riverName = newRvName;
    outSectionData_Z.meta.riverCode = newRvCode;
    outSectionData_Z.meta.sectionName = outSectionData_Z.meta.riverName + newSectionCode.right(5);
    outSectionData_Z.meta.adminCode = inSectionData_Z.meta.adminCode;
    outSectionData_Z.meta.crossCounty = inSectionData_Z.meta.crossCounty;
    outSectionData_Z.meta.ctrlLon = inSectionData_Z.meta.ctrlLon;
    outSectionData_Z.meta.ctrlLat = inSectionData_Z.meta.ctrlLat;
    outSectionData_Z.meta.ctrlElev = inSectionData_Z.meta.ctrlElev;
    outSectionData_Z.meta.heightDatum = inSectionData_Z.meta.heightDatum;
    outSectionData_Z.meta.surveyMethod = inSectionData_Z.meta.surveyMethod;

    for (int i = 0; i < inSectionData_Z.points.size(); i++)
    {
        OutSectionPoint_Z tmpPoint;
        if (i == 0)
        {
            tmpPoint.pointType = QString::fromLocal8Bit("起测点");
        }
        else if (i == inSectionData_Z.points.size() - 1)
        {
            tmpPoint.pointType = QString::fromLocal8Bit("终测点");
        }
        else
        {
            tmpPoint.pointType = QString::fromLocal8Bit("测点");
        }

        tmpPoint.verticalNo = inSectionData_Z.points[i].index;
        //tmpPoint.pointType = inSectionData_H.points[i].pointType;
        tmpPoint.stepDistance = inSectionData_Z.points[i].distance;
        tmpPoint.azimuth = inSectionData_Z.points[i].azimuth;
        tmpPoint.bedElev = inSectionData_Z.points[i].bedElev;
        tmpPoint.waterElev = inSectionData_Z.points[i].waterElev;
        tmpPoint.lon = inSectionData_Z.points[i].lon;
        tmpPoint.lat = inSectionData_Z.points[i].lat;
        outSectionData_Z.points.append(tmpPoint);

    }
}

void ExcelTrans::transH(const InSectionData_H& inSectionData_H, OutSectionData_H& outSectionData_H, QString newSectionCode, QString newRvName)
{
    QString newRvCode = newSectionCode.left(17);
    outSectionData_H.meta.location = inSectionData_H.meta.location;
    outSectionData_H.meta.adminCode = inSectionData_H.meta.adminCode;
    outSectionData_H.meta.riverName = newRvName;
    outSectionData_H.meta.riverCode = newRvCode;
    outSectionData_H.meta.sectionName = outSectionData_H.meta.riverName + newSectionCode.right(5);
    outSectionData_H.meta.sectionFlag = inSectionData_H.meta.sectionFlag;
    outSectionData_H.meta.sectionType = "A";
    outSectionData_H.meta.sectionShape = inSectionData_H.meta.sectionShape;
    outSectionData_H.meta.crossCounty = inSectionData_H.meta.crossCounty;
    outSectionData_H.meta.bedMaterial = inSectionData_H.meta.bedMaterial;
    outSectionData_H.meta.surveyMethod = inSectionData_H.meta.surveyMethod;
    outSectionData_H.meta.baseLon = inSectionData_H.meta.baseLon;
    outSectionData_H.meta.baseLat = inSectionData_H.meta.baseLat;
    outSectionData_H.meta.baseElev = inSectionData_H.meta.baseElev;
    outSectionData_H.meta.sectionAzimuth= inSectionData_H.meta.sectionAzimuth;
    outSectionData_H.meta.historyMaxWater = inSectionData_H.meta.historyMaxWater;
    outSectionData_H.meta.disasterWater = inSectionData_H.meta.disasterWater;
    

    for (int i = 0; i < inSectionData_H.points.size(); i++)
    {
        OutSectionPoint_H tmpPoint;
        
        tmpPoint.verticalNo = inSectionData_H.points[i].index;
        tmpPoint.pointDesc = inSectionData_H.points[i].pointDesc;
        
        tmpPoint.startDistance = inSectionData_H.points[i].startDistance;
        tmpPoint.elev = inSectionData_H.points[i].elev;
        tmpPoint.roughness = inSectionData_H.points[i].roughness;
        tmpPoint.lon = inSectionData_H.points[i].lon;
        tmpPoint.lat = inSectionData_H.points[i].lat;
        outSectionData_H.points.append(tmpPoint);

    }
}

void ExcelTrans::transA(const InSectionData_A& inSectionData_A, OutSectionData_H& outSectionData_A, QString newSectionCode, QString newRvName)
{
    QString newRvCode = newSectionCode.left(17);
    outSectionData_A.meta.location = inSectionData_A.meta.location;
    outSectionData_A.meta.adminCode = inSectionData_A.meta.adminCode;
    outSectionData_A.meta.riverName = newRvName;
    outSectionData_A.meta.riverCode = newRvCode;
    outSectionData_A.meta.sectionName = inSectionData_A.meta.riverName + newSectionCode.right(5);
    //outSectionData_A.meta.sectionFlag = inSectionData_A.meta.sectionFlag;
    outSectionData_A.meta.sectionFlag = QString::fromLocal8Bit("上游");//断面标识
    outSectionData_A.meta.sectionType = "B";
    //outSectionData_A.meta.sectionShape = inSectionData_A.meta.sectionShape;
    outSectionData_A.meta.sectionShape = QString::fromLocal8Bit("复合型");//断面类型
    //outSectionData_A.meta.crossCounty = inSectionData_A.meta.crossCounty;
    outSectionData_A.meta.crossCounty = false;//是否跨县
    outSectionData_A.meta.bedMaterial = inSectionData_A.meta.bedMaterial;
    //outSectionData_A.meta.surveyMethod = inSectionData_A.meta.surveyMethod;
    outSectionData_A.meta.surveyMethod = QString::fromLocal8Bit("GNSS RTK测量法");
    outSectionData_A.meta.baseLon = inSectionData_A.points[0].lon;
    outSectionData_A.meta.baseLat = inSectionData_A.points[0].lat;
    outSectionData_A.meta.baseElev = inSectionData_A.points[0].elev;
    //outSectionData_A.meta.sectionAzimuth = inSectionData_A.meta.sectionAzimuth;
    //outSectionData_A.meta.historyMaxWater = inSectionData_A.meta.historyMaxWater;
    //outSectionData_A.meta.sectionAzimuth = inSectionData_A.meta.sectionAzimuth;
    //outSectionData_A.meta.historyMaxWater = inSectionData_A.meta.historyMaxWater;
    outSectionData_A.meta.disasterWater = inSectionData_A.meta.disasterWater;


    for (int i = 0; i < inSectionData_A.points.size(); i++)
    {
        OutSectionPoint_H tmpPoint;

        tmpPoint.verticalNo = inSectionData_A.points[i].index;
        tmpPoint.pointDesc = inSectionData_A.points[i].pointDesc;

        tmpPoint.startDistance = inSectionData_A.points[i].startDist;
        tmpPoint.elev = inSectionData_A.points[i].elev;
        tmpPoint.roughness = inSectionData_A.points[i].roughness;
        tmpPoint.lon = inSectionData_A.points[i].lon;
        tmpPoint.lat = inSectionData_A.points[i].lat;
        outSectionData_A.points.append(tmpPoint);

    }

}

void ExcelTrans::transZSectionData(const QString& inputPathDataTable, const QString& inputPathComTable, const QString& outputPathGuifan, const QString& outputPathChengtu)
{
    InSectionData_Z inSectionData_Z;
   
    ExcelTrans::readInSection_Z(inputPathDataTable, inSectionData_Z);
    QString newSectionCode = ExcelTrans::getNewSectionCode(inputPathComTable, inSectionData_Z.meta.sectionCode);
    QString newRvName = ExcelTrans::getNewRvName(inputPathComTable, inSectionData_Z.meta.sectionCode);

    OutSectionData_Z outSectionData_Z;
    ExcelTrans::trans(inSectionData_Z, outSectionData_Z, newSectionCode, newRvName);



    QString outputGuifan = outputPathGuifan;
    int pos = outputGuifan.lastIndexOf('/');
    if (pos != -1) {
        outputGuifan.insert(pos + 1, newSectionCode+"-");
    }
    ExcelTrans::writeGuifanTable(outputGuifan, outSectionData_Z);


    QString outputChengtu = outputPathChengtu;
    int pos1 = outputChengtu.lastIndexOf('/');
    if (pos1 != -1) {
        outputChengtu.insert(pos1 + 1, newSectionCode + "-");
    }
    ExcelTrans::writeChengtuTable(outputChengtu, outSectionData_Z);


}

void ExcelTrans::transHSectionData(const QString& inputPathDataTable, const QString& inputPathComTable, const QString& outputPathGuifan, const QString& outputPathChengtu)
{
    InSectionData_H inSectionData_H;
    ExcelTrans::readInSection_H(inputPathDataTable, inSectionData_H);

    QString newSectionCode = ExcelTrans::getNewSectionCode(inputPathComTable, inSectionData_H.meta.crossSectionCode);
  
    QString newRvName = ExcelTrans::getNewRvName(inputPathComTable, inSectionData_H.meta.crossSectionCode);

    OutSectionData_H outSectionData_H;
    ExcelTrans::transH(inSectionData_H, outSectionData_H, newSectionCode, newRvName);

    QString outputGuifan = outputPathGuifan;
    int pos = outputGuifan.lastIndexOf('/');
    if (pos != -1) {
        outputGuifan.insert(pos + 1, newSectionCode + "-");
    }
    ExcelTrans::writeGuifanTableH(outputGuifan, outSectionData_H);


    QString outputChengtu = outputPathChengtu;
    int pos1 = outputChengtu.lastIndexOf('/');
    if (pos1 != -1) {
        outputChengtu.insert(pos1 + 1, newSectionCode + "-");
    }
    ExcelTrans::writeChengtuTableH(outputChengtu, outSectionData_H);
}

void ExcelTrans::transASectionData(const QString& inputPathDataTable, const QString& inputPathComTable, const QString& outputPathGuifan, const QString& outputPathChengtu)
{
    InSectionData_A inSectionData_A;
    ExcelTrans::readInSection_A(inputPathDataTable, inSectionData_A);

    QString newSectionCode = ExcelTrans::getNewSectionCode(inputPathComTable, inSectionData_A.meta.damCode);
    QString newRvName = ExcelTrans::getNewRvName(inputPathComTable, inSectionData_A.meta.damCode);


	OutSectionData_H outSectionData_A;
	ExcelTrans::transA(inSectionData_A, outSectionData_A, newSectionCode, newRvName);

    QString outputGuifan = outputPathGuifan;
    int pos = outputGuifan.lastIndexOf('/');
    if (pos != -1) {
        outputGuifan.insert(pos + 1, newSectionCode + "-");
    }
	ExcelTrans::writeGuifanTableH(outputGuifan, outSectionData_A);

	QString outputChengtu = outputPathChengtu;
	int pos1 = outputChengtu.lastIndexOf('/');
	if (pos1 != -1) {
		outputChengtu.insert(pos1 + 1, newSectionCode + "-");
	}
    ExcelTrans::writeChengtuTableA(outputChengtu, inSectionData_A, newSectionCode, newRvName);

}



static PointColumnIndex parsePointHeader2Rows(
    QXlsx::Document& xlsx,
    int rowHeader1,   // 序号 | 测量点 | 断面信息
    int rowHeader2    // 距离 | 经度 | ...
)
{
    PointColumnIndex idx;
    int maxCol = xlsx.dimension().lastColumn();

    // ---------- 第一行：序号 / 测量点 ----------
    for (int col = 1; col <= maxCol; ++col)
    {
        auto cell = xlsx.cellAt(rowHeader1, col);
        if (!cell)
            continue;

        QString text = cell->value().toString().trimmed();

        if (text.contains(QString::fromLocal8Bit("序号")))
            idx.colIndex = col;
        else if (text.contains(QString::fromLocal8Bit("测量点")))
            idx.colPointType = col;
    }

    // ---------- 第二行：断面信息子字段 ----------
    for (int col = 1; col <= maxCol; ++col)
    {
        auto cell = xlsx.cellAt(rowHeader2, col);
        if (!cell)
            continue;

        QString text = cell->value().toString().trimmed();
        if (text.isEmpty())
            continue;

        if (text.contains(QString::fromLocal8Bit("距离")))
            idx.colDistance = col;
        else if (text.contains(QString::fromLocal8Bit("量距方向")))
            idx.colAzimuth = col;
        else if (text.contains(QString::fromLocal8Bit("河底高程")))
            idx.colBedElev = col;
        else if (text.contains(QString::fromLocal8Bit("水面高程")))
            idx.colWaterElev = col;
        else if (text.contains(QString::fromLocal8Bit("经度")))
            idx.colLon = col;
        else if (text.contains(QString::fromLocal8Bit("纬度")))
            idx.colLat = col;
        else if (text.contains(QString::fromLocal8Bit("备注")))
            idx.colRemark = col;
    }

    return idx;
}


static PointColumnIndex_H parsePointHeader2RowsH(
    QXlsx::Document& xlsx,
    int rowHeader1
)
{
    PointColumnIndex_H idx;
    int maxCol = xlsx.dimension().lastColumn();

    // ---------- 第一行：序号 / 测量点 ----------
    for (int col = 1; col <= maxCol; ++col)
    {
        auto cell = xlsx.cellAt(rowHeader1, col);
        if (!cell)
            continue;

        QString text = cell->value().toString().trimmed();
        if (text.isEmpty())
            continue;

        if (text.contains(QString::fromLocal8Bit("序号")))
            idx.colIndex = col;
        else if (text.contains(QString::fromLocal8Bit("断面特征点描述")))
            idx.colPointDesc = col;
        else if (text.contains(QString::fromLocal8Bit("起点距/m")))
            idx.colStartDist = col;
        else if (text.contains(QString::fromLocal8Bit("高程/m")))
            idx.colElev = col;
        else if (text.contains(QString::fromLocal8Bit("经度/(°)")))
            idx.colLon = col;
        else if (text.contains(QString::fromLocal8Bit("纬度/(°)")))
            idx.colLat = col;
        else if (text.contains(QString::fromLocal8Bit("糙率")))
            idx.colRoughness = col;
    }

    return idx;
}

static PointColumnIndex_A parsePointHeader2RowsA(
    QXlsx::Document& xlsx,
    int rowHeader1
)
{
    PointColumnIndex_A idx;
    int maxCol = xlsx.dimension().lastColumn();

    // ---------- 第一行：序号 / 测量点 ----------
    for (int col = 1; col <= maxCol; ++col)
    {
        auto cell = xlsx.cellAt(rowHeader1, col);
        if (!cell)
            continue;

        QString text = cell->value().toString().trimmed();
        if (text.isEmpty())
            continue;

        if (text.contains(QString::fromLocal8Bit("序号")))
            idx.colIndex = col;
        else if (text.contains(QString::fromLocal8Bit("断面标识")))
            idx.colSectionFlag = col;
        else if (text.contains(QString::fromLocal8Bit("断面特征点描述")))
            idx.colPointDesc = col;
        else if (text.contains(QString::fromLocal8Bit("起点距(m)")))
            idx.colStartDist = col;
        else if (text.contains(QString::fromLocal8Bit("高程(m)")))
            idx.colElev = col;
        else if (text.contains(QString::fromLocal8Bit("经度(°)")))
            idx.colLon = col;
        else if (text.contains(QString::fromLocal8Bit("纬度(°)")))
            idx.colLat = col;
        else if (text.contains(QString::fromLocal8Bit("糙率")))
            idx.colRoughness = col;
    }

    return idx;
}


void ExcelTrans::readInSection_Z(const QString& filePath, InSectionData_Z& inSectionData)
{
    QXlsx::Document xlsx(filePath);
    if (!xlsx.load())
    {
        qDebug() << "Failed to load xlsx file:" << filePath;
        return;
    }

    const int firstRow = xlsx.dimension().firstRow();
    const int lastRow = xlsx.dimension().lastRow();

    bool pointTableStarted = false;
    bool headerParsed = false;
    int headerRow1 = -1;
    int headerRow2 = -1;
    PointColumnIndex colIdx;

    int autoIndex = 1;


    for (int row = firstRow; row <= lastRow; ++row)
    {
        QStringList rowTexts = readRowTexts(xlsx, row);
        if (rowTexts.isEmpty())
            continue;

        QString rowLine = rowTexts.join(" ");

        // ================= 表头信息 =================
        {
            if (rowLine.contains(QString::fromLocal8Bit("纵断面代码")))
                inSectionData.meta.sectionCode = valueAfterKey(xlsx, row, QString::fromLocal8Bit("纵断面代码"));

            if (rowLine.contains(QString::fromLocal8Bit("所在位置")))
                inSectionData.meta.location = valueAfterKey(xlsx, row, QString::fromLocal8Bit("所在位置"));

            if (rowLine.contains(QString::fromLocal8Bit("所在沟道")))
                inSectionData.meta.riverName = valueAfterKey(xlsx, row, QString::fromLocal8Bit("所在沟道"));

            if (rowLine.contains(QString::fromLocal8Bit("行政区划代码")))
                inSectionData.meta.adminCode = valueAfterKey(xlsx, row, QString::fromLocal8Bit("行政区划代码"));

            if (rowLine.contains(QString::fromLocal8Bit("是否跨县")))
            {
                QString v = valueAfterKey(xlsx, row, QString::fromLocal8Bit("是否跨县"));
                inSectionData.meta.crossCounty = (v.contains(QString::fromLocal8Bit("是")));
            }

            if (rowLine.contains(QString::fromLocal8Bit("控制点经度/(°)")))
                inSectionData.meta.ctrlLon = valueAfterKey(xlsx, row, QString::fromLocal8Bit("控制点经度/(°)")).toDouble();

            if (rowLine.contains(QString::fromLocal8Bit("控制点纬度/(°)")))
                inSectionData.meta.ctrlLat = valueAfterKey(xlsx, row, QString::fromLocal8Bit("控制点纬度/(°)")).toDouble();

            if (rowLine.contains(QString::fromLocal8Bit("控制点高程/m")))
                inSectionData.meta.ctrlElev = valueAfterKey(xlsx, row, QString::fromLocal8Bit("控制点高程/m")).toDouble();

            if (rowLine.contains(QString::fromLocal8Bit("高程系")))
                inSectionData.meta.heightDatum = valueAfterKey(xlsx, row, QString::fromLocal8Bit("高程系"));

            if (rowLine.contains(QString::fromLocal8Bit("测量方法")))
                inSectionData.meta.surveyMethod = valueAfterKey(xlsx, row, QString::fromLocal8Bit("测量方法"));
        }


        // ================= 测点表头识别 =================
        if (!pointTableStarted &&
            rowLine.contains(QString::fromLocal8Bit("序号")) &&
            rowLine.contains(QString::fromLocal8Bit("测量点")) &&
            rowLine.contains(QString::fromLocal8Bit("断面信息")))
        {
            headerRow1 = row;
            continue;
        }

        // ===== 第二行表头 =====
        if (headerRow1 > 0 && !headerParsed &&
            rowLine.contains(QString::fromLocal8Bit("距离")) &&
            rowLine.contains(QString::fromLocal8Bit("经度")))
        {
            headerRow2 = row;
            colIdx = parsePointHeader2Rows(xlsx, headerRow1, headerRow2);
            headerParsed = colIdx.isValid();
            pointTableStarted = headerParsed;
            continue;
        }
        
        // ===== 数据行 =====
        if (pointTableStarted && headerParsed)
        {
            
            InSectionPoint_Z pt;
            
            
           
            // 去除字符串中的所有空白字符
            auto cleanStr = [](QString s) {
                // 去掉首尾空白
                s = s.trimmed();
                // 去掉中间所有空白（空格 / 制表符 / 全角空格等）
                s.remove(QRegularExpression("\\s+"));
                return s;
                };

            auto getD = [&](int c) -> double {
                auto cell = xlsx.cellAt(row, c);
                if (!cell) return 0.0;

                bool ok = false;
                double v = cleanStr(cell->value().toString()).toDouble(&ok);
                return ok ? v : 0.0;
                };

            auto getS = [&](int c) -> QString {
                auto cell = xlsx.cellAt(row, c);
                return cell ? cleanStr(cell->value().toString()) : QString();
                };


            if (getD(colIdx.colBedElev)==0.0)
            {
                continue;
            }

            pt.index = autoIndex++;
            pt.pointType = getS(colIdx.colPointType);
            pt.distance = getD(colIdx.colDistance);
            pt.azimuth = getD(colIdx.colAzimuth);
            pt.bedElev = getD(colIdx.colBedElev);
            pt.waterElev = getD(colIdx.colWaterElev);
            pt.lon = getD(colIdx.colLon);
            pt.lat = getD(colIdx.colLat);
            pt.remark = getS(colIdx.colRemark);

            inSectionData.points.append(pt);
            //添加横断面的代码
            if (pt.pointType.startsWith("5") && (pt.pointType.at(15) == "A" || pt.pointType.at(15) == "H"))
            {
                inSectionData.HACodes.append(pt.pointType);
            }
        }
    }
}

void ExcelTrans::writeGuifanTable(QString outputFilePath, const OutSectionData_Z& outSectionData_Z)
{
    Document xlsx;
    QString sheetName = outSectionData_Z.meta.riverCode + outSectionData_Z.meta.sectionType + outSectionData_Z.meta.sectionName.right(5);
    if (!xlsx.selectSheet(sheetName)) {
        xlsx.addSheet(sheetName);
        xlsx.selectSheet(sheetName);
    }
    //样式 

  
    Format titleFmt;
    titleFmt.setFontSize(16);
    titleFmt.setFontBold(true);
    titleFmt.setHorizontalAlignment(Format::AlignHCenter);
    titleFmt.setVerticalAlignment(Format::AlignVCenter);
    titleFmt.setFontName(QString::fromLocal8Bit("宋体"));

    Format labelFmt;
    labelFmt.setFontBold(true);
    labelFmt.setBorderStyle(Format::BorderThin);
    labelFmt.setVerticalAlignment(Format::AlignVCenter);
    labelFmt.setFontName(QString::fromLocal8Bit("宋体"));
    labelFmt.setHorizontalAlignment(Format::AlignHCenter);

    Format valueFmt;
    valueFmt.setBorderStyle(Format::BorderThin);
    valueFmt.setFontName(QString::fromLocal8Bit("宋体"));
    valueFmt.setHorizontalAlignment(Format::AlignHCenter);
    valueFmt.setVerticalAlignment(Format::AlignVCenter);
    valueFmt.setLeftBorderStyle(QXlsx::Format::BorderThin);
    valueFmt.setRightBorderStyle(QXlsx::Format::BorderThin);
    valueFmt.setTopBorderStyle(QXlsx::Format::BorderThin);
    valueFmt.setBottomBorderStyle(QXlsx::Format::BorderThin);

    Format adminFmt;
    adminFmt.setBorderStyle(Format::BorderThin);
    adminFmt.setFontName(QString::fromLocal8Bit("宋体"));
    adminFmt.setHorizontalAlignment(Format::AlignHCenter);
    adminFmt.setVerticalAlignment(Format::AlignVCenter);
    adminFmt.setLeftBorderStyle(QXlsx::Format::BorderThin);
    adminFmt.setRightBorderStyle(QXlsx::Format::BorderThin);
    adminFmt.setTopBorderStyle(QXlsx::Format::BorderThin);
    adminFmt.setBottomBorderStyle(QXlsx::Format::BorderThin);
    adminFmt.setNumberFormat("@");   // 文本

    Format headFmt;
    headFmt.setFontBold(true);
    headFmt.setBorderStyle(Format::BorderThin);
    headFmt.setHorizontalAlignment(Format::AlignHCenter);
    headFmt.setVerticalAlignment(Format::AlignVCenter);
    headFmt.setFontName(QString::fromLocal8Bit("宋体"));
    headFmt.setLeftBorderStyle(QXlsx::Format::BorderThin);
    headFmt.setRightBorderStyle(QXlsx::Format::BorderThin);
    headFmt.setTopBorderStyle(QXlsx::Format::BorderThin);
    headFmt.setBottomBorderStyle(QXlsx::Format::BorderThin);

    Format cellFmt;
    cellFmt.setBorderStyle(Format::BorderThin);
    cellFmt.setFontName(QString::fromLocal8Bit("宋体"));
    cellFmt.setVerticalAlignment(Format::AlignVCenter);
    cellFmt.setHorizontalAlignment(Format::AlignHCenter);
    

    Format fmtLonLat;
    fmtLonLat.setBorderStyle(Format::BorderThin);
    fmtLonLat.setNumberFormat("0.0000000");
    fmtLonLat.setFontName(QString::fromLocal8Bit("宋体"));
    fmtLonLat.setVerticalAlignment(Format::AlignVCenter);
    fmtLonLat.setHorizontalAlignment(Format::AlignHCenter);

    Format fmDis;
    fmDis.setBorderStyle(Format::BorderThin);
    fmDis.setNumberFormat("0.00");
    fmDis.setFontName(QString::fromLocal8Bit("宋体"));
    fmDis.setVerticalAlignment(Format::AlignVCenter);
    fmDis.setHorizontalAlignment(Format::AlignHCenter);

    Format fmHeight;
    fmHeight.setBorderStyle(Format::BorderThin);
    fmHeight.setNumberFormat("0.000");
    fmHeight.setFontName(QString::fromLocal8Bit("宋体"));
    fmHeight.setVerticalAlignment(Format::AlignVCenter);
    fmHeight.setHorizontalAlignment(Format::AlignHCenter);



    // 标题 
    xlsx.mergeCells(CellRange("A1:H1"));
    xlsx.write("A1", QString::fromLocal8Bit("沟道纵断面测量成果表"), titleFmt);
    //xlsx.setRowHeight(1, 32);

    //表头基本信息
    int row = 2;

    auto writePair = [&](int r, int c,
        const QString& name,
        const QVariant& val)
        {
            xlsx.write(r, c, name, labelFmt);
            xlsx.write(r, c + 1, val, valueFmt);
        };


    writePair(row, 1, QString::fromLocal8Bit("1.所在位置"),outSectionData_Z.meta.location);
    for (int c = 4; c <= 8; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 4, row, 8));
    writePair(row, 3, QString::fromLocal8Bit("2.断面类别"), outSectionData_Z.meta.sectionType);
    row++;

    writePair(row, 1, QString::fromLocal8Bit("3.所在沟道"),outSectionData_Z.meta.riverName);
    for (int c = 4; c <= 8; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 4, row, 8));
    writePair(row, 3, QString::fromLocal8Bit("4.河流代码"), outSectionData_Z.meta.riverCode);
    row++;

    writePair(row, 1, QString::fromLocal8Bit("5.断面名称"), outSectionData_Z.meta.sectionName);

    // 标签
    xlsx.write(row, 3, QString::fromLocal8Bit("6.行政区划代码"), labelFmt);

    // 值（文本）
    for (int c = 4; c <= 8; ++c) {
        xlsx.write(row, c, "", adminFmt);
    }
    xlsx.mergeCells(CellRange(row, 4, row, 8));
    xlsx.write(row, 4, outSectionData_Z.meta.adminCode, adminFmt);

    row++;

    if (outSectionData_Z.meta.crossCounty)
    {
        writePair(row, 1, QString::fromLocal8Bit("7.是否跨县"), QString::fromLocal8Bit("是"));
    }
    else
    {
        writePair(row, 1, QString::fromLocal8Bit("7.是否跨县"), QString::fromLocal8Bit("否"));
    }
    for (int c = 4; c <= 8; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 4, row, 8));
    writePair(row, 3, QString::fromLocal8Bit("8.控制点经度(°)"), QString::number(outSectionData_Z.meta.ctrlLon,'f',7));
    row++;

    writePair(row, 1, QString::fromLocal8Bit("9.控制点纬度(°)"), QString::number(outSectionData_Z.meta.ctrlLat,'f',7));
    for (int c = 4; c <= 8; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 4, row, 8));
    writePair(row, 3, QString::fromLocal8Bit("10.控制点高程(m)"), QString::number(outSectionData_Z.meta.ctrlElev,'f',3));
    row++;

    writePair(row, 1, QString::fromLocal8Bit("11.高程系"), outSectionData_Z.meta.heightDatum);
    for (int c = 4; c <= 8; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 4, row, 8));
    writePair(row, 3, QString::fromLocal8Bit("12.测量方法"), outSectionData_Z.meta.surveyMethod);

    /************ 3. 断面特征点标题 ************/
    row += 1;
    for (int c = 1; c <= 8; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 1, row, 8));
    xlsx.write(row, 1, QString::fromLocal8Bit("断面特征点"), headFmt);

    /************ 4. 表头（两级） ************/
    row++;

    // 一级表头
    xlsx.mergeCells(CellRange(row, 1, row + 1, 1));
    xlsx.mergeCells(CellRange(row, 2, row + 1, 2));
    for (int c = 3; c <= 8; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 3, row, 8));

    xlsx.write(row, 1, QString::fromLocal8Bit("垂线号"), headFmt);
    xlsx.write(row, 2, QString::fromLocal8Bit("测量点"), headFmt);
    xlsx.write(row, 3, QString::fromLocal8Bit("断面信息"), headFmt);

    // 二级表头
    row++;
    QStringList subHeads = {
        QString::fromLocal8Bit("13.距离(m)"), QString::fromLocal8Bit("14.量距方向(°)"),
        QString::fromLocal8Bit("15.河底高程(m)"), QString::fromLocal8Bit("16.水面高程(m)"),
        QString::fromLocal8Bit("17.经度(°)"), QString::fromLocal8Bit("18.纬度(°)")
    };

    for (int i = 0; i < subHeads.size(); ++i) {
        xlsx.write(row, 3 + i, subHeads[i], headFmt);
    }

    /************ 5. 数据区 ************/
    row++;

    for (const auto& p : outSectionData_Z.points) {
        xlsx.write(row, 1, p.verticalNo, cellFmt);
        xlsx.write(row, 2, p.pointType, cellFmt);
        xlsx.write(row, 3, p.stepDistance, fmDis);
        xlsx.write(row, 4, p.azimuth, fmtLonLat);
        xlsx.write(row, 5, p.bedElev, fmHeight);
        xlsx.write(row, 6, p.waterElev, fmHeight);
        xlsx.write(row, 7, p.lon, fmtLonLat);
        xlsx.write(row, 8, p.lat, fmtLonLat);
        row++;
    }

    /************ 列宽 ************/
    xlsx.setColumnWidth(1, 19);
    xlsx.setColumnWidth(2, 19);
    xlsx.setColumnWidth(3, 19);
    xlsx.setColumnWidth(4, 18);
    xlsx.setColumnWidth(5, 17);
    xlsx.setColumnWidth(6, 16);
    xlsx.setColumnWidth(7, 13);
    xlsx.setColumnWidth(8, 13);

    xlsx.saveAs(outputFilePath);
}

void ExcelTrans::writeChengtuTable(QString outputFilePath,
    const OutSectionData_Z& outSectionData_Z)
{
    // ===== 1. UTF-8 路径 =====
    QByteArray pathUtf8 = outputFilePath.toUtf8();
    lxw_workbook* workbook = workbook_new(pathUtf8.constData());//创建
    if (!workbook) return;

    // ===== 2. Sheet 名（UTF-8）=====
    QString qSheetName =
        outSectionData_Z.meta.riverCode
        + outSectionData_Z.meta.sectionType
        + outSectionData_Z.meta.sectionName.right(5);

    QByteArray sheetNameUtf8 = qSheetName.toUtf8();
    lxw_worksheet* sheet =workbook_add_worksheet(workbook, sheetNameUtf8.constData());//表
    //列宽
    worksheet_set_column(sheet, 0, 1, 25, NULL);

    // ===== 3. 表头格式 =====
    lxw_format* fmt = workbook_add_format(workbook);
    format_set_font_name(fmt, "SimSun");
    format_set_font_size(fmt, 11);
    format_set_align(fmt, LXW_ALIGN_CENTER);
    format_set_border(fmt, LXW_BORDER_THIN);

    // ===== 4. 元信息 =====
    worksheet_write_string(sheet, 0, 0, QStringLiteral("断面名称").toUtf8().constData(), fmt);
    worksheet_write_string(sheet, 0, 1,QStringLiteral("断面编号").toUtf8().constData(), fmt);

    worksheet_write_string(sheet, 1, 0,outSectionData_Z.meta.sectionName.toUtf8().constData(), fmt);
    worksheet_write_string(sheet, 1, 1,sheetNameUtf8.constData(), fmt);

    // ===== 5. 表头 =====
    int rowDataStart = 2;
    worksheet_write_string(sheet, rowDataStart, 0,QStringLiteral("平距/m").toUtf8().constData(), fmt);
    worksheet_write_string(sheet, rowDataStart, 1,QStringLiteral("高程/m").toUtf8().constData(), fmt);

    lxw_format* fmtDist = workbook_add_format(workbook);
    format_set_num_format(fmtDist, "0.00");
    format_set_font_name(fmtDist, "SimSun");
    format_set_font_size(fmtDist, 11);
    format_set_align(fmtDist, LXW_ALIGN_CENTER);
    format_set_border(fmtDist, LXW_BORDER_THIN);

    lxw_format* fmtElev = workbook_add_format(workbook);
    format_set_num_format(fmtElev, "0.000");
    format_set_font_name(fmtElev, "SimSun");
    format_set_font_size(fmtElev, 11);
    format_set_align(fmtElev, LXW_ALIGN_CENTER);
    format_set_border(fmtElev, LXW_BORDER_THIN);

    for (int i = 0; i < outSectionData_Z.points.size(); ++i)
    {
        worksheet_write_number(sheet, rowDataStart + 1 + i, 0,outSectionData_Z.points[i].stepDistance, fmtDist);
        worksheet_write_number(sheet, rowDataStart + 1 + i, 1,outSectionData_Z.points[i].bedElev, fmtElev);
    }

    int excelFirstRow = rowDataStart + 2;
    int excelLastRow = rowDataStart + 1 + outSectionData_Z.points.size();

    // ===== 6. 平滑散点图 =====
    lxw_chart* chart =workbook_add_chart(workbook, LXW_CHART_SCATTER_SMOOTH);

    char xRange[256], yRange[256];
    snprintf(xRange, sizeof(xRange),"='%s'!$A$%d:$A$%d",sheetNameUtf8.constData(), excelFirstRow, excelLastRow);

    snprintf(yRange, sizeof(yRange), "='%s'!$B$%d:$B$%d",sheetNameUtf8.constData(), excelFirstRow, excelLastRow);

    lxw_chart_series* series = chart_add_series(chart, xRange, yRange);
    chart_series_set_marker_type(series, LXW_CHART_MARKER_NONE);
    
    

   

    //设置坐标轴
    chart_axis_set_name(chart->x_axis,QStringLiteral("平距 / m").toUtf8().constData());
    chart_axis_set_name(chart->y_axis,QStringLiteral("高程 / m").toUtf8().constData());

    //显示格网
    chart_axis_major_gridlines_set_visible(chart->x_axis, 0);
    chart_axis_major_gridlines_set_visible(chart->y_axis, 1);
    //图名
    chart_title_set_name(chart, sheetNameUtf8.constData());
    //图例位置和内容
    chart_legend_set_position(chart, LXW_CHART_LEGEND_BOTTOM);
    chart_series_set_name(series,sheetNameUtf8.constData());

   // 线宽
    chart_series_set_marker_size(series, 1.5);
   // chart_series_set_line_width(series, 2.25);

    
    lxw_chart_options options{ 0 };
    options.x_offset = 0;
    options.y_offset = 0;
    options.x_scale = 1.5;   // 横向缩放
    options.y_scale = 1.4;   // 纵向缩放

    worksheet_insert_chart_opt(sheet,5, 4,chart,&options);

   // worksheet_insert_chart(sheet, 5, 4, chart);

    workbook_close(workbook);
}

void ExcelTrans::readInSection_H(const QString filePath, InSectionData_H& inSectionData)
{
    QXlsx::Document xlsx(filePath);
    if (!xlsx.load())
    {
        qDebug() << "Failed to load xlsx file:" << filePath;
        return;
    }

    const int firstRow = xlsx.dimension().firstRow();
    const int lastRow = xlsx.dimension().lastRow();

    bool pointTableStarted = false;
    bool headerParsed = false;
    int headerRow1 = -1;
    int headerRow2 = -1;
    PointColumnIndex_H colIdx;
    int autoIndex = 1;
    for (int row = firstRow; row <= lastRow; ++row)
    {
        QStringList rowTexts = readRowTexts(xlsx, row);
        if (rowTexts.isEmpty())
            continue;

        QString rowLine = rowTexts.join(" ");

        // ================= 表头信息 =================
        {
            if (rowLine.contains(QString::fromLocal8Bit("横断面代码")))
                inSectionData.meta.crossSectionCode = valueAfterKey(xlsx, row, QString::fromLocal8Bit("横断面代码"));

            if (rowLine.contains(QString::fromLocal8Bit("纵断面代码")))
                inSectionData.meta.longitudinalCode = valueAfterKey(xlsx, row, QString::fromLocal8Bit("纵断面代码"));

            if (rowLine.contains(QString::fromLocal8Bit("所在位置")))
                inSectionData.meta.location = valueAfterKey(xlsx, row, QString::fromLocal8Bit("所在位置"));

            if (rowLine.contains(QString::fromLocal8Bit("行政区划代码")))
                inSectionData.meta.adminCode = valueAfterKey(xlsx, row, QString::fromLocal8Bit("行政区划代码"));

            if (rowLine.contains(QString::fromLocal8Bit("所在沟道")))
                inSectionData.meta.riverName = valueAfterKey(xlsx, row, QString::fromLocal8Bit("所在沟道"));

            if (rowLine.contains(QString::fromLocal8Bit("断面标识(是否控制断面)")))
                inSectionData.meta.sectionFlag = valueAfterKey(xlsx, row, QString::fromLocal8Bit("断面标识(是否控制断面)"));

            if (rowLine.contains(QString::fromLocal8Bit("断面形态")))
                inSectionData.meta.sectionShape = valueAfterKey(xlsx, row, QString::fromLocal8Bit("断面形态"));

            if (rowLine.contains(QString::fromLocal8Bit("是否跨县")))
            {
                QString v = valueAfterKey(xlsx, row, QString::fromLocal8Bit("是否跨县"));
                inSectionData.meta.crossCounty = (v.contains(QString::fromLocal8Bit("是")));
            }

            if (rowLine.contains(QString::fromLocal8Bit("河床底质")))
                inSectionData.meta.bedMaterial = valueAfterKey(xlsx, row, QString::fromLocal8Bit("河床底质"));

            if (rowLine.contains(QString::fromLocal8Bit("测量方法")))
                inSectionData.meta.surveyMethod = valueAfterKey(xlsx, row, QString::fromLocal8Bit("测量方法"));

            if (rowLine.contains(QString::fromLocal8Bit("基点经度/(°)")))
                inSectionData.meta.baseLon = valueAfterKey(xlsx, row, QString::fromLocal8Bit("基点经度/(°)")).toDouble();

            if (rowLine.contains(QString::fromLocal8Bit("基点纬度/(°)")))
                inSectionData.meta.baseLat = valueAfterKey(xlsx, row, QString::fromLocal8Bit("基点纬度/(°)")).toDouble();

            if (rowLine.contains(QString::fromLocal8Bit("基点高程/m")))
                inSectionData.meta.baseElev = valueAfterKey(xlsx, row, QString::fromLocal8Bit("基点高程/m")).toDouble();

            if (rowLine.contains(QString::fromLocal8Bit("断面方位角/(°)")))
                inSectionData.meta.sectionAzimuth = valueAfterKey(xlsx, row, QString::fromLocal8Bit("断面方位角/(°)")).toDouble();

            if (rowLine.contains(QString::fromLocal8Bit("历史最高水位/m")))
                inSectionData.meta.historyMaxWater = valueAfterKey(xlsx, row, QString::fromLocal8Bit("历史最高水位/m")).toDouble();

            if (rowLine.contains(QString::fromLocal8Bit("成灾水位/m")))
                inSectionData.meta.disasterWater= valueAfterKey(xlsx, row, QString::fromLocal8Bit("成灾水位/m")).toDouble();

            
        }


        // ================= 测点表头识别 =================
        if (!pointTableStarted &&
            rowLine.contains(QString::fromLocal8Bit("序号")) &&
            rowLine.contains(QString::fromLocal8Bit("断面特征点描述")) &&
            rowLine.contains(QString::fromLocal8Bit("起点距/m")))
        {
            headerRow1 = row;
            colIdx = parsePointHeader2RowsH(xlsx, headerRow1);
            headerParsed = colIdx.isValid();
            pointTableStarted = headerParsed;
            continue;
        }

        
        // ===== 数据行 =====
        if (pointTableStarted && headerParsed)
        {
      

            InSectionPoint_H pt;
           

            auto cleanStr = [](QString s) {
                // 去掉首尾空白
                s = s.trimmed();
                // 去掉中间所有空白（空格 / 制表符 / 全角空格等）
                s.remove(QRegularExpression("\\s+"));
                return s;
                };

            auto getD = [&](int c) -> double {
                auto cell = xlsx.cellAt(row, c);
                if (!cell) return 0.0;

                bool ok = false;
                double v = cleanStr(cell->value().toString()).toDouble(&ok);
                return ok ? v : 0.0;
                };

            auto getS = [&](int c) -> QString {
                auto cell = xlsx.cellAt(row, c);
                return cell ? cleanStr(cell->value().toString()) : QString();
                };

            if (getD(colIdx.colElev) == 0.0) {
                continue;
            }
            pt.index = autoIndex++;
            pt.pointDesc = getS(colIdx.colPointDesc);
            pt.startDistance = getD(colIdx.colStartDist);
            pt.elev = getD(colIdx.colElev);
            pt.lon = getD(colIdx.colLon);
            pt.lat = getD(colIdx.colLat);
            pt.roughness = getD(colIdx.colRoughness);

            inSectionData.points.append(pt);
        }
    }
}

void ExcelTrans::writeGuifanTableH(QString outputPath, const OutSectionData_H& outSectionData_H)
{
    Document xlsx;

    QString sheetName =
        outSectionData_H.meta.riverCode +
        outSectionData_H.meta.sectionType +
        outSectionData_H.meta.sectionName.right(5);

    if (!xlsx.selectSheet(sheetName)) {
        xlsx.addSheet(sheetName);
        xlsx.selectSheet(sheetName);
    }

    /************ 样式 ************/
    Format titleFmt, labelFmt, valueFmt, adminFmt, headFmt, cellFmt;
    Format fmtLonLat, fmDis, fmHeight;

    titleFmt.setFontSize(16);
    titleFmt.setFontBold(true);
    titleFmt.setHorizontalAlignment(Format::AlignHCenter);
    titleFmt.setVerticalAlignment(Format::AlignVCenter);
    titleFmt.setFontName(QString::fromLocal8Bit("宋体"));

    labelFmt.setFontBold(true);
    labelFmt.setBorderStyle(Format::BorderThin);
    labelFmt.setHorizontalAlignment(Format::AlignHCenter);
    labelFmt.setVerticalAlignment(Format::AlignVCenter);
    labelFmt.setFontName(QString::fromLocal8Bit("宋体"));

    valueFmt.setBorderStyle(Format::BorderThin);
    valueFmt.setHorizontalAlignment(Format::AlignHCenter);
    valueFmt.setVerticalAlignment(Format::AlignVCenter);
    valueFmt.setFontName(QString::fromLocal8Bit("宋体"));

    adminFmt = valueFmt;
    adminFmt.setNumberFormat("@");

    headFmt = labelFmt;

    cellFmt = valueFmt;

    fmtLonLat = valueFmt;
    fmtLonLat.setNumberFormat("0.0000000");

    fmDis = valueFmt;
    fmDis.setNumberFormat("0.00");

    fmHeight = valueFmt;
    fmHeight.setNumberFormat("0.000");

    /************ 1. 标题 ************/
    xlsx.mergeCells(CellRange("A1:G1"));
    xlsx.write("A1", QString::fromLocal8Bit("沟道横断面测量成果表"), titleFmt);

    /************ 2. 基本信息 ************/
    int row = 2;

    auto writePair = [&](int r, int c,
        const QString& name,
        const QVariant& val)
        {
            xlsx.write(r, c, name, labelFmt);
            xlsx.write(r, c + 1, val, valueFmt);
        };
    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("1.所在位置"), outSectionData_H.meta.location);
    for (int c =5 ; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.write(row, 4, QString::fromLocal8Bit("2.行政区划代码"), labelFmt);
    // 值（文本）
    for (int c = 5; c <= 7; ++c) {
        xlsx.write(row, c, "", adminFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    xlsx.write(row, 5, outSectionData_H.meta.adminCode, adminFmt);
    row++;

    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("3.所在沟道"), outSectionData_H.meta.riverName);
    for (int c = 5; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    writePair(row, 4, QString::fromLocal8Bit("4.河流代码"), outSectionData_H.meta.riverCode);
    row++;

    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("5.断面名称"), outSectionData_H.meta.sectionName);
    for (int c = 5; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    writePair(row, 4, QString::fromLocal8Bit("6.断面标识"), outSectionData_H.meta.sectionFlag);
    row++;

    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("7.断面类别"), outSectionData_H.meta.sectionType);
    for (int c = 5; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    writePair(row, 4, QString::fromLocal8Bit("8.断面形态"), outSectionData_H.meta.sectionShape);
    row++;

    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("9.是否跨县"),
        outSectionData_H.meta.crossCounty ? QString::fromLocal8Bit("是")
        : QString::fromLocal8Bit("否"));
    for (int c = 5; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    writePair(row, 4, QString::fromLocal8Bit("10.河床底质"), outSectionData_H.meta.bedMaterial);
    row++;

    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("11.测量方法"), outSectionData_H.meta.surveyMethod);
    for (int c = 5; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    writePair(row, 4, QString::fromLocal8Bit("12.基点高程(m)"),
        QString::number(outSectionData_H.meta.baseElev, 'f', 3));
    row++;

    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("13.基点经度(°)"),
        QString::number(outSectionData_H.meta.baseLon, 'f', 7));
    for (int c = 5; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    writePair(row, 4, QString::fromLocal8Bit("14.基点纬度(°)"),
        QString::number(outSectionData_H.meta.baseLat, 'f', 7));
    row++;

    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("15.断面方位角(°)"),
        QString::number(outSectionData_H.meta.sectionAzimuth, 'f', 7));
    for (int c = 5; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    writePair(row, 4, QString::fromLocal8Bit("16.历史最高水位(m)"),
        QString::number(outSectionData_H.meta.historyMaxWater, 'f', 3));
    row++;

    for (int c = 2; c <= 3; ++c) {
        xlsx.write(row, c, "", labelFmt);
    }
    xlsx.mergeCells(CellRange(row, 2, row, 3));
    writePair(row, 1, QString::fromLocal8Bit("17.成灾水位(m)"),
        QString::number(outSectionData_H.meta.disasterWater, 'f', 3));
    for (int c = 4; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 5, row, 7));
    row++;

    /************ 3. 特征点标题 ************/
    for (int c = 1; c <= 7; ++c) {
        xlsx.write(row, c, "", valueFmt);
    }
    xlsx.mergeCells(CellRange(row, 1, row, 7));
    xlsx.write(row, 1, QString::fromLocal8Bit("断面特征点"), headFmt);
    row++;

    /************ 4. 表头 ************/
    xlsx.write(row, 1, QString::fromLocal8Bit("垂线号"), headFmt);
    xlsx.write(row, 2, QString::fromLocal8Bit("断面特征点描述"), headFmt);
    xlsx.write(row, 3, QString::fromLocal8Bit("18.起点距(m)"), headFmt);
    xlsx.write(row, 4, QString::fromLocal8Bit("19.高程(m)"), headFmt);
    xlsx.write(row, 5, QString::fromLocal8Bit("20.经度(°)"), headFmt);
    xlsx.write(row, 6, QString::fromLocal8Bit("21.纬度(°)"), headFmt);
    xlsx.write(row, 7, QString::fromLocal8Bit("22.糙率"), headFmt);


    row++;

    /************ 5. 数据 ************/
    for (const auto& p : outSectionData_H.points)
    {
        xlsx.write(row, 1, p.verticalNo, cellFmt);
        xlsx.write(row, 2, p.pointDesc, cellFmt);
        xlsx.write(row, 3, p.startDistance, fmDis);
        xlsx.write(row, 4, p.elev, fmHeight);
        xlsx.write(row, 5, p.lon, fmtLonLat);
        xlsx.write(row, 6, p.lat, fmtLonLat);
        xlsx.write(row, 7, p.roughness, fmDis);


        row++;
    }

    /************ 6. 列宽 ************/
    xlsx.setColumnWidth(1, 20);
    xlsx.setColumnWidth(2, 16);
    xlsx.setColumnWidth(3, 16);
    xlsx.setColumnWidth(4, 21);
    xlsx.setColumnWidth(5, 13);
    xlsx.setColumnWidth(6, 13);
    xlsx.setColumnWidth(7, 13);

    xlsx.saveAs(outputPath);

}

void ExcelTrans::writeChengtuTableH(QString outputFilePath, const OutSectionData_H& outSectionData_H)
{
    // ===== 1. UTF-8 路径 =====
    QByteArray pathUtf8 = outputFilePath.toUtf8();
    lxw_workbook* workbook = workbook_new(pathUtf8.constData());//创建
    if (!workbook) return;

    // ===== 2. Sheet 名（UTF-8）=====
    QString qSheetName =
        outSectionData_H.meta.riverCode
        + outSectionData_H.meta.sectionType
        + outSectionData_H.meta.sectionName.right(5);

    QByteArray sheetNameUtf8 = qSheetName.toUtf8();
    lxw_worksheet* sheet = workbook_add_worksheet(workbook, sheetNameUtf8.constData());//表
    //列宽
    worksheet_set_column(sheet, 0, 1, 25, NULL);

    // ===== 3. 表头格式 =====
    lxw_format* fmt = workbook_add_format(workbook);
    format_set_font_name(fmt, "SimSun");
    format_set_font_size(fmt, 11);
    format_set_align(fmt, LXW_ALIGN_CENTER);
    format_set_border(fmt, LXW_BORDER_THIN);

    // ===== 4. 元信息 =====
    worksheet_write_string(sheet, 0, 0, QStringLiteral("断面名称").toUtf8().constData(), fmt);
    worksheet_write_string(sheet, 0, 1, QStringLiteral("断面编号").toUtf8().constData(), fmt);

    worksheet_write_string(sheet, 1, 0, outSectionData_H.meta.sectionName.toUtf8().constData(), fmt);
    worksheet_write_string(sheet, 1, 1, sheetNameUtf8.constData(), fmt);

    // ===== 5. 表头 =====
    int rowDataStart = 2;
    worksheet_write_string(sheet, rowDataStart, 0, QStringLiteral("平距/m").toUtf8().constData(), fmt);
    worksheet_write_string(sheet, rowDataStart, 1, QStringLiteral("高程/m").toUtf8().constData(), fmt);

    lxw_format* fmtDist = workbook_add_format(workbook);
    format_set_num_format(fmtDist, "0.00");
    format_set_font_name(fmtDist, "SimSun");
    format_set_font_size(fmtDist, 11);
    format_set_align(fmtDist, LXW_ALIGN_CENTER);
    format_set_border(fmtDist, LXW_BORDER_THIN);

    lxw_format* fmtElev = workbook_add_format(workbook);
    format_set_num_format(fmtElev, "0.000");
    format_set_font_name(fmtElev, "SimSun");
    format_set_font_size(fmtElev, 11);
    format_set_align(fmtElev, LXW_ALIGN_CENTER);
    format_set_border(fmtElev, LXW_BORDER_THIN);

    for (int i = 0; i < outSectionData_H.points.size(); ++i)
    {
        worksheet_write_number(sheet, rowDataStart + 1 + i, 0, outSectionData_H.points[i].startDistance, fmtDist);
        worksheet_write_number(sheet, rowDataStart + 1 + i, 1, outSectionData_H.points[i].elev, fmtElev);
    }

    int excelFirstRow = rowDataStart + 2;
    int excelLastRow = rowDataStart + 1 + outSectionData_H.points.size();

    // ===== 6. 平滑散点图 =====
    lxw_chart* chart = workbook_add_chart(workbook, LXW_CHART_SCATTER_SMOOTH);

    char xRange[256], yRange[256];
    snprintf(xRange, sizeof(xRange), "='%s'!$A$%d:$A$%d", sheetNameUtf8.constData(), excelFirstRow, excelLastRow);

    snprintf(yRange, sizeof(yRange), "='%s'!$B$%d:$B$%d", sheetNameUtf8.constData(), excelFirstRow, excelLastRow);

    lxw_chart_series* series = chart_add_series(chart, xRange, yRange);
    chart_series_set_marker_type(series, LXW_CHART_MARKER_NONE);





    //设置坐标轴
    chart_axis_set_name(chart->x_axis, QStringLiteral("平距 / m").toUtf8().constData());
    chart_axis_set_name(chart->y_axis, QStringLiteral("高程 / m").toUtf8().constData());

    //显示格网
    chart_axis_major_gridlines_set_visible(chart->x_axis, 0);
    chart_axis_major_gridlines_set_visible(chart->y_axis, 1);
    //图名
    chart_title_set_name(chart, sheetNameUtf8.constData());
    //图例位置和内容
    chart_legend_set_position(chart, LXW_CHART_LEGEND_BOTTOM);
    chart_series_set_name(series, sheetNameUtf8.constData());

    // 线宽
    chart_series_set_marker_size(series, 1.5);
    // chart_series_set_line_width(series, 2.25);


    lxw_chart_options options{0};
    options.x_offset = 0;
    options.y_offset = 0;
    options.x_scale = 1.5;   // 横向缩放
    options.y_scale = 1.4;   // 纵向缩放

    worksheet_insert_chart_opt(sheet, 5, 4, chart, &options);

    // worksheet_insert_chart(sheet, 5, 4, chart);

    workbook_close(workbook);
}

void ExcelTrans::readInSection_A(const QString filePath, InSectionData_A& inSectionData)
{
    QXlsx::Document xlsx(filePath);
    if (!xlsx.load())
    {
        qDebug() << "Failed to load xlsx file:" << filePath;
        return;
    }

    const int firstRow = xlsx.dimension().firstRow();
    const int lastRow = xlsx.dimension().lastRow();

    bool pointTableStarted = false;
    bool headerParsed = false;
    int headerRow1 = -1;
    PointColumnIndex_A colIdx;
    int autoIndex = 1;
    for (int row = firstRow; row <= lastRow; ++row)
    {
        QStringList rowTexts = readRowTexts(xlsx, row);
        if (rowTexts.isEmpty())
            continue;

        QString rowLine = rowTexts.join(" ");

        // ================= 表头信息 =================
        {
           
            if (rowLine.contains(QString::fromLocal8Bit("所在位置")))
                inSectionData.meta.location = valueAfterKey(xlsx, row, QString::fromLocal8Bit("所在位置"));

            if (rowLine.contains(QString::fromLocal8Bit("行政区划代码")))
                inSectionData.meta.adminCode = valueAfterKey(xlsx, row, QString::fromLocal8Bit("行政区划代码"));

            if (rowLine.contains(QString::fromLocal8Bit("所在沟道")))
                inSectionData.meta.riverName = valueAfterKey(xlsx, row, QString::fromLocal8Bit("所在沟道"));

            if (rowLine.contains(QString::fromLocal8Bit("阻水建筑物名称")))
                inSectionData.meta.damName = valueAfterKey(xlsx, row, QString::fromLocal8Bit("阻水建筑物名称"));

            if (rowLine.contains(QString::fromLocal8Bit("阻水建筑物编码")))
                inSectionData.meta.damCode = valueAfterKey(xlsx, row, QString::fromLocal8Bit("阻水建筑物编码"));

            if (rowLine.contains(QString::fromLocal8Bit("河床底质")))
                inSectionData.meta.bedMaterial = valueAfterKey(xlsx, row, QString::fromLocal8Bit("河床底质"));

            if (rowLine.contains(QString::fromLocal8Bit("成灾水位(m)")))
                inSectionData.meta.disasterWater = valueAfterKey(xlsx, row, QString::fromLocal8Bit("成灾水位/m")).toDouble();


        }


        // ================= 测点表头识别 =================
        if (!pointTableStarted &&
            rowLine.contains(QString::fromLocal8Bit("序号")) &&
            rowLine.contains(QString::fromLocal8Bit("断面标识")) &&
            rowLine.contains(QString::fromLocal8Bit("断面特征点描述")) &&
            rowLine.contains(QString::fromLocal8Bit("起点距(m)")))
        {
            headerRow1 = row;
            colIdx = parsePointHeader2RowsA(xlsx, headerRow1);
            headerParsed = colIdx.isValid();
            pointTableStarted = headerParsed;
            continue;
        }

       
        // ===== 数据行 =====
        if (pointTableStarted && headerParsed)
        {
            

            InSectionPoint_A pt;
           

            auto cleanStr = [](QString s) {
                // 去掉首尾空白
                s = s.trimmed();
                // 去掉中间所有空白（空格 / 制表符 / 全角空格等）
                s.remove(QRegularExpression("\\s+"));
                return s;
                };

            auto getD = [&](int c) -> double {
                auto cell = xlsx.cellAt(row, c);
                if (!cell) return 0.0;

                bool ok = false;
                double v = cleanStr(cell->value().toString()).toDouble(&ok);
                return ok ? v : 0.0;
                };

            auto getS = [&](int c) -> QString {
                auto cell = xlsx.cellAt(row, c);
                return cell ? cleanStr(cell->value().toString()) : QString();
                };

            if (getD(colIdx.colElev) == 0.0) {
                continue;
            }
            pt.index = autoIndex++;
            pt.sectionFlag = getS(colIdx.colSectionFlag);
            pt.pointDesc = getS(colIdx.colPointDesc);
            pt.startDist = getD(colIdx.colStartDist);
            pt.elev = getD(colIdx.colElev);
            pt.lon = getD(colIdx.colLon);
            pt.lat = getD(colIdx.colLat);
            pt.roughness = getD(colIdx.colRoughness);

            if (pt.sectionFlag.contains(QString::fromLocal8Bit("坝")) || pt.sectionFlag.contains(QString::fromLocal8Bit("游"))||
                pt.sectionFlag.contains(QString::fromLocal8Bit("桥")) || pt.sectionFlag.contains(QString::fromLocal8Bit("塘")) ||
                pt.sectionFlag.contains(QString::fromLocal8Bit("堰")) || pt.sectionFlag.contains(QString::fromLocal8Bit("涵"))||
                pt.elev==0)
            {
                continue;
            }
            inSectionData.points.append(pt);
        }
    }
}

void ExcelTrans::writeChengtuTableA(QString outputFilePath, const InSectionData_A& inSectionData_A,  QString newRvCode,QString newRvName)
{
    // ===== 1. UTF-8 路径 =====
    QByteArray pathUtf8 = outputFilePath.toUtf8();
    lxw_workbook* workbook = workbook_new(pathUtf8.constData());//创建
    if (!workbook) return;

    // ===== 2. Sheet 名（UTF-8）=====
    QString qSheetName = newRvCode;

    QString sectionName = newRvName + newRvCode.right(5);
    QByteArray sheetNameUtf8 = qSheetName.toUtf8();
    lxw_worksheet* sheet = workbook_add_worksheet(workbook, sheetNameUtf8.constData());//表
    //列宽
    worksheet_set_column(sheet, 0, 1, 25, NULL);

    // ===== 3. 表头格式 =====
    lxw_format* fmt = workbook_add_format(workbook);
    format_set_font_name(fmt, "SimSun");
    format_set_font_size(fmt, 11);
    format_set_align(fmt, LXW_ALIGN_CENTER);
    format_set_border(fmt, LXW_BORDER_THIN);

    // ===== 4. 元信息 =====
    worksheet_write_string(sheet, 0, 0, QStringLiteral("断面名称").toUtf8().constData(), fmt);
    worksheet_write_string(sheet, 0, 1, QStringLiteral("断面编号").toUtf8().constData(), fmt);

    worksheet_write_string(sheet, 1, 0, sectionName.toUtf8().constData(), fmt);
    worksheet_write_string(sheet, 1, 1, sheetNameUtf8.constData(), fmt);

    // ===== 5. 表头 =====
    int rowDataStart = 2;
    worksheet_write_string(sheet, rowDataStart, 0, QStringLiteral("平距/m").toUtf8().constData(), fmt);
    worksheet_write_string(sheet, rowDataStart, 1, QStringLiteral("高程/m").toUtf8().constData(), fmt);

    lxw_format* fmtDist = workbook_add_format(workbook);
    format_set_num_format(fmtDist, "0.00");
    format_set_font_name(fmtDist, "SimSun");
    format_set_font_size(fmtDist, 11);
    format_set_align(fmtDist, LXW_ALIGN_CENTER);
    format_set_border(fmtDist, LXW_BORDER_THIN);

    lxw_format* fmtElev = workbook_add_format(workbook);
    format_set_num_format(fmtElev, "0.000");
    format_set_font_name(fmtElev, "SimSun");
    format_set_font_size(fmtElev, 11);
    format_set_align(fmtElev, LXW_ALIGN_CENTER);
    format_set_border(fmtElev, LXW_BORDER_THIN);

    for (int i = 0; i < inSectionData_A.points.size(); ++i)
    {
        if (inSectionData_A.points[i].sectionFlag.contains(QString::fromLocal8Bit( "坝")) ||
            inSectionData_A.points[i].sectionFlag.contains(QString::fromLocal8Bit("游")) ||
            inSectionData_A.points[i].sectionFlag.contains(QString::fromLocal8Bit("涵")) ||
            inSectionData_A.points[i].sectionFlag.contains(QString::fromLocal8Bit("塘")) ||
            inSectionData_A.points[i].sectionFlag.contains(QString::fromLocal8Bit("堰")) ||
            inSectionData_A.points[i].sectionFlag.contains(QString::fromLocal8Bit("桥")))
        {
            continue;
        }
        worksheet_write_number(sheet, rowDataStart + 1 + i, 0, inSectionData_A.points[i].startDist, fmtDist);
        worksheet_write_number(sheet, rowDataStart + 1 + i, 1, inSectionData_A.points[i].elev, fmtElev);
    }

    int excelFirstRow = rowDataStart + 2;
    int excelLastRow = rowDataStart + 1 + inSectionData_A.points.size();

    // ===== 6. 平滑散点图 =====
    lxw_chart* chart = workbook_add_chart(workbook, LXW_CHART_SCATTER_SMOOTH);

    char xRange[256], yRange[256];
    snprintf(xRange, sizeof(xRange), "='%s'!$A$%d:$A$%d", sheetNameUtf8.constData(), excelFirstRow, excelLastRow);

    snprintf(yRange, sizeof(yRange), "='%s'!$B$%d:$B$%d", sheetNameUtf8.constData(), excelFirstRow, excelLastRow);

    lxw_chart_series* series = chart_add_series(chart, xRange, yRange);
    chart_series_set_marker_type(series, LXW_CHART_MARKER_NONE);





    //设置坐标轴
    chart_axis_set_name(chart->x_axis, QStringLiteral("平距 / m").toUtf8().constData());
    chart_axis_set_name(chart->y_axis, QStringLiteral("高程 / m").toUtf8().constData());

    //显示格网
    chart_axis_major_gridlines_set_visible(chart->x_axis, 0);
    chart_axis_major_gridlines_set_visible(chart->y_axis, 1);
    //图名
    chart_title_set_name(chart, sheetNameUtf8.constData());
    //图例位置和内容
    chart_legend_set_position(chart, LXW_CHART_LEGEND_BOTTOM);
    chart_series_set_name(series, sheetNameUtf8.constData());

    // 线宽
    chart_series_set_marker_size(series, 1.5);
    // chart_series_set_line_width(series, 2.25);

    //设置坐标轴范围
    // 设置 X 轴显示范围
    

    lxw_chart_options options{0};
    options.x_offset = 0;
    options.y_offset = 0;
    options.x_scale = 1.5;   // 横向缩放
    options.y_scale = 1.4;   // 纵向缩放

    worksheet_insert_chart_opt(sheet, 5, 4, chart, &options);

     //worksheet_insert_chart(sheet, 5, 4, chart);

    workbook_close(workbook);
}


