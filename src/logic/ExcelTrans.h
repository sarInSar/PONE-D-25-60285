#ifndef EXCELTRANS_H
#define EXCELTRANS_H
#define U8(qs) (qs.toUtf8().constData())

#include<qstring.h>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QDebug>
#include "xlsxdocument.h"
#include "xlsxcell.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxchartsheet.h"
#include <xlsxwriter.h>//写出带图的xlsx
#include <QRegularExpression>


using namespace QXlsx;
//-----------------------------------纵断面结构体
struct InSectionMeta_Z
{
    QString sectionCode;          // 纵断面代码
    QString location;             // 所在位置（如：花桥镇朝阳村）
    QString riverName;             // 所在沟道
    QString adminCode;             // 行政区划代码
    bool    crossCounty;           // 是否跨县
    double  ctrlLon;               // 控制点经度
    double  ctrlLat;               // 控制点纬度
    double  ctrlElev;              // 控制点高程
    QString heightDatum;           // 高程系
    QString surveyMethod;          // 测量方法

    QString newRvCode;             //新的河流代码
};

struct InSectionPoint_Z
{
    int     index;                 // 序号
    QString pointType;             // 测量点类型（起测点 / 测点）
    double  distance;              // 距离(m)
    double  azimuth;               // 量距方向(°)（可为空，后续补算）
    double  bedElev;               // 河底高程(m)
    double  waterElev;             // 水面高程(m)
    double  lon;                   // 经度
    double  lat;                   // 纬度
    QString remark;                // 备注
};

struct InSectionData_Z
{
    InSectionMeta_Z meta;             // 表头信息
    QList<InSectionPoint_Z> points;   // 测点列表
    QList<QString> HACodes;
};


struct OutSectionMeta_Z
{
    QString location;               // 1.所在位置
    QString sectionType;            // 2.断面类别（A/B/...）
    QString riverName;              // 3.所在沟道
    QString riverCode;              // 4.河流代码
    QString sectionName;            // 5.断面名称
    QString adminCode;              // 6.行政区划代码
    bool    crossCounty;            // 7.是否跨县
    double  ctrlLon;                // 8.控制点经度
    double  ctrlLat;                // 9.控制点纬度
    double  ctrlElev;               // 10.控制点高程
    QString heightDatum;            // 11.高程系
    QString surveyMethod;           // 12.测量方法
};

struct OutSectionPoint_Z
{
    int     verticalNo;             // 垂线号（0,1,2,...）
    QString pointType;              // 起点 / 测点
    double  stepDistance;           // 13.距离(m)（相邻点）
    double  azimuth;                // 14.量距方向(°)
    double  bedElev;                // 15.河底高程(m)
    double  waterElev;              // 16.水面高程(m)
    double  lon;                    // 17.经度
    double  lat;                    // 18.纬度
};
//测点表头的列索引
struct PointColumnIndex
{
    int colIndex = -1;
    int colPointType = -1;
    int colDistance = -1;
    int colAzimuth = -1;
    int colBedElev = -1;
    int colWaterElev = -1;
    int colLon = -1;
    int colLat = -1;
    int colRemark = -1;

    bool isValid() const
    {
        return colIndex >= 0 && colDistance >= 0;
    }
};


struct OutSectionData_Z
{
    OutSectionMeta_Z meta;             // 表头信息
    QList<OutSectionPoint_Z> points;   // 断面特征点
};
//------------------------------------------------横断面结构体

// 输入表 — 表头信息
struct InSectionMeta_H
{
    QString crossSectionCode;     // 横断面代码
    QString longitudinalCode;     // 纵断面代码

    QString location;             // 所在位置
    QString adminCode;            // 行政区划代码
    QString riverName;            // 所在沟道

    QString sectionFlag;          // 断面标识（是否控制断面）
    QString sectionShape;         // 断面形态（矩形、梯形等）
    bool    crossCounty = false;  // 是否跨县

    QString bedMaterial;          // 河床底质
    QString surveyMethod;         // 测量方法

    double  baseLon = 0.0;        // 基点经度(°)
    double  baseLat = 0.0;        // 基点纬度(°)
    double  baseElev = 0.0;       // 基点高程(m)

    double  sectionAzimuth = 0.0; // 断面方位角(°)
    double  historyMaxWater = 0.0;// 历史最高水位(m)
    double  disasterWater = 0.0;  // 成灾水位(m)

    QString newRvCode;             //新的河流代码
};

// 横断面 — 单个断面特征点（输入）
struct InSectionPoint_H
{
    int     index = 0;             // 序号
    QString pointDesc;             // 断面特征点描述
    double  startDistance = 0.0;   // 起点距(m)
    double  elev = 0.0;            // 高程(m)
    double  lon = 0.0;             // 经度(°)
    double  lat = 0.0;             // 纬度(°)
    double  roughness = 0.0;       // 糙率
};


// 横断面 — 完整输入数据
struct InSectionData_H
{
    InSectionMeta_H              meta;     // 表头信息
    QList<InSectionPoint_H>      points;   // 断面特征点
};

// ===============================
// 横断面 — 表头信息（输出）
// ===============================
struct OutSectionMeta_H
{
    QString location;             // 1. 所在位置
    QString adminCode;            // 2. 行政区划代码
    QString riverName;            // 3. 所在沟道
    QString riverCode;            // 4. 河流代码
    QString sectionName;          // 5. 断面名称
    QString sectionFlag;          // 6. 断面标识（上下游等）
    QString sectionType;          // 7. 断面类别
    QString sectionShape;         // 8. 断面形态
    bool    crossCounty = false;  // 9. 是否跨县
    QString bedMaterial;          // 10. 河床底质
    QString surveyMethod;         // 11. 测量方法

