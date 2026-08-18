#pragma once
#include <QDialog>
#include <QFrame>
#include <QLabel>
#include <QEvent>
#include <QMouseEvent>
#include <QPushButton>
#include <QToolButton>
#include <QTreeWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QMenu>
#include <QFileDialog>
#include <QMessageBox>
#include <QPoint>
#include "model.h"

class QLineEdit;
class QSpinBox;
class QTextEdit;
class QCheckBox;

class AppDialog : public QDialog {
    Q_OBJECT
public:
    AppDialog(QWidget* = nullptr);
    void setData(const AppEntry&);
    AppEntry data() const;
private:
    QLineEdit* n, * exe, * icon, * bg, * args;
    QSpinBox* min, * max;
    QTextEdit* desc;
    QCheckBox* admin;
    
    void pickExe();
    void pickIcon();
    void pickBg();
};
