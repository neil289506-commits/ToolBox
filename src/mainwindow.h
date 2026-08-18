#pragma once
#include <QMainWindow>
#include <QGraphicsDropShadowEffect>
#include <QEvent>
#include <QMouseEvent>
#include "model.h"

#ifdef Q_OS_WIN
#include <dwmapi.h>
#include <windowsx.h>
#pragma comment(lib, "dwmapi.lib")

// Acrylic Blur 效果相關定義
const UINT WCA_ACCENT_POLICY = 19;
// DWMWA_USE_IMMERSIVE_DARK_MODE = 20 已在 dwmapi.h 中定義
const UINT ACCENT_ENABLE_BLURBEHIND = 3;

struct ACCENT_POLICY {
    UINT AccentState;
    UINT AccentFlags;
    UINT GradientColor;
    UINT AnimationId;
};

struct WindowCompositionAttributeData {
    UINT Attribute;
    PVOID Data;
    UINT DataSize;
};

typedef BOOL(WINAPI* pSetWindowCompositionAttribute)(HWND, WindowCompositionAttributeData*);
#endif

class QListWidget;
class QFrame;
class QLabel;
class QTreeWidget;
class QScrollArea;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow();

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QTreeWidget* tree;
    QFrame* content;
    QLabel* title;
    QString gid;
    QPoint dragPos;
    bool isDragging = false;

    void ui();
    void reloadTree();
    void showGroup(const QString&);
    void apps();
    void addGroup();
    void addApp();
    void appMenu(const AppEntry&, QWidget*);
    void launch(const AppEntry&, bool forceAdmin = false);
    void createShortcut(const AppEntry&);
};
