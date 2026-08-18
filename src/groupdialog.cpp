#include "groupdialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QGraphicsDropShadowEffect>
#include <QEvent>
#include <QMouseEvent>

#ifdef Q_OS_WIN
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif

GroupDialog::GroupDialog(const QList<GroupEntry>& x, QWidget* par) 
    : QDialog(par), gs(x) {
    setWindowTitle("新增群組");
    setWindowModality(Qt::ApplicationModal);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setMouseTracking(true);
    
#ifdef Q_OS_WIN
    const HWND hwnd = (HWND)winId();
    BOOL darkMode = TRUE;
    DwmSetWindowAttribute(hwnd, 20, &darkMode, sizeof(darkMode));
#endif
    
    resize(480, 280);
    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(20, 20, 20, 20);
    l->setSpacing(12);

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

    auto* dragHandle = new TitleBarWidget(this);
    dragHandle->setObjectName("dragHandle");
    dragHandle->setFixedHeight(18);
    dragHandle->setCursor(Qt::OpenHandCursor);
    dragHandle->setStyleSheet("background: transparent;");
    l->addWidget(dragHandle);
    
    auto* title = new QLabel("新增群組");
    title->setStyleSheet("font-size: 18px; font-weight: 700; color: #ffffff;");
    l->addWidget(title);
    
    auto* f = new QFormLayout;
    f->setSpacing(12);
    
    n = new QLineEdit;
    n->setPlaceholderText("輸入群組名稱");
    n->setStyleSheet(
        "QLineEdit { background: rgba(0,0,0,50); border: 1px solid rgba(255,255,255,20); "
        "border-radius: 8px; padding: 10px 12px; color: #ffffff; } "
        "QLineEdit:focus { border: 2px solid rgba(79,140,255,80); background: rgba(20,30,60,70); }"
    );
    f->addRow("名稱", n);
    
    p = new QComboBox;
    p->setStyleSheet(
        "QComboBox { background: rgba(18,22,30,180); border: 1px solid rgba(255,255,255,18); "
        "border-radius: 8px; padding: 10px 34px 10px 12px; color: #ffffff; } "
        "QComboBox:focus { border: 2px solid rgba(79,140,255,80); } "
        "QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: top right; width: 28px; "
        "border-left: 1px solid rgba(255,255,255,18); background: rgba(255,255,255,8); "
        "border-top-right-radius: 8px; border-bottom-right-radius: 8px; } "
        "QComboBox::down-arrow { image: none; width: 0px; height: 0px; border-left: 5px solid transparent; "
        "border-right: 5px solid transparent; border-top: 7px solid rgba(255,255,255,220); margin-right: 10px; } "
        "QComboBox QAbstractItemView { background: rgba(18,22,30,220); border: 1px solid rgba(255,255,255,16); "
        "border-radius: 10px; selection-background-color: rgba(79,140,255,90); selection-color: #ffffff; color: #ffffff; outline: none; }"
    );
    p->addItem("根群組", "");
    for (auto& g : gs)
        p->addItem(g.name, g.id);
    f->addRow("父群組", p);
    
    l->addLayout(f);
    l->addStretch();
    
    auto* buttonRow = new QHBoxLayout;
    buttonRow->setSpacing(12);

    auto* cancel = new QPushButton("取消");
    cancel->setStyleSheet(
        "QPushButton { background: rgba(255,255,255,12); border: 1px solid rgba(255,255,255,20); "
        "border-radius: 8px; padding: 10px 20px; color: #ffffff; font-weight: 600; } "
        "QPushButton:hover { background: rgba(255,255,255,24); }"
    );
    cancel->setCursor(Qt::PointingHandCursor);
    buttonRow->addStretch();
    buttonRow->addWidget(cancel);

    auto* b = new QPushButton("確定");
    b->setObjectName("primary");
    b->setCursor(Qt::PointingHandCursor);
    buttonRow->addWidget(b);
    l->addLayout(buttonRow);
    
    // 添加陰影效果
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(0, 0, 0, 100));
    setGraphicsEffect(shadow);
    
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(b, &QPushButton::clicked, this, [this] {
        if (!n->text().trimmed().isEmpty())
            accept();
    });
}

GroupEntry GroupDialog::data() const {
    GroupEntry g{Store::makeId(), n->text().trimmed(), p->currentData().toString()};
    return g;
}
