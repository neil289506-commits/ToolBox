#pragma once
#include <QDialog>
#include <QEvent>
#include <QMouseEvent>

class QLineEdit;

class SettingsDialog : public QDialog {
    Q_OBJECT
public:
    SettingsDialog(QWidget* = nullptr);
private:
    QLineEdit* font;
    QLineEdit* revo;
};
