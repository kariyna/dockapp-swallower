#pragma once
#include <QQuickItem>
#include <QString>
#include <QWindow>

class WindowSwallower : public QQuickItem {
    Q_OBJECT
    Q_PROPERTY(QString windowClass READ windowClass WRITE setWindowClass NOTIFY windowClassChanged)
    Q_PROPERTY(QWindow* embeddedWindow READ embeddedWindow NOTIFY embeddedWindowChanged)

public:
    WindowSwallower(QQuickItem *parent = nullptr);
    QString windowClass() const;
    void setWindowClass(const QString &windowClass);
    QWindow* embeddedWindow() const;

    Q_INVOKABLE void embed();

signals:
    void windowClassChanged();
    void embeddedWindowChanged();

private:
    QString m_windowClass;
    QWindow* m_embeddedWindow = nullptr;
};
