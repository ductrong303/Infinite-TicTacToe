#include "boardwidget.h"
#include "ui_boardwidget.h"

BoardWidget::BoardWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BoardWidget)
{
    ui->setupUi(this);
    const QList<QPushButton*> buttons = ui->gridLayout->parentWidget()
                                             ->findChildren<QPushButton*>(QRegularExpression("^Cell\\d\\d$"));
    for (auto* btn :buttons){
        const QString name = btn->objectName();
        if(name.startsWith("Cell")){
            int r = QStringView{name}.sliced(4, 1).toInt();
            int c = QStringView{name}.sliced(5, 1).toInt();
            // Here, the 4th argument is a lambda , a callable object that Qt can store and invoke later.
            // [this, r, c]{ ... } → creates a lambda function object
            // It captures this, r, and c by value, Youre passing the lambda itself to connect() (not running it immediately)
            connect(btn, &QPushButton::released,
                    this, [this, r, c]{ emit cellClicked(r, c);});
        }
    }
    connect(ui->RestartButton, &QPushButton::released,
            this, [this]{ emit restartClicked();});

}

BoardWidget::~BoardWidget()
{
    delete ui;
}

void BoardWidget::updateBoard(const BoardState& boardState)
{
    for(int row = 0; row < boardState.grid.size(); ++row){
        for(int col = 0; col < boardState.grid[row].size(); ++col){
            QString name = QString("Cell%1%2").arg(row).arg(col);
            QString cellValue = cellToString(boardState.grid[row][col]);
            QPushButton *btn = findChild<QPushButton*>(name);
            const auto& moves  = (boardState.whoseTurn == PlayerX) ? boardState.xMoves : boardState.oMoves;
            const QPoint& underlinedCell = moves[2];
            if (btn){
                btn->setText(cellValue);
                if (row == underlinedCell.x() && col == underlinedCell.y()){
                    QFont f = btn->font();
                    f.setUnderline(true);
                    btn->setFont(f);
                }
                else{
                    QFont f = btn->font();
                    f.setUnderline(false);
                    btn->setFont(f);
                }

            }
        }
    }

    // if(boardState.whoseTurn == Turn::PlayerX){
    //     ui->MessageBox->setText("Turn player X");
    // }
    // else{
    //     ui->MessageBox->setText("Turn player Y");
    // }
}

void BoardWidget::updateMessage(const QString &msg, bool highlight)
{
    ui->MessageBox->setText(msg);
    if(highlight) ui->MessageBox->setStyleSheet("background-color: red;");
    else ui->MessageBox->setStyleSheet("background-color: none;");
}
