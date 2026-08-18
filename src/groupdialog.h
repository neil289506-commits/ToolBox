#pragma once
#include <QDialog>
#include <QEvent>
#include <QMouseEvent>
#include "model.h"

class QLineEdit;
class QComboBox;

class GroupDialog : public QDialog {
    Q_OBJECT
public:
    GroupDialog(const QList<GroupEntry>&, QWidget* = nullptr);
    GroupEntry data() const;
private:
    QLineEdit* n;
    QComboBox* p;
    QList<GroupEntry> gs;
};
