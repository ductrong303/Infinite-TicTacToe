#ifndef BOARDWIDGET_H
#define BOARDWIDGET_H

#include <QWidget>
#include <QRegularExpression>
#include <qpushbutton.h>
#include "gamelogic.h"
namespace Ui {
class BoardWidget;
}

class BoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BoardWidget(QWidget *parent = nullptr);
    ~BoardWidget();

private:
    Ui::BoardWidget *ui;
    void waitForInput();
    QPushButton* highlightedCell;

signals:
    void cellClicked(int r, int c);
    void restartClicked();

public slots:
    // void cellClicked(int r, int c);
    void updateBoard(const BoardState& boardState);
    void updateMessage(const QString &msg, bool highlight);
};

#endif // BOARDWIDGET_H
