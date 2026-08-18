#include "mainwindow.h"
#include "groupdialog.h"
#include "appdialog.h"
#include "settingsdialog.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QMenu>
#include <QMessageBox>
#include <QProcess>
#include <QDesktopServices>
#include <QFileInfo>
#include <QScrollArea>
#include <QFileDialog>
#include <QInputDialog>
#include <QIcon>
#include <QPixmap>
#include <QDir>
#include <QSettings>
#include <QStandardPaths>
#include <QEvent>
#include <QMouseEvent>
#ifdef Q_OS_WIN
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#endif
MainWindow::MainWindow() {
    ui();
    reloadTree();
}

void MainWindow::mousePressEvent(QMouseEvent* event) {
    QMainWindow::mousePressEvent(event);
}

void MainWindow::mouseMoveEvent(QMouseEvent* event) {
    QMainWindow::mouseMoveEvent(event);
}

void MainWindow::mouseReleaseEvent(QMouseEvent* event) {
    QMainWindow::mouseReleaseEvent(event);
}


void MainWindow::ui() {
    // 設置窗口屬性 - 支援毛玻璃和透明背景
    setWindowFlags(Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    
#ifdef Q_OS_WIN
    // Windows 毛玻璃效果
    const HWND hwnd = (HWND)winId();
    
    // 設置暗色模式
    BOOL darkMode = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &darkMode, sizeof(darkMode));
    
    // 啟用背景模糊效果
    ACCENT_POLICY accent = {ACCENT_ENABLE_BLURBEHIND, 0, 0, 0};
    WindowCompositionAttributeData data;
    data.Attribute = WCA_ACCENT_POLICY;
    data.Data = &accent;
    data.DataSize = sizeof(accent);
    
    // 動態獲取 SetWindowCompositionAttribute 函數
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32) {
        pSetWindowCompositionAttribute SetWindowCompositionAttribute = 
            (pSetWindowCompositionAttribute)GetProcAddress(hUser32, "SetWindowCompositionAttribute");
        if (SetWindowCompositionAttribute) {
            SetWindowCompositionAttribute(hwnd, &data);
        }
    }
