#include <QApplication>
#include <QFile>
#include <QFontDatabase>
#include <QFileInfo>
#include "model.h"
#include "loadingwindow.h"
#include "mainwindow.h"

static void font() {
    QString custom = Store::fontPath();
    if (!custom.isEmpty() && QFileInfo(custom).exists()) {
        QFontDatabase db;
        int id = db.addApplicationFont(custom);
        if (id != -1) {
            QStringList families = db.applicationFontFamilies(id);
            if (!families.isEmpty()) {
                QFont f(families.first());
                f.setPointSize(10);
                QApplication::setFont(f);
                return;
            }
        }
    }

    QFont f;
    for (QString x : {"Noto Sans TC", "Noto Sans CJK TC", "Nano Sans TC", "NanoSans TC", "Microsoft JhengHei UI"}) {
        if (QFontDatabase().families().contains(x)) {
            f.setFamily(x);
            f.setPointSize(10);
            QApplication::setFont(f);
            break;
        }
    }
}

int main(int argc, char** argv) {
    QApplication a(argc, argv);
    a.setApplicationName("Qt Toolbox");
    a.setOrganizationName("QtTB");
    
    QFile q(":/styles.qss");
    if (q.open(QIODevice::ReadOnly))
        a.setStyleSheet(q.readAll());
    
    auto* l = new LoadingWindow;
    l->show();
    
    QObject::connect(l, &LoadingWindow::finished, [&] {
        font();
        auto* w = new MainWindow;
        w->show();
    });
    
    return a.exec();
}
