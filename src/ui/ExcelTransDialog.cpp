#include "ExcelTransDialog.h"
#include "ui_ExcelTransDialog.h"
#include<QFileDialog>
#include<ExcelTrans.h>
#include<qmessagebox.h>
#include<qicon.h>
#include<qpushbutton.h>



ExcelTransDialog::ExcelTransDialog(QgisInterface* iface, QWidget* parent)
	: QDialog(parent),
	ui(new Ui::ExcelTransDialog),
	mIface(iface)
{
	ui->setupUi(this);


	//设置icon
	this->setWindowIcon(QIcon(":/pluginTest/res/icons/window.png"));//设置窗口图标)
	ui->btnSelectExcelDir->setIcon(QIcon(":/pluginTest/res/icons/open.png"));
	ui->btnSelectOutputDir->setIcon(QIcon(":/pluginTest/res/icons/out.png"));

	connect(ui->btnSelectExcelDir, &QPushButton::clicked, this, &ExcelTransDialog::on_btnSelectExcel_clicked);
	connect(ui->btnSelectOutputDir, &QPushButton::clicked, this, &ExcelTransDialog::on_btnSelectOutputDir_clicked);
	connect(ui->btnStartRun, &QPushButton::clicked, this, &ExcelTransDialog::on_btnStart_clicked);

}

ExcelTransDialog::~ExcelTransDialog()
{
	delete ui;
}


