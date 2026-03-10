#ifndef TARGETDIALOG_H
#define TARGETDIALOG_H

#include<QDialog>
#include<qgisinterface.h>
#include"MathUtils.h"
#include"BuildRelation.h"
#include<qtablewidget.h>

namespace Ui { class TargetDialog; }

class TargetDialog :public QDialog
{
	Q_OBJECT
public:
	explicit TargetDialog(QgisInterface* iface, QWidget* parent = nullptr);
	~TargetDialog();



	void setTableHead();
	void addTargetInfoToTable(QString targetId, QString targetName);
	void addTargetWithSectionInfoToTable(QString targetId, QString targetName, QString sectionCode, QString sectionName);

	void refreshTargetTable(const FeatureItem& itemTarget);//刷新接口
	void refreshTargetWithSectionTable(const FeatureItem& itemTarget,const FeatureItem& itemSection);

	void setBuildCon(BuildRelationController* srcBuildRelation);

	bool hasDuplicateInColumn(QTableWidget* table, int column);
	//---------------


private slots:
	void on_btnAddHandle_clicked();//添加防治对象
	void on_btnDoneHandle_clicked();//完成添加防治对象


	void on_addTargetInfoToTable(QString targetId, QString targetName);
	void on_addTargetWithSectionInfoToTable(QString targetId,QString targetName, QString sectionCode, QString sectionName);


signals:
	void addRelationListToTreeRight();

private:
	Ui::TargetDialog* ui;
	QgisInterface *mIface = nullptr;

	BuildRelationController* targetBuildRelationCon = nullptr;
public:
	int mPreviewRow = -1;   // 预览行
	int targetWithSection = 0;//是否可以添加防治对象的断面
	bool isFirstAdd = false;//是否是第一次添加防治对象断面

	QString mAddSectionId;//要添加的断面id
	QString mAddSectionName;//要添加的断面名称
};






#endif // !TARGETDIALOG_H
