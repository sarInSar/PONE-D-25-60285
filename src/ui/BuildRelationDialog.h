#ifndef BUILDRELATIONDIALOG_H
#define BUILDRELATIONDIALOG_H

#include<QDialog>
#include<qgisinterface.h>
#include<BuildRelation.h>
#include <qgsmapcanvas.h>
#include"HazardDialog.h"
#include"TargetDialog.h"

#include <qgsmaptoolemitpoint.h>
#include <qgsvectorlayer.h>
#include <qgsfeature.h>
#include <qgsgeometry.h>
#include <QDebug>
#include <QLabel>

#include<qmessagebox.h>
#include"DataClassify.h"

namespace Ui { class BuildRelationDialog; }
class BuildRelationDialog :public QDialog
{
	Q_OBJECT
public:
	explicit BuildRelationDialog(QgisInterface* iface, QWidget* parent = nullptr);
	~BuildRelationDialog();


	bool isTarget = false;

	bool isLoadSection = false;
	bool isLoadTarget = false;
	bool isLoaHazard = false;



signals:
	void setSectionLabelChange(int top, int button);
	void setHazardLabelChange(int top, int button);
	void setTargetLabelChange(int top, int button);
	

private slots:
	void on_btnSectionRiverDirHandel_clicked();//选择断面河道目录
	void on_btnLoadSectionHandle_clicked();//加载断面数据
	void on_btnLoadTargetHandel_clicked();//加载防治对象
	void on_btnLoadHazardHandel_clicked();//加载隐患要素
	void on_btnStartBuildHandel_clicked();//开始建立关系
	
	void on_btnClearAll_clicked();//清除所有关系

	void on_btnSelectEditOutputDir_clicked();//选择输出路径



	void on_addHazardRelationToTreeRight();//添加隐患关联信息到右侧树形列表
	void on_addTargetRelationToTreeRight();//添加防治对象关联信息到右侧树形列表
	
	void on_relatinItemClicked(QTreeWidgetItem* item, int column);//鼠标点击
	void on_relatinCurrentItemChanged(QTreeWidgetItem* current,QTreeWidgetItem* previous);//键盘移动


	void on_relatinTargetCurrentItemChanged(QTreeWidgetItem* current,QTreeWidgetItem* previous);
	void on_relatinTargetItemClicked(QTreeWidgetItem* item, int column);


	void on_loadOutHazardData_clicked();
	void on_loadOutTargetData_clicked();


	void on_btnExoortRelatin_clicked();//导出隐患断面关联表
	void on_btnStartRunRelationsHandle_clicked();//开始运行关联

	
private:
		Ui::BuildRelationDialog* ui;
		QgisInterface* mIface = nullptr;


		BuildRelationController* mBuildRelation = nullptr;
		QgsMapCanvas* mMapCanvas = nullptr;

		HazardDialog* mHazardDialog = nullptr;
		TargetDialog* mTargetDialog = nullptr;
		

		

private:
	QgsMapToolEmitPoint* mSelectSectionTool = nullptr;

	QLabel* mOverlayLabel = nullptr;
};




#endif // !BUILDRELATIONDIALOG_H