#endif
    
    auto* r = new QWidget;
    r->setStyleSheet("background: transparent;");
    auto* rootLayout = new QVBoxLayout(r);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    class TitleBarWidget : public QWidget {
    public:
        explicit TitleBarWidget(QWidget* parent = nullptr) : QWidget(parent) {}
    protected:
        void mousePressEvent(QMouseEvent* event) override {
            if (event->button() == Qt::LeftButton) {
                dragPos_ = event->globalPos() - window()->frameGeometry().topLeft();
                isDragging_ = true;
            }
        }
        void mouseMoveEvent(QMouseEvent* event) override {
            if (isDragging_ && (event->buttons() & Qt::LeftButton))
                window()->move(event->globalPos() - dragPos_);
        }
        void mouseReleaseEvent(QMouseEvent* event) override {
            if (event->button() == Qt::LeftButton)
                isDragging_ = false;
        }
    private:
        QPoint dragPos_;
        bool isDragging_ = false;
    };

    auto* titleBar = new TitleBarWidget;
    titleBar->setObjectName("titleBar");
    titleBar->setFixedHeight(36);
    titleBar->setCursor(Qt::OpenHandCursor);
    titleBar->setStyleSheet(
        "QWidget#titleBar { background: rgba(255,255,255,6); border: 1px solid rgba(255,255,255,10); "
        "border-top-left-radius: 12px; border-top-right-radius: 12px; border-bottom: 1px solid rgba(255,255,255,8); }"
    );
    auto* titleLayout = new QHBoxLayout(titleBar);
    titleLayout->setContentsMargins(12, 8, 12, 8);
    titleLayout->setSpacing(8);

    auto* trafficLights = new QWidget;
    trafficLights->setFixedWidth(72);
    auto* trafficLayout = new QHBoxLayout(trafficLights);
    trafficLayout->setContentsMargins(0, 0, 0, 0);
    trafficLayout->setSpacing(8);

    auto* redDot = new QPushButton;
    redDot->setObjectName("trafficRed");
    redDot->setFixedSize(12, 12);
    redDot->setCursor(Qt::PointingHandCursor);
    redDot->setStyleSheet(
        "QPushButton#trafficRed { background: #ff5f57; border: none; border-radius: 6px; } "
        "QPushButton#trafficRed:hover { background: #ff7d73; } "
        "QPushButton#trafficRed:pressed { background: #e64b46; }"
    );
    redDot->setToolTip("關閉視窗");
    trafficLayout->addWidget(redDot);
    connect(redDot, &QPushButton::clicked, this, &QWidget::close);

    auto* yellowDot = new QPushButton;
    yellowDot->setObjectName("trafficYellow");
    yellowDot->setFixedSize(12, 12);
    yellowDot->setCursor(Qt::PointingHandCursor);
    yellowDot->setStyleSheet(
        "QPushButton#trafficYellow { background: #ffbd2e; border: none; border-radius: 6px; } "
        "QPushButton#trafficYellow:hover { background: #ffd35f; } "
        "QPushButton#trafficYellow:pressed { background: #e8a71d; }"
    );
    yellowDot->setToolTip("最小化");
    trafficLayout->addWidget(yellowDot);
    connect(yellowDot, &QPushButton::clicked, this, &QWidget::showMinimized);

    auto* greenDot = new QPushButton;
    greenDot->setObjectName("trafficGreen");
    greenDot->setFixedSize(12, 12);
    greenDot->setCursor(Qt::PointingHandCursor);
    greenDot->setStyleSheet(
        "QPushButton#trafficGreen { background: #28c840; border: none; border-radius: 6px; } "
        "QPushButton#trafficGreen:hover { background: #57d96c; } "
        "QPushButton#trafficGreen:pressed { background: #1fa334; }"
    );
    greenDot->setToolTip("最大化 / 還原");
    trafficLayout->addWidget(greenDot);
    connect(greenDot, &QPushButton::clicked, this, [this] {
        if (isMaximized())
            showNormal();
        else
            showMaximized();
    });

    titleLayout->addWidget(trafficLights);
    titleLayout->addStretch();

    auto* titleLabel = new QLabel("Qt Toolbox");
    titleLabel->setObjectName("windowTitle");
    titleLabel->setStyleSheet("color: rgba(255,255,255,220); font-weight: 700; font-size: 14px;");
    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();
    rootLayout->addWidget(titleBar);

    auto* m = new QHBoxLayout;
    m->setContentsMargins(12, 0, 12, 12);
    m->setSpacing(12);
    rootLayout->addLayout(m);
    
    auto* side = new QFrame;
    side->setObjectName("sidebar");
    side->setFixedWidth(280);
    auto* sl = new QVBoxLayout(side);
    sl->setContentsMargins(16, 16, 16, 16);
    sl->setSpacing(12);
    
    auto* b = new QLabel("Qt Toolbox");
    b->setObjectName("title");
    sl->addWidget(b);
    
    auto* subtitle = new QLabel("應用工具箱");
    subtitle->setObjectName("muted");
    sl->addWidget(subtitle);
    
    auto* separator = new QFrame;
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet("background: rgba(255,255,255,12); margin: 8px 0px;");
    separator->setFixedHeight(1);
    sl->addWidget(separator);
    
    tree = new QTreeWidget;
    tree->setHeaderHidden(true);
    tree->setStyleSheet(
        "QTreeWidget { background: rgba(0,0,0,30); border: 1px solid rgba(255,255,255,12); border-radius: 8px; } "
        "QTreeWidget::item { padding: 4px; }"
    );
    sl->addWidget(tree, 1);
    
    auto* ng = new QPushButton("+ 新增群組");
    ng->setCursor(Qt::PointingHandCursor);
    sl->addWidget(ng);
    
    auto* set = new QPushButton("⚙ 設定");
    set->setCursor(Qt::PointingHandCursor);
    sl->addWidget(set);
    
    m->addWidget(side);
    
    content = new QFrame;
    content->setObjectName("panel");
    auto* cl = new QVBoxLayout(content);
    cl->setContentsMargins(20, 20, 20, 20);
    cl->setSpacing(16);
    
    auto* head = new QHBoxLayout;
    head->setContentsMargins(0, 0, 0, 0);
    head->setSpacing(12);
    
    title = new QLabel("選擇群組");
    title->setObjectName("title");
    head->addWidget(title);
    head->addStretch();
    
    auto* plus = new QToolButton;
    plus->setText("➕");
    plus->setStyleSheet(
        "QToolButton { background: rgba(79,140,255,80); border: 1px solid rgba(79,140,255,50); "
        "border-radius: 8px; padding: 8px; color: #ffffff; font-size: 16px; font-weight: 600; } "
        "QToolButton:hover { background: rgba(79,140,255,120); } "
        "QToolButton:pressed { background: rgba(79,140,255,60); }"
    );
    plus->setCursor(Qt::PointingHandCursor);
    head->addWidget(plus);
    cl->addLayout(head);
    
    auto* appLabel = new QLabel("應用程式");
    appLabel->setStyleSheet("font-size: 13px; font-weight: 600; color: rgba(255,255,255,180);");
    cl->addWidget(appLabel);
    
    m->addWidget(content, 1);
    
    setCentralWidget(r);
    resize(1400, 840);
    setWindowTitle("Qt Toolbox");

    // 添加窗口陰影效果
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(24);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(0, 0, 0, 100));
    r->setGraphicsEffect(shadow);
    
    connect(ng, &QPushButton::clicked, this, &MainWindow::addGroup);
    connect(set, &QPushButton::clicked, this, [this] {
        SettingsDialog(this).exec();
    });
    
    connect(tree, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem* i, int) {
        gid = i->data(0, Qt::UserRole).toString();
        if (!gid.isEmpty())
            showGroup(gid);
    });
    
    connect(plus, &QToolButton::clicked, this, [this, plus] {
        QMenu q;
        auto* a = q.addAction("新增應用");
        auto* g = q.addAction("新增群組");
        auto* x = q.addAction("新增資料夾捷徑");
        auto* c = q.exec(plus->mapToGlobal(QPoint(0, plus->height())));
        if (c == a)
            addApp();
        else if (c == g)
            addGroup();
        else if (c == x) {
            QString p = QFileDialog::getExistingDirectory(this, "資料夾");
            if (!p.isEmpty())
                QMessageBox::information(this, "資料夾", "已選擇：" + p);
        }
    });
}

