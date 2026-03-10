#ifndef HAZARDDIALOG_H
#define HAZARDDIALOG_H

#include<QDialog>
#include<qgisinterface.h>
#include<signal.h>
#include"MathUtils.h"
#include"BuildRelation.h"




namespace Ui { class HazardDialog; }
class HazardDialog :public QDialog
{
	Q_OBJECT
public:
	explicit HazardDialog(QgisInterface* iface, QWidget* parent = nullptr);
	~HazardDialog();




	void setTableHead();
	void addHazardInfoToTable(QString hazardId, QString hazardName);
	void addHazardWithSectionInfoToTable(QString hazardId, QString hazardName,QString sectionCode,QString sectionName);

	void refreshHazardTable(const FeatureItem& itemHazard);//刷新接口
	void refreshHazardWithSectionTable(const FeatureItem& itemHazard, const FeatureItem& itemSection);//刷新接口

	void setBuildCon(BuildRelationController* srcBuildRelation);

private slots:
	void on_btnAddHandle_clicked();//选择断面河道目录
	void on_btnAddDoneHandle_clicked();//完成关联选择
	

	void on_addHazardInfoToTable(QString hazardId,QString hazardName);
	void on_addHazardWithSectionInfoToTable(QString hazardId, QString hazardName, QString sectionCode, QString sectionName);


signals:
	void addRelationListToTreeRight();



private:
	Ui::HazardDialog* ui;
	QgisInterface* mIface = nullptr;

	BuildRelationController* hazardBuildRelationCon = nullptr;

};




#endif // !HAZARDDIALOG_H
