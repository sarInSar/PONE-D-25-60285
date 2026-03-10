#include <QObject>//支持 Qt 对象系统的头文件，提供信号与槽机制等功能
#include <qgisplugin.h>//定义了插件的基类 QgisPlugin
#include<QMenu>

//前向声明
// 作用：告诉编译器“这些类存在”，而不需要现在就包含它们的完整头文件。
// 优点：加快编译速度，减少头文件相互依赖带来的冲突。
class QgisInterface;//QgisInterface是整个插件系统的灵魂。它是一个抽象基类，充当了你的插件与 QGIS 窗口应用程序之间的“官方接口，通过这个类，你可以控制地图、操作图层、修改菜单、显示消息、甚至调用其他的插件。
class QAction;
class pluginTestDialog;



//多继承：插件既是一个 QObject（为了处理点击事件），也是一个 QgisPlugin（为了符合 QGIS 的接口规范）。
class pluginTest : public QObject, public QgisPlugin
{
    Q_OBJECT // 宏：开启 Qt 的元对象系统，允许使用信号/槽 (signals/slots)
public:
	explicit pluginTest(QgisInterface* iface);// 构造函数，传入 QGIS 接口指针；explicit可避免隐式转换，如将一个int转换为pluginTest对象
    ~pluginTest() override;// 析构函数，override 确保正确重写基类

    void initGui() override;// 插件加载时调用：用于添加菜单和按钮
    void unload() override;// 插件卸载时调用：用于清理 UI 元素

private slots:
    void runXlsx2Shp();//执行转换处理
    void runDataClassify();//数据按线分类
	void runExcelTrans();//Excel数据转换

    void runBuildRelations();//建立关系

    void runReclassify();//重新分类

private:


    QgisInterface* mIface = nullptr;// 存储 QGIS 传来的接口指针


    QAction* mActionXlsx2Shp = nullptr;// 存储菜单/工具栏对应的动作对象
    QAction* mActonDataClassify = nullptr;
	QAction* mActionExcelTrans = nullptr;
	QAction* mActionBuildRelations = nullptr;
    QAction* mActionReclassify = nullptr;


    pluginTestDialog* mDialog = nullptr;// 预留的对话框指针


};
