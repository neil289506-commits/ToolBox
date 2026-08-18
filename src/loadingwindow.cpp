#include "loadingwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QTimer>
#include <QGraphicsDropShadowEffect>
#include <QEvent>
#include <QMouseEvent>

#ifdef Q_OS_WIN
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif

LoadingWindow::LoadingWindow() {
    setFixedSize(620, 360);
    setWindowFlags(Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setMouseTracking(true);
    
#ifdef Q_OS_WIN
    const HWND hwnd = (HWND)winId();
    BOOL darkMode = TRUE;
    DwmSetWindowAttribute(hwnd, 20, &darkMode, sizeof(darkMode));
#endif
    
    auto* root = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(root);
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

    auto* titleBar = new TitleBarWidget(root);
    titleBar->setObjectName("titleBar");
    titleBar->setFixedHeight(36);
    titleBar->setCursor(Qt::OpenHandCursor);
    titleBar->setStyleSheet("background: rgba(255,255,255,6); border: 1px solid rgba(255,255,255,12); border-top-left-radius: 14px; border-top-right-radius: 14px;");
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
    redDot->setToolTip("關閉");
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
        if (isFullScreen() || isMaximized())
            showNormal();
        else
            showMaximized();
    });

    titleLayout->addWidget(trafficLights);
    titleLayout->addStretch();

    auto* t = new QLabel("Qt Toolbox");
    t->setObjectName("windowTitle");
    t->setStyleSheet("font-size: 14px; font-weight: 700; color: rgba(255,255,255,220);");
    titleLayout->addWidget(t);
    titleLayout->addStretch();
    rootLayout->addWidget(titleBar);

    auto* l = new QVBoxLayout();
    l->setContentsMargins(48, 24, 48, 48);
    l->setSpacing(16);

    s = new QLabel("初始化中...");
    s->setStyleSheet(
        "QLabel { color: rgba(200,210,230,200); font-size: 14px; "
        "background: rgba(0,0,0,30); border-radius: 8px; padding: 12px; }"
    );
    l->addWidget(s);
    l->addStretch();
    
    p = new QProgressBar;
    p->setRange(0, 100);
    p->setStyleSheet(
        "QProgressBar { background: rgba(255,255,255,12); border: 0px; border-radius: 6px; height: 12px; margin: 0px; } "
        "QProgressBar::chunk { background: rgba(79,140,255,120); border-radius: 6px; }"
    );
    l->addWidget(p);
    
    // 添加容器背景
    auto* container = new QFrame;
    container->setStyleSheet(
        "QFrame { background: rgba(28, 32, 42, 240); border: 1px solid rgba(255,255,255,16); border-radius: 16px; }"
    );
    container->setLayout(l);
    rootLayout->addWidget(container);
    
    // 添加陰影效果
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(28);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(0, 0, 0, 120));
    container->setGraphicsEffect(shadow);
    
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(root);
    setLayout(mainLayout);
    
    int e = 0;
    for (auto x : {QPair<QString, int>{"載入字體", 3000}, 
                    {"檢查資源完整性", 1500},
                    {"載入設定", 3000},
                    {"渲染 GUI", 1000}}) {
        QTimer::singleShot(e, this, [this, x] {
            s->setText(x.first);
        });
        e += x.second;
        QTimer::singleShot(e, this, [this, e] {
            p->setValue(e * 100 / 8500);
        });
    }
    QTimer::singleShot(8500, this, [this] {
        emit finished();
        close();
    });

}