void MainWindow::reloadTree() {
    tree->clear();
    QHash<QString, QTreeWidgetItem*> map;
    
    for (auto& g : Store::groups()) {
        auto* i = new QTreeWidgetItem;
        i->setText(0, g.name);
        i->setData(0, Qt::UserRole, g.id);
        map[g.id] = i;
        if (g.parentId.isEmpty())
            tree->addTopLevelItem(i);
        else if (map.contains(g.parentId))
            map[g.parentId]->addChild(i);
        else
            tree->addTopLevelItem(i);
    }
}

void MainWindow::showGroup(const QString& g) {
    title->setText([&] {
        for (auto& x : Store::groups())
            if (x.id == g)
                return x.name;
        return g;
    }());
    apps();
}

void MainWindow::apps() {
    while (content->layout()->count() > 2) {
        auto* x = content->layout()->takeAt(2);
        if (x->widget())
            x->widget()->deleteLater();
        delete x;
    }
    
    auto* s = new QScrollArea;
    s->setWidgetResizable(true);
    s->setFrameShape(QFrame::NoFrame);
    auto* w = new QWidget;
    auto* grid = new QGridLayout(w);
    int i = 0;
    
    for (auto& a : Store::apps(gid)) {
        auto* c = new QFrame;
        c->setObjectName("card");
        c->setMinimumSize(280, 170);
        auto* v = new QVBoxLayout(c);
        
        if (!a.backgroundPath.isEmpty()) {
            c->setStyleSheet(QString("QFrame#card{background-image:url('%1');background-position:center;border-radius:18px;}").arg(a.backgroundPath));
        }
        
        auto* h = new QHBoxLayout;
        auto* ic = new QLabel;
        ic->setFixedSize(44, 44);
        QIcon q = a.iconPath.isEmpty() ? QIcon(a.exePath) : QIcon(a.iconPath);
        if (!q.isNull())
            ic->setPixmap(q.pixmap(44, 44));
        h->addWidget(ic);
        
        auto* n = new QLabel(a.name);
        n->setStyleSheet("font-size:18px;font-weight:600;");
        h->addWidget(n, 1);
        
        auto* more = new QToolButton;
        more->setText("⋯");
        h->addWidget(more);
        v->addLayout(h);
        
        auto* d = new QLabel(a.description.isEmpty() ? a.exePath : a.description);
        d->setWordWrap(true);
        d->setStyleSheet("background:rgba(0,0,0,90);border-radius:8px;padding:6px;");
        v->addWidget(d, 1);
        
        auto* run = new QPushButton("啟動");
        run->setObjectName("primary");
        v->addWidget(run);
        
        connect(run, &QPushButton::clicked, this, [this, a] { launch(a); });
        connect(more, &QToolButton::clicked, this, [this, a, more] { appMenu(a, more); });
        
        grid->addWidget(c, i / 3, i % 3);
        i++;
    }
    
    s->setWidget(w);
    content->layout()->addWidget(s);
}

