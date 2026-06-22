#include "WindowSwallower.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <QGuiApplication>

Window findWindowByClass(Display* dpy, Window top, const char* targetClass) {
    Window root_return, parent_return;
    Window *children = nullptr;
    unsigned int nchildren = 0;
    
    XClassHint classHint;
    if (XGetClassHint(dpy, top, &classHint)) {
        bool match = false;
        if (classHint.res_class && QString(classHint.res_class) == targetClass) match = true;
        else if (classHint.res_name && QString(classHint.res_name) == targetClass) match = true;
        
        if (classHint.res_name) XFree(classHint.res_name);
        if (classHint.res_class) XFree(classHint.res_class);
        if (match) return top;
    }
    
    if (XQueryTree(dpy, top, &root_return, &parent_return, &children, &nchildren)) {
        for (unsigned int i = 0; i < nchildren; i++) {
            Window w = findWindowByClass(dpy, children[i], targetClass);
            if (w != 0) {
                if (children) XFree(children);
                return w;
            }
        }
        if (children) XFree(children);
    }
    return 0;
}

WindowSwallower::WindowSwallower(QQuickItem *parent) : QQuickItem(parent) {}

QString WindowSwallower::windowClass() const { return m_windowClass; }
void WindowSwallower::setWindowClass(const QString &wc) {
    if (m_windowClass != wc) {
        m_windowClass = wc;
        emit windowClassChanged();
    }
}

QWindow* WindowSwallower::embeddedWindow() const { return m_embeddedWindow; }

void WindowSwallower::embed() {
    Display *dpy = XOpenDisplay(nullptr);
    if (!dpy) return;
    
    Window root = DefaultRootWindow(dpy);
    Window dockApp = findWindowByClass(dpy, root, m_windowClass.toUtf8().constData());
    
    if (dockApp != 0) {
        if (m_embeddedWindow) {
            m_embeddedWindow->deleteLater();
        }
        
        // This is the magic bullet. It forces Qt to natively wrap and manage the X11 window.
        m_embeddedWindow = QWindow::fromWinId(dockApp);
        emit embeddedWindowChanged();
    }
    XCloseDisplay(dpy);
}
