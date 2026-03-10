#ifndef BUILDRELATION_H
#define BUILDRELATION_H




#include"MathUtils.h"
#include<QTreeWidgetItem>
#include <qgsmapcanvas.h>
#include<qgshighlight.h>

#include "xlsxdocument.h"
#include "xlsxcell.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxchartsheet.h"
#include <xlsxwriter.h>//写出带图的xlsx

#include <QFileInfo>



using namespace QXlsx;

class BuildRelationController
{
public:
    QString riverDir;
    QString sectionPath;
    QString targetPath;
    QString hazardPath;
    QString outputDir;

    QString selectSectionId;
    QString seclectHazardId;
    QString selecctTargetId;

	QList<QString> sectionWithTargetIds;//被防治对象选中的id列表（断面-防治对象关联表）
    QList<FeatureItem> itemTargetWithSectionList;//被选择的断面（与防治对象关联）

    QString sectionHazardWithSectionId;//被选中的id（断面-隐患关联表）
	QString sectionTargetWithSectionId;//被选中的id（断面-防治对象关联表）

    //隐患要素已关联表
    hazardSectionTable hazardWithSectionTable;
	//防治对象已关联表
	targetSectionTable targetWithSectionTable;


    //隐患要素已关联表的列表
    QList<hazardSectionTable> hazardWithSectionTableList;
	//防治对象已关联表的列表
	QMap<QString,targetSectionTable> targetWithSectionTableList;

    // UI 图层容器
    QMap<QString, UiLayerItem> uiLayers;

    // 断面要素列表
    QMap<QString, FeatureItem> sectionFeatures;

    QMap<QString, FeatureItem> targetFeatures;

    QMap<QString, FeatureItem> hazardFeatures;

    QList<QgsMapLayer*> layers; //构建画布当前要显示的图层列表

	void cancerAllHighlight(FeatureType type);//全部取消高亮

    //
    QMap<QString, QTreeWidgetItem*> mTreeSectionItemMap;
    QMap< QString, QTreeWidgetItem*> mTreeHazardItemMap;
	QMap<QString, QTreeWidgetItem*> mTreeTargetItemMap;

    //设置treeSection的复选框
    void setTreeSectionChecked(QString featuredId, bool checked);
    void setTreeHazardChecked(QString featuredId, bool checked);
    void setTreeTargetChecked(QString featuredId, bool checked);


    int getRelationSectionNum();
    int getRelationHazardNum();
    int getRelationTargetNum();

    void mergeExcelsToOne_AllStyle(const QStringList& excelPaths, const QString& outExcelPath);

    

public:
    // 加载 shp
    QgsVectorLayer* loadShpLayer(const QString& shpPath);

    // 解析断面要素，将结果给断面要素列表
    void parseSectionFeatures(QgsVectorLayer* layer);

    void parseHazardFeatures(QgsVectorLayer* layer);

	void parseTargetFeatures(QgsVectorLayer* layer);

    // 选中 、 取消选中断面
    void setSectionSelected(const QString& featureId, bool checked);



    void setMapCanvas(QgsMapCanvas* canvas);
    //高亮
    void highlightSection(const QString& featureId);
    void highlightHazard(const QString& featureId);
    void hightlightTarget(const QString& featureId);

   

    


private:
    QgsMapCanvas* mMapCanvasController = nullptr;

    QgsHighlight* mSectionHighlight = nullptr;
    QgsHighlight* mHazardHighlight = nullptr;
    QgsHighlight* mTargetHighlight = nullptr;

};
#endif // !BUILDRELATION_H