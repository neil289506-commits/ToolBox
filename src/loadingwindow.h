#pragma once
#include <QWidget>
#include <QPoint>
#include <QEvent>

class QLabel;
class QProgressBar;

class LoadingWindow : public QWidget {
    Q_OBJECT
public:
    LoadingWindow();
signals:
    void finished();
private:
    QLabel* s;
    QProgressBar* p;
    QPoint dragPos;
    bool isDragging = false;
};
