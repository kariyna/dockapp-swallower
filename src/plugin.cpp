#include <QQmlExtensionPlugin>
#include <QQmlEngine>
#include "WindowSwallower.h"

class DockappSwallowerPlugin : public QQmlExtensionPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)
public:
    void registerTypes(const char *uri) override {
        qmlRegisterType<WindowSwallower>(uri, 1, 0, "WindowSwallower");
    }
};

#include "plugin.moc"
