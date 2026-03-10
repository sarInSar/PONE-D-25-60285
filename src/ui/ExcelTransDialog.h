#ifndef EXCELTRANSDIALOG_H
#define EXCELTRANSDIALOG_H
#include<QDialog>
#include<qgisinterface.h>
#include <QDir>
#include <QFileInfoList>
#include"DataClassify.h"


namespace Ui { class ExcelTransDialog; }
class ExcelTransDialog :public QDialog
{
	Q_OBJECT
public:
	explicit ExcelTransDialog(QgisInterface* iface, QWidget* parent = nullptr);
	~ExcelTransDialog();

private slots:	
	void on_btnSelectExcel_clicked();
	void on_btnSelectOutputDir_clicked();
	void on_btnStart_clicked();
private:
	Ui::ExcelTransDialog* ui;
	QgisInterface* mIface = nullptr;
};


#endif // !EXCELTRANSDIALOG_H
