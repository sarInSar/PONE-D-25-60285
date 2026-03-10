#include "pluginTest.h"//具体插件的头文件
#include <qgisplugin.h>//写插件必须导入的头文件，引入 QGIS 插件系统的基类和常量定义（如插件类型枚举）


//插件入口
/*
* extern "C": 
    告诉编译器按照 C 语言的标准编译此函数。
    这非常关键，因为 C++ 会进行“符号重命名（Mangle）”，
    如果不加这个，QGIS 就找不到 classFactory 这个确切的名字
Q_DECL_EXPORT: 
    Qt 的宏，确保该函数在生成的 DLL 中是可见的（导出到外部）。
功能: 
    当用户在插件管理器中勾选插件时，QGIS 会调用这个函数。
    它就像一个“工厂”，负责在内存中实例化插件对象 pluginTest。
QgisInterface* iface: 
    这是 QGIS 传给你的“万能钥匙”，通过它你可以访问地图画布（Canvas）、菜单栏和状态栏。
*/
extern "C" Q_DECL_EXPORT QgisPlugin* classFactory(QgisInterface* iface) {
    return new pluginTest(iface);
}

//返回插件的显示名称。这是你在插件列表中看到的文字。
extern "C" Q_DECL_EXPORT QString name() { return "gyy_GIS-center"; }

//返回插件的简短描述。用户点击插件时，下方显示的介绍文字。
extern "C" Q_DECL_EXPORT QString description() { return "zhengli duanmian chengguo"; }

//返回版本号。用于管理插件更新。
extern "C" Q_DECL_EXPORT QString version() { return "1.0"; }

/*
* 告诉 QGIS 这个插件的类型。
QgisPlugin::UI: 表示这是一个带界面的插件（最常见）。
QgisPlugin::MAP_LAYER: 表示这是一个自定义图层类型的插件。
*/
extern "C" Q_DECL_EXPORT int type() { return QgisPlugin::UI; }

/*
功能: 当用户在插件管理器中取消勾选插件，或者关闭 QGIS 时，QGIS 会调用这个函数。
作用: 安全地销毁你在 classFactory 中创建的对象，释放内存，防止内存泄漏。
*/
extern "C" Q_DECL_EXPORT void unload(QgisPlugin* plugin) { delete plugin; }