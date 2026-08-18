#include "appdialog.h"
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QTreeWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QMenu>
#include <QFileDialog>
#include <QMessageBox>
#include <QPoint>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QCheckBox>
#include <QFileInfo>
#include <QIcon>
#include <QGraphicsDropShadowEffect>
#include <QEvent>
#include <QMouseEvent>

#ifdef Q_OS_WIN
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif

AppDialog::AppDialog(QWidget* p) : QDialog(p) {
    setWindowTitle("應用設定");
    setWindowModality(Qt::ApplicationModal);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setMouseTracking(true);
    
#ifdef Q_OS_WIN
    const HWND hwnd = (HWND)winId();
    BOOL darkMode = TRUE;
    DwmSetWindowAttribute(hwnd, 20, &darkMode, sizeof(darkMode));
#endif
    
    resize(700, 700);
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
    
    auto* title = new QLabel("應用設定");
    title->setStyleSheet("font-size: 18px; font-weight: 700; color: #ffffff;");
    l->addWidget(title);
    
    auto* f = new QFormLayout;
    f->setSpacing(12);
    f->setLabelAlignment(Qt::AlignRight);
    f->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    
    QString inputStyle =
        "QLineEdit, QSpinBox, QTextEdit { background: rgba(12,16,24,180); border: 1px solid rgba(255,255,255,18); "
        "border-radius: 10px; padding: 10px 12px; color: #ffffff; selection-background-color: rgba(79,140,255,80); } "
        "QLineEdit:focus, QSpinBox:focus, QTextEdit:focus { border: 2px solid rgba(79,140,255,80); background: rgba(20,30,60,70); } "
        "QSpinBox::up-button, QSpinBox::down-button { width: 22px; border-left: 1px solid rgba(255,255,255,16); background: rgba(255,255,255,8); } "
        "QSpinBox::up-arrow { width: 0; height: 0; border-left: 5px solid transparent; border-right: 5px solid transparent; border-bottom: 7px solid rgba(255,255,255,220); } "
        "QSpinBox::down-arrow { width: 0; height: 0; border-left: 5px solid transparent; border-right: 5px solid transparent; border-top: 7px solid rgba(255,255,255,220); }";
    
    QString buttonStyle =
        "QPushButton { background: rgba(255,255,255,12); border: 1px solid rgba(255,255,255,20); "
        "border-radius: 8px; padding: 8px 12px; color: #ffffff; font-weight: 500; } "
        "QPushButton:hover { background: rgba(255,255,255,24); border: 1px solid rgba(255,255,255,32); } "
        "QPushButton:pressed { background: rgba(255,255,255,16); }";
    
    n = new QLineEdit;
    n->setPlaceholderText("應用名稱");
    n->setStyleSheet(inputStyle);
    f->addRow("名稱", n);
    
    exe = new QLineEdit;
    exe->setPlaceholderText("exe 檔案路徑");
    exe->setStyleSheet(inputStyle);
    icon = new QLineEdit;
    icon->setPlaceholderText("圖標路徑");
    icon->setStyleSheet(inputStyle);
    bg = new QLineEdit;
    bg->setPlaceholderText("背景圖片路徑");
    bg->setStyleSheet(inputStyle);
    args = new QLineEdit;
    args->setPlaceholderText("啟動參數");
    args->setStyleSheet(inputStyle);
    
    auto row = [&](QLineEdit* e, const QString& t, auto fn) {
        auto* h = new QHBoxLayout;
        h->addWidget(e, 1);
        auto* b = new QPushButton(t);
        b->setStyleSheet(buttonStyle);
        b->setCursor(Qt::PointingHandCursor);
        h->addWidget(b);
        connect(b, &QPushButton::clicked, this, fn);
        return h;
    };
    
    f->addRow("EXE", row(exe, "選擇", [this] { pickExe(); }));
    f->addRow("圖標", row(icon, "選擇", [this] { pickIcon(); }));
    f->addRow("背景", row(bg, "選擇", [this] { pickBg(); }));
    f->addRow("啟動參數", args);
    
    min = new QSpinBox;
    min->setRange(0, 1048576);
    min->setSuffix(" MB");
    min->setStyleSheet(inputStyle);
    max = new QSpinBox;
    max->setRange(0, 1048576);
    max->setSuffix(" MB");
    max->setStyleSheet(inputStyle);
    f->addRow("最低記憶體", min);
    f->addRow("最高記憶體", max);
    
    admin = new QCheckBox("以管理員啟動");
    admin->setStyleSheet("color: #ffffff; spacing: 8px;");
    f->addRow("", admin);
    
    desc = new QTextEdit;
    desc->setPlaceholderText("應用說明...");
    desc->setStyleSheet(inputStyle);
    f->addRow("說明", desc);
    
    l->addLayout(f);
    l->addStretch();
    
    auto* actionRow = new QHBoxLayout;
    actionRow->setSpacing(12);

    auto* cancelBtn = new QPushButton("取消");
    cancelBtn->setCursor(Qt::PointingHandCursor);
    cancelBtn->setStyleSheet(buttonStyle);
    actionRow->addStretch();
    actionRow->addWidget(cancelBtn);

    auto* saveBtn = new QPushButton("儲存");
    saveBtn->setObjectName("primary");
    saveBtn->setCursor(Qt::PointingHandCursor);
    actionRow->addWidget(saveBtn);
    l->addLayout(actionRow);

    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    
    // 添加陰影效果
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(0, 0, 0, 100));
    setGraphicsEffect(shadow);
    
    connect(saveBtn, &QPushButton::clicked, this, [this] {
        if (!n->text().isEmpty() && !exe->text().isEmpty())
            accept();
    });
}

void AppDialog::pickExe() {
    QString p = QFileDialog::getOpenFileName(this, "EXE", {}, "Windows 程式 (*.exe)");
    if (!p.isEmpty()) {
        exe->setText(p);
        if (n->text().isEmpty())
            n->setText(QFileInfo(p).completeBaseName());
    }
}

void AppDialog::pickIcon() {
    QString p = QFileDialog::getOpenFileName(this, "圖標", {}, "圖片 (*.png *.jpg *.jpeg *.ico *.webp)");
    if (!p.isEmpty())
        icon->setText(p);
}

void AppDialog::pickBg() {
    QString p = QFileDialog::getOpenFileName(this, "背景", {}, "圖片 (*.png *.jpg *.jpeg)");
    if (!p.isEmpty())
        bg->setText(p);
}

void AppDialog::setData(const AppEntry& a) {
    n->setText(a.name);
    exe->setText(a.exePath);
    icon->setText(a.iconPath);
    bg->setText(a.backgroundPath);
    args->setText(a.arguments);
    min->setValue(a.minMemoryMB);
    max->setValue(a.maxMemoryMB);
    admin->setChecked(a.runAsAdmin);
    desc->setPlainText(a.description);
}

AppEntry AppDialog::data() const {
    AppEntry a;
    a.id = Store::makeId();
    a.name = n->text().trimmed();
    a.exePath = exe->text();
    a.iconPath = icon->text();
    a.backgroundPath = bg->text();
    a.arguments = args->text();
    a.minMemoryMB = min->value();
    a.maxMemoryMB = max->value();
    a.runAsAdmin = admin->isChecked();
    a.description = desc->toPlainText();
    return a;
}