void ExcelTransDialog::on_btnSelectExcel_clicked()
{
	QString allDataPath = QFileDialog::getExistingDirectory(this, tr("select excel dir"), "D:\\Desktop", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
	if (!allDataPath.isEmpty())
	{
		ui->lineEdit_inputDir->clear();
		ui->lineEdit_inputDir->setText(allDataPath);
	}
}
void ExcelTransDialog::on_btnSelectOutputDir_clicked()
{
	QString outpotTopDir = QFileDialog::getExistingDirectory(this, tr("select outputTop dir"), "D:\\Desktop", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
	if (!outpotTopDir.isEmpty())
	{
		ui->lineEdit_outputDir->clear();
		ui->lineEdit_outputDir->setText(outpotTopDir);
	}
}
void ExcelTransDialog::on_btnStart_clicked()
{
	QString sectionExcelDir = ui->lineEdit_inputDir->text();

	QString outputTopDir = ui->lineEdit_outputDir->text();


	for(const QFileInfo& countyDirInfo:QDir(sectionExcelDir).entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot))
	{
		QString countyDirPath = countyDirInfo.absoluteFilePath();
		
		//获取县目录下所有的断面表文件
		QList<QString> text1;
		text1.append(QString::fromLocal8Bit("断面表"));
		QList<QString> sectionFileList = DataClassify::getFilePathForFilter(countyDirPath, QStringList() << "*.xlsx" << "*.xls", text1);
		//获取对照表
		QList<QString> text2;
		text2.append(QString::fromLocal8Bit("断面代码对照表"));
		QList<QString> sectionCodeComTableList = DataClassify::getFilePathForFilter(countyDirPath, QStringList() << "*.xlsx", text2);
		for(int  i =0;i<sectionFileList.size();i++)
		{
			QString sectionFilePath = sectionFileList[i];
			
			if (sectionFilePath.contains(QString::fromLocal8Bit("纵")))
			{
				//查找对照表
				QStringList sectionPathParts = sectionFilePath.split("/");
				QString oldRvCode = sectionPathParts[sectionPathParts.size() - 2];//倒数第二部分为旧河流代码
				QString comTablePath="";
				for (int j = 0; j < sectionCodeComTableList.size(); j++)
				{
					if (sectionCodeComTableList[j].contains(oldRvCode))
					{
						comTablePath  =sectionCodeComTableList[j];
						break;
					}
				}



				//确定输出目录
				QString sectionOldCode = sectionFilePath.split("/").last().split("-").last().replace(".xlsx","");//文件名的第一部分为旧断面代码
				QString outputGuifanPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/防治对象/") + sectionOldCode +QStringLiteral("_规范表.xlsx");
				QString outputChengtuPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/防治对象/") + sectionOldCode + QStringLiteral("_成图表.xlsx");
				QDir().mkpath(countyDirPath + "/" + QStringLiteral("电子数据/测量数据/防治对象"));
				
				//执行转换
				ExcelTrans::transZSectionData(sectionFilePath, comTablePath, outputGuifanPath, outputChengtuPath);


			}
			else if(sectionFilePath.contains(QString::fromLocal8Bit("横")))
			{	
				//查找对照表
				QStringList sectionPathParts = sectionFilePath.split("/");
				QString oldRvCode = sectionPathParts[sectionPathParts.size() - 2];//倒数第二部分为旧河流代码
				QString comTablePath = "";
				for (int j = 0; j < sectionCodeComTableList.size(); j++)
				{
					if (sectionCodeComTableList[j].contains(oldRvCode))
					{
						comTablePath = sectionCodeComTableList[j];
						break;
					}
				}

				//确定输出目录
				QString sectionOldCode = sectionFilePath.split("/").last().split("-").last().replace(".xlsx", "");//文件名的第一部分为旧断面代码
				QString outputGuifanPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/防治对象/") + sectionOldCode + QStringLiteral("_规范表.xlsx");
				QString outputChengtuPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/防治对象/") + sectionOldCode + QStringLiteral("_成图表.xlsx");
				QDir().mkpath(countyDirPath + "/" + QStringLiteral("电子数据/测量数据/防治对象"));
				//执行转换
				ExcelTrans::transHSectionData(sectionFilePath, comTablePath, outputGuifanPath, outputChengtuPath);
			}
			else if (sectionFilePath.contains(QString::fromLocal8Bit("阻水")))
			{

				//------------
				//处理照片

				//-------------

				//查找对照表
				QStringList sectionPathParts = sectionFilePath.split("/");
				QString oldRvCode = sectionPathParts[sectionPathParts.size() - 2];//倒数第二部分为旧河流代码
				QString comTablePath = "";
				QList<QString> pictureFilePathList;//照片的目标路径
				for (int j = 0; j < sectionCodeComTableList.size(); j++)
				{
					if (sectionCodeComTableList[j].contains(oldRvCode))
					{
						comTablePath = sectionCodeComTableList[j];
						break;
					}
				}

				;
				//执行转换
				InSectionData_A inSectionData_A;
				ExcelTrans::readInSection_A(sectionFilePath, inSectionData_A);

				QString newSectionCode = ExcelTrans::getNewSectionCode(comTablePath, inSectionData_A.meta.damCode);
				QString newRvName = ExcelTrans::getNewRvName(comTablePath, inSectionData_A.meta.damCode);


				//确定输出目录
				QString sectionOldCode = sectionFilePath.split("/").last().split("-").last().replace(".xlsx", "");//文件名的第一部分为旧断面代码
				QString outputChengtuPath = "";
				QString outputGuifanPath = "";
				
				if (inSectionData_A.meta.damName.contains(QString::fromLocal8Bit("桥"))
					|| inSectionData_A.meta.damName.contains(QString::fromLocal8Bit("涵")) 
					|| inSectionData_A.meta.damName.contains(QString::fromLocal8Bit("道路")) 
					|| inSectionData_A.meta.damName.contains(QString::fromLocal8Bit("跨沟")))
				{
					outputChengtuPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/跨沟道路和桥涵/") + sectionOldCode + QStringLiteral("_成图表.xlsx");
					outputGuifanPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/跨沟道路和桥涵/") + sectionOldCode + QStringLiteral("_规范表.xlsx");
					QDir().mkpath(countyDirPath + "/" + QStringLiteral("电子数据/测量数据/跨沟道路和桥涵"));

					//-------
					QDir().mkpath(countyDirPath + "/" + QStringLiteral("电子数据/照片/跨沟道路和桥涵"));


				}
				else if (inSectionData_A.meta.damName.contains(QString::fromLocal8Bit("塘"))
					|| inSectionData_A.meta.damName.contains(QString::fromLocal8Bit("堰"))
					|| inSectionData_A.meta.damName.contains(QString::fromLocal8Bit("坝")))
				{
					outputChengtuPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/塘（堰）坝/") + sectionOldCode + QStringLiteral("_成图表.xlsx");
					outputGuifanPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/塘（堰）坝/") + sectionOldCode + QStringLiteral("_规范表.xlsx");
					QDir().mkpath(countyDirPath + "/" + QStringLiteral("电子数据/测量数据/塘（堰）坝"));
					//--------
					QDir().mkpath(countyDirPath + "/" + QStringLiteral("电子数据/照片/塘（堰）坝"));

				}
				else
				{
					 outputChengtuPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/沟滩占地对象/") + sectionOldCode + QStringLiteral("_成图表.xlsx");
					 outputGuifanPath = countyDirPath + "/" + QStringLiteral("电子数据/测量数据/沟滩占地对象/") + sectionOldCode + QStringLiteral("_规范表.xlsx");
					 QDir().mkpath(countyDirPath + "/" + QStringLiteral("电子数据/测量数据/沟滩占地对象"));
					 //----
					 QDir().mkpath(countyDirPath + "/" + QStringLiteral("电子数据/照片/沟滩占地对象"));
				}
				
				

				/*int pos = outputChengtuPath.lastIndexOf('/');
				if (pos != -1) {
					outputChengtuPath.insert(pos + 1, newSectionCode+"-");
				}*/
				//ExcelTrans::writeChengtuTableA(outputChengtuPath, inSectionData_A, newSectionCode, newRvName);
				ExcelTrans::transASectionData(sectionFilePath, comTablePath, outputGuifanPath, outputChengtuPath);
			}

			
		}

	}


	
}