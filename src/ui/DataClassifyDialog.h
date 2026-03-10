#ifndef DATACLASSIFYDIALOG_H
#define DATACLASSIFYDIALOG_H

#include<QDialog>
#include<qgisinterface.h>

namespace Ui { class DataClassifyDialog; }

class DataClassifyDialog :public QDialog
{
	Q_OBJECT
public:

	explicit DataClassifyDialog(QgisInterface* iface, QWidget* parent = nullptr);
	~DataClassifyDialog();


private slots:
	void on_btnSelectDataDirHandel_clicked();
	void on_btn_selectOutputDirHandel_clicked();
	void on_btnStartHandel_clicked();

private:
	Ui::DataClassifyDialog* ui;
	QgisInterface* mIface = nullptr;

};


#endif