void MainWindow::addGroup() {
    GroupDialog d(Store::groups(), this);
    if (d.exec() == QDialog::Accepted) {
        Store::saveGroup(d.data());
        reloadTree();
    }
}

void MainWindow::addApp() {
    if (gid.isEmpty()) {
        QMessageBox::information(this, "提示", "先選擇群組");
        return;
    }
    AppDialog d(this);
    if (d.exec() == QDialog::Accepted) {
        auto a = d.data();
        a.groupId = gid;
        Store::saveApp(a);
        createShortcut(a);
        apps();
    }
}

void MainWindow::launch(const AppEntry& a, bool force) {
#ifdef Q_OS_WIN
    bool admin = force || a.runAsAdmin;
    QString par = a.arguments;
    if (admin)
        ShellExecuteW(nullptr, L"runas", (LPCWSTR)a.exePath.utf16(), (LPCWSTR)par.utf16(), nullptr, SW_SHOWNORMAL);
    else
        QProcess::startDetached(a.exePath, QProcess::splitCommand(par), QFileInfo(a.exePath).absolutePath());
#else
    QProcess::startDetached(a.exePath, QProcess::splitCommand(a.arguments));
#endif
}

void MainWindow::createShortcut(const AppEntry& a) {
#ifdef Q_OS_WIN
    QString desktop = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString path = QDir(desktop).filePath(a.name + ".lnk");
    
    CoInitialize(nullptr);
    IShellLinkW* link = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW, (void**)&link))) {
        link->SetPath((LPCWSTR)a.exePath.utf16());
        link->SetArguments((LPCWSTR)a.arguments.utf16());
        IPersistFile* p = nullptr;
        if (SUCCEEDED(link->QueryInterface(IID_IPersistFile, (void**)&p))) {
            p->Save((LPCWSTR)path.utf16(), TRUE);
            p->Release();
        }
        link->Release();
    }
    CoUninitialize();
#endif
}

void MainWindow::appMenu(const AppEntry& a, QWidget* w) {
    QMenu q;
    auto* ad = q.addAction("這次用管理員啟動");
    auto* ed = q.addAction("編輯設定");
    auto* sf = q.addAction("開啟設定資料夾");
    auto* ef = q.addAction("開啟 EXE 資料夾");
    auto* sc = q.addAction("重新建立桌面捷徑");
    q.addSeparator();
    auto* rv = q.addAction("用 Revo Uninstaller 卸載");
    auto* del = q.addAction("刪除捷徑");
    auto* u = q.addAction("刪除應用設定");
    auto* x = q.exec(w->mapToGlobal(QPoint(0, w->height())));
    if (!x)
        return;
    
    if (x == ad)
        launch(a, true);
    else if (x == ed) {
        AppDialog d(this);
        d.setData(a);
        if (d.exec() == QDialog::Accepted) {
            Store::deleteApp(a.groupId, a.id);
            auto b = d.data();
            b.id = a.id;
            b.groupId = a.groupId;
            Store::saveApp(b);
            apps();
        }
    }
    else if (x == sf)
        QDesktopServices::openUrl(QUrl::fromLocalFile(Store::appDir(a.groupId, a.id)));
    else if (x == ef)
        QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(a.exePath).absolutePath()));
    else if (x == sc)
        createShortcut(a);
    else if (x == del) {
        QString p = QDir(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation)).filePath(a.name + ".lnk");
        if (QMessageBox::question(this, "確認", "確定刪除桌面捷徑？") == QMessageBox::Yes)
            QFile::remove(p);
    }
    else if (x == u) {
        if (QMessageBox::question(this, "確認", "確定刪除應用設定？") == QMessageBox::Yes) {
            Store::deleteApp(a.groupId, a.id);
            apps();
        }
    }
    else if (x == rv) {
        QString p = Store::revoPath();
        if (p.isEmpty() || !QFileInfo::exists(p)) {
            p = QFileDialog::getOpenFileName(this, "選擇 Revo Uninstaller", {}, "Revo (*.exe)");
            if (!p.isEmpty())
                Store::setRevoPath(p);
        }
        if (!p.isEmpty())
            QProcess::startDetached(p, QStringList() << "/i" << a.exePath);
    }
}
