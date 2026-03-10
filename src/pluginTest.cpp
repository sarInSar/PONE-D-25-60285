#include "pluginTest.h"
#include "MyDialog.h"
#include <QAction>
#include<DataClassifyDialog.h>
#include<ExcelTransDialog.h>
#include<BuildRelationDialog.h>
#include<reClassifyCounty.h>


//初始化列表：将传进来的 iface（QGIS 提供的万能钥匙）保存到成员变量 mIface 中。此时插件已经知道自己在哪个 QGIS 窗口里运行了。
pluginTest::pluginTest(QgisInterface* iface) //: mIface(iface) 
{
	this->mIface= iface;
}

pluginTest::~pluginTest()
{
}


//初始化用户界面
void pluginTest::initGui() {

    //功能1：按县对数据分类
    mActonDataClassify = new QAction(tr("dataClassify"), this);
    connect(mActonDataClassify, &QAction::triggered, this, &pluginTest::runDataClassify);

    mIface->addPluginToMenu(tr("&GYY-plugin"), mActonDataClassify);
    mIface->addToolBarIcon(mActonDataClassify);


    //功能2，执行xcecl转换为shp文件
    mActionXlsx2Shp = new QAction(tr("xlsx2shpL"), this);//创建一个动作（Action），包含名称文字
    connect(mActionXlsx2Shp, &QAction::triggered, this, &pluginTest::runXlsx2Shp);// 信号槽绑定：当点击这个动作时，执行 runrunXlsx2Shp() 函数

    mIface->addPluginToMenu(tr("&GYY-plugin"), mActionXlsx2Shp);// 将这个动作添加到 QGIS 的“插件”菜单栏中
    mIface->addToolBarIcon(mActionXlsx2Shp);// 将这个动作作为一个图标按钮添加到 QGIS 工具栏


    //功能3，执行xcecl转换
    mActionExcelTrans = new QAction(tr("excelTrans"), this);//创建一个动作（Action），包含名称文字
    connect(mActionExcelTrans, &QAction::triggered, this, &pluginTest::runExcelTrans);// 信号槽绑定：当点击这个动作时，执行 runrunXlsx2Shp() 函数

    mIface->addPluginToMenu(tr("&GYY-plugin"), mActionExcelTrans);// 将这个动作添加到 QGIS 的“插件”菜单栏中
    mIface->addToolBarIcon(mActionExcelTrans);// 将这个动作作为一个图标按钮添加到 QGIS 工具栏

	//功能4，建立关系
	mActionBuildRelations = new QAction(tr("buildRelations"), this);//创建一个动作（Action），包含名称文字
	connect(mActionBuildRelations, &QAction::triggered, this, &pluginTest::runBuildRelations);// 信号槽绑定：当点击这个动作时，执行 runrunXlsx2Shp() 函数
	
    mIface->addPluginToMenu(tr("&GYY-plugin"), mActionBuildRelations);// 将这个动作添加到 QGIS 的“插件”菜单栏中
	mIface->addToolBarIcon(mActionBuildRelations);// 将这个动作作为一个图标按钮添加到 QGIS 工具栏

    //功能5：重新按县分类
    mActionReclassify = new QAction(tr("reClassify"), this);
    connect(mActionReclassify, &QAction::triggered, this, &pluginTest::runReclassify);

    mIface->addPluginToMenu(tr("GYY-plugin"), mActionReclassify);
    mIface->addToolBarIcon(mActionReclassify);
}



//资源卸载与清理,当用户在插件管理器中取消勾选，或者关闭 QGIS 时调用。
void pluginTest::unload() {
    if (mActionXlsx2Shp) {
        mIface->removePluginMenu(tr("&GYY-plugin"), mActionXlsx2Shp);// 从 QGIS 菜单中撤销该动作
        mIface->removeToolBarIcon(mActionXlsx2Shp);// 从 QGIS 工具栏中撤销该图标
    }
    // 注意：mAction 的内存由 Qt 的父子系统管理，这里不需要手动 delete

    if (mActonDataClassify)
    {
        mIface->removePluginDatabaseMenu((tr("&GYY-plugin")), mActonDataClassify);
        mIface->removeToolBarIcon(mActonDataClassify);
    }

    if (mActionExcelTrans)
    {
        mIface->removePluginMenu(tr("&GYY-plugin"), mActionExcelTrans);
        mIface->removeToolBarIcon(mActionExcelTrans);
    }

    if(mActionBuildRelations)
    {
        mIface->removePluginMenu(tr("&GYY-plugin"), mActionBuildRelations);
        mIface->removeToolBarIcon(mActionBuildRelations);
	}

    if (mActionReclassify)
    {
        mIface->removePluginMenu(tr("GYY-plugin"), mActionReclassify);
        mIface->removeToolBarIcon(mActionReclassify);
    }
}


//业务触发入口
void pluginTest::runXlsx2Shp() {
    // 实例化对话框并显示
    // 传入 mIface 方便对话框内部操作地图
    // 指定 mIface->mainWindow() 为父窗口，保证对话框在主窗口前弹出且居中
    MyDialog dlg(mIface, mIface->mainWindow());

    // 开启模态对话框
    // 此时程序会停在这里，直到用户关闭对话框
    dlg.exec();
}

void pluginTest::runDataClassify()
{
    DataClassifyDialog dlg(mIface, mIface->mainWindow());
    dlg.exec();
}

void pluginTest::runExcelTrans()
{
	ExcelTransDialog dlg(mIface, mIface->mainWindow());
	dlg.exec();
}

void pluginTest::runBuildRelations()
{
	BuildRelationDialog dlg(mIface, mIface->mainWindow());
	dlg.exec();
}

void pluginTest::runReclassify()
{
    ReClassifyCounty dlg(mIface, mIface->mainWindow());
    dlg.exec();
}