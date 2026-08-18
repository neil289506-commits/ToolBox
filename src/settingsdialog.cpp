#include "settingsdialog.h"
#include "model.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QFileDialog>
#include <QFontDatabase>
#include <QHBoxLayout>
#include <QLabel>
#include <QGraphicsDropShadowEffect>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include <QEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QFontDatabase>

#ifdef Q_OS_WIN
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif

SettingsDialog::SettingsDialog(QWidget* p) : QDialog(p) {
    setWindowTitle("Qt Toolbox 設定");
    setWindowModality(Qt::ApplicationModal);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setMouseTracking(true);
    
#ifdef Q_OS_WIN
    const HWND hwnd = (HWND)winId();
    BOOL darkMode = TRUE;
    DwmSetWindowAttribute(hwnd, 20, &darkMode, sizeof(darkMode));
#endif
    
    resize(620, 320);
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
    
    auto* title = new QLabel("設定");
    title->setStyleSheet("font-size: 18px; font-weight: 700; color: #ffffff;");
    l->addWidget(title);
    
    auto* f = new QFormLayout;
    f->setSpacing(12);
    
    QString savedFontPath = Store::fontPath();
    if (!savedFontPath.isEmpty() && QFileInfo(savedFontPath).exists()) {
        font = new QLineEdit(savedFontPath);
    } else {
        font = new QLineEdit(Store::fontPath().isEmpty() ? "Noto Sans TC" : Store::fontPath());
    }
    font->setStyleSheet(
        "QLineEdit { background: rgba(0,0,0,50); border: 1px solid rgba(255,255,255,20); "
        "border-radius: 8px; padding: 10px 12px; color: #ffffff; } "
        "QLineEdit:focus { border: 2px solid rgba(79,140,255,80); background: rgba(20,30,60,70); }"
    );

    auto* fontRow = new QHBoxLayout;
    fontRow->addWidget(font, 1);
    auto* pickFont = new QPushButton("選擇");
    pickFont->setStyleSheet(
        "QPushButton { background: rgba(79,140,255,80); border: 1px solid rgba(79,140,255,50); "
        "border-radius: 8px; padding: 8px 16px; color: #ffffff; font-weight: 600; } "
        "QPushButton:hover { background: rgba(79,140,255,120); }"
    );
    pickFont->setCursor(Qt::PointingHandCursor);
    fontRow->addWidget(pickFont);
    f->addRow("介面字體", fontRow);
    
    revo = new QLineEdit(Store::revoPath());
    revo->setPlaceholderText("選擇 Revo Uninstaller 路徑");
    revo->setStyleSheet(
        "QLineEdit { background: rgba(0,0,0,50); border: 1px solid rgba(255,255,255,20); "
        "border-radius: 8px; padding: 10px 12px; color: #ffffff; } "
        "QLineEdit:focus { border: 2px solid rgba(79,140,255,80); background: rgba(20,30,60,70); }"
    );
    
    auto* h = new QHBoxLayout;
    h->addWidget(revo, 1);
    auto* browse = new QPushButton("選擇");
    browse->setStyleSheet(
        "QPushButton { background: rgba(79,140,255,80); border: 1px solid rgba(79,140,255,50); "
        "border-radius: 8px; padding: 8px 16px; color: #ffffff; font-weight: 600; } "
        "QPushButton:hover { background: rgba(79,140,255,120); }"
    );
    browse->setCursor(Qt::PointingHandCursor);
    h->addWidget(browse);
    auto* openFolder = new QPushButton("開啟資料夾");
    openFolder->setStyleSheet(
        "QPushButton { background: rgba(255,255,255,12); border: 1px solid rgba(255,255,255,20); "
        "border-radius: 8px; padding: 8px 12px; color: #ffffff; font-weight: 500; } "
        "QPushButton:hover { background: rgba(255,255,255,24); }"
    );
    openFolder->setCursor(Qt::PointingHandCursor);
    h->addWidget(openFolder);
    f->addRow("Revo 路徑", h);
    
    l->addLayout(f);
    l->addStretch();

    auto* actionRow = new QHBoxLayout;
    actionRow->setSpacing(12);
    auto* cancel = new QPushButton("取消");
    cancel->setStyleSheet(
        "QPushButton { background: rgba(255,255,255,12); border: 1px solid rgba(255,255,255,20); "
        "border-radius: 8px; padding: 10px 20px; color: #ffffff; font-weight: 600; } "
        "QPushButton:hover { background: rgba(255,255,255,24); }"
    );
    cancel->setCursor(Qt::PointingHandCursor);
    actionRow->addStretch();
    actionRow->addWidget(cancel);

    auto* save = new QPushButton("確定");
    save->setObjectName("primary");
    save->setCursor(Qt::PointingHandCursor);
    actionRow->addWidget(save);
    l->addLayout(actionRow);
    
    // 添加陰影效果
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(0, 0, 0, 100));
    setGraphicsEffect(shadow);
    
    connect(pickFont, &QPushButton::clicked, this, [this] {
        QString p = QFileDialog::getOpenFileName(this, "選擇字體", {}, "字體檔案 (*.ttf *.ttc)");
        if (!p.isEmpty())
            font->setText(p);
    });

    connect(browse, &QPushButton::clicked, this, [this] {
        QString p = QFileDialog::getOpenFileName(this, "Revo Uninstaller", {}, "EXE (*.exe)");
        if (!p.isEmpty())
            revo->setText(p);
    });

    connect(openFolder, &QPushButton::clicked, this, [this] {
        QString p = revo->text().trimmed();
        if (p.isEmpty()) {
            QFileDialog::getOpenFileName(this, "開啟 Revo Uninstaller", {}, "EXE (*.exe)");
            return;
        }
        QFileInfo info(p);
        QString target = info.exists() ? (info.isDir() ? info.absoluteFilePath() : info.absolutePath()) : QDir::homePath();
        QDesktopServices::openUrl(QUrl::fromLocalFile(target));
    });

    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(save, &QPushButton::clicked, this, [this] {
        QString fontPath = font->text().trimmed();
        if (!fontPath.isEmpty() && QFileInfo(fontPath).exists()) {
            Store::setFontPath(fontPath);
            QFontDatabase db;
            int id = db.addApplicationFont(fontPath);
            if (id != -1) {
                QStringList families = db.applicationFontFamilies(id);
                if (!families.isEmpty()) {
                    QFont f(families.first());
                    f.setPointSize(10);
                    qApp->setFont(f);
                }
            }
        } else if (!fontPath.isEmpty() && !QFileInfo(fontPath).exists()) {
            Store::setFontPath(QString());
        }
        Store::setRevoPath(revo->text());
        accept();
    });
}


