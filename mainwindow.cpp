#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <qgridlayout.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    auto board = new BoardWidget(this);
    auto logic = new GameLogic(this);
    setCentralWidget(board);

    connect(board, &BoardWidget::cellClicked,
            logic, &GameLogic::processCellClick);

    connect(board, &BoardWidget::restartClicked,
            logic, &GameLogic::restartGame);

    connect(logic, &GameLogic::stateUpdated,
            board, &BoardWidget::updateBoard);
    connect(logic, &GameLogic::messageChanged,
            board, &BoardWidget::updateMessage);

}

MainWindow::~MainWindow()
{
    delete ui;
}