    double  baseElev = 0.0;       // 12. 基点高程(m)
    double  baseLon = 0.0;        // 13. 基点经度(°)
    double  baseLat = 0.0;        // 14. 基点纬度(°)
    double  sectionAzimuth = 0.0; // 15. 断面方位角(°)
    double  historyMaxWater = 0.0;// 16. 历史最高水位(m)
    double  disasterWater = 0.0;  // 17. 成灾水位(m)
};

// 横断面 — 单个成果断面特征点
struct OutSectionPoint_H
{
    int     verticalNo = 0;        // 垂线号
    QString pointDesc;             // 断面特征点描述
    double  startDistance = 0.0;   // 起点距(m)
    double  elev = 0.0;            // 高程(m)
    double  lon = 0.0;             // 经度(°)
    double  lat = 0.0;             // 纬度(°)
    double  roughness = 0.0;       // 糙率
};


// 横断面 — 完整成果数据
struct OutSectionData_H
{
    OutSectionMeta_H             meta;     // 表头信息
    QList<OutSectionPoint_H>     points;   // 断面特征点
};


// 横断面测点表 — Excel 列索引
struct PointColumnIndex_H
{
    int colIndex = -1;   // 序号
    int colPointDesc = -1;   // 断面特征点描述
    int colStartDist = -1;   // 起点距
    int colElev = -1;   // 高程
    int colLon = -1;   // 经度
    int colLat = -1;   // 纬度
    int colRoughness = -1;   // 糙率

    bool isValid() const
    {
        return colIndex >= 0 && colStartDist >= 0 && colElev >= 0;
    }
};

//--------------------------------------阻水断面结构体
struct InSectionPoint_A
{
    int index;                  // 序号
    QString sectionFlag;        // 断面标识（如横断面）
    QString pointDesc;          // 断面特征点描述（如林地）
    double startDist;           // 起点距(m)
    double elev;                // 高程(m)
    double lon;                 // 经度(°)
    double lat;                 // 纬度(°)
    double roughness;           // 糙率
};

struct InSectionMeta_A
{
    QString location;           // 所在位置（如石阡县花桥镇冷水坝村）
    QString adminCode;          // 行政区划代码
    QString riverName;          // 所在沟道
    QString damName;            // 阻水建筑物名称
    QString bedMaterial;        // 河床底质
    QString damCode;            // 阻水建筑物编码
    double disasterWater;       // 成灾水位(m)（可为空或 /）
    QString sFlowMethod;        // S流计算方式
    QString sFlowShape;         // S流概化形态
    double sFlowArea;           // S流面积
    QString newRvCode;             //新的河流代码
};

struct InSectionData_A
{
    InSectionMeta_A meta;               // 表头信息
    QList<InSectionPoint_A> points;     // 测点列表
};


struct PointColumnIndex_A
{
    int colIndex = -1;   // 序号
    int colSectionFlag = -1;//断面标识
    int colPointDesc = -1;   // 断面特征点描述
    int colStartDist = -1;   // 起点距
    int colElev = -1;   // 高程
    int colLon = -1;   // 经度
    int colLat = -1;   // 纬度
    int colRoughness = -1;   // 糙率

    bool isValid() const
    {
        return colIndex >= 0 && colStartDist >= 0 && colElev >= 0;
    }
};

class ExcelTrans
{
	public:
		static void readInSection_Z(const QString& filePath, InSectionData_Z& inSectionData);
        static void writeGuifanTable(QString outputFilePath, const OutSectionData_Z& outSectionData_Z);
        static void writeChengtuTable(QString outputFilePath, const OutSectionData_Z& outSectionData_Z);
       //----------------------------------
        static void readInSection_H(const QString filePath, InSectionData_H& inSectionData);
        static void writeGuifanTableH(QString outputPath, const OutSectionData_H& outSectionData_H);
        static void writeChengtuTableH(QString outputFilePath, const OutSectionData_H& outSectionData_H);
        //----------------------------------
        static void readInSection_A(const QString filePath, InSectionData_A& inSectionData);
        static void writeChengtuTableA(QString outputFilePath, const InSectionData_A& inSectionData_A,QString newRvCode, QString newRvName);
		//static void writeGuifanTableA(QString outputFilePath, const OutSectionData_H& inSectionData_A, QString newRvCode, QString newRvName);

        //----------------------------------
        static QStringList readRowTexts(QXlsx::Document& xlsx, int row);
        static QString valueAfterKey(QXlsx::Document& xlsx, int row, const QString& key);
        static QString getNewSectionCode(QString comTable, QString oldSectionCode);
        static QString getNewRvName(QString comTable, QString oldSectionCode);


        //----------------------------------------
        static void trans(const InSectionData_Z& inSectionData_Z, OutSectionData_Z& outSectionData_Z,QString newSectionCode,QString newRvName);
        static void transH(const InSectionData_H& inSectionData_H, OutSectionData_H& outSectionData_H, QString newSectionCode, QString newRvName);
		static void transA(const InSectionData_A& inSectionData_A, OutSectionData_H& outSectionData_A, QString newSectionCode, QString newRvName);
        //----------------------------
		static void transZSectionData(const QString& inputPathDataTable, const QString& inputPathComTable, const QString& outputPathGuifan, const QString& outputPathChengtu);
        static void transHSectionData(const QString& inputPathDataTable, const QString& inputPathComTable, const QString& outputPathGuifan, const QString& outputPathChengtu);
		static void transASectionData(const QString& inputPathDataTable, const QString& inputPathComTable, const QString& outputPathGuifan, const QString& outputPathChengtu);

        //----------------
		static void transAPictures(const QString& sectionList, const QString& picPath, const QString& newRvCode);

};


#endif // !EXCELTRANS_H


