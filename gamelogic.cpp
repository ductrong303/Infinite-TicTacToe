#include "gamelogic.h"

GameLogic::GameLogic(QObject *parent)
    : QObject{parent}
{
    // restartGame();
    m_board.inputEnabled = true;
    // connect signal and slot
}

void GameLogic::restartGame()
{
    m_board.grid = std::array<std::array<Cell, BOARD_SIZE>, BOARD_SIZE>();
    //still fixed as three by three, must improve
    m_board.xMoves = {QPoint(-1,-1), QPoint(-1,-1), QPoint(-1,-1)}; //array for no heap usage, only stack
    m_board.oMoves = {QPoint(-1,-1), QPoint(-1,-1), QPoint(-1,-1)};
    m_board.turnCounter = 0;
    m_board.whoseTurn = PlayerX;
    m_board.inputEnabled = true;
    emit messageChanged("New game, player X starts");
    emit stateUpdated(m_board);
}

void GameLogic::startTurn()
{
    emit stateUpdated(m_board);
}

// void GameLogic::shiftMoveLog()
// {
//     auto& moves  = (m_board.whoseTurn == PlayerX) ? m_board.xMoves : m_board.oMoves;
//     const int& r =  moves[moves.size()-1].rx();
//     const int& c =  moves[moves.size()-1].ry();
//     if(cellExists(r,c)) m_board.grid[r][c] = Cell::Empty;

//     for(int i = moves.size()-1; i >0; i--){
//         moves[i] = moves[i-1];
//     }
//     moves[0]= QPoint{-1,-1};
// }

void GameLogic::processCellClick(int r, int c)
{
    if(m_board.inputEnabled){
        if(!cellAvailable(QPoint{r,c})){
            emit messageChanged("Uh oh, cell taken!");
            return;
        }
        placeMark(r,c);

        emit stateUpdated(m_board);
        if(checkWin()){
            QString playerName = (m_board.whoseTurn == PlayerX) ? "Player X" : "Player O";
            QString msg = QString("%1 wins, press restart!").arg(playerName);
            emit messageChanged(msg, true);
            m_board.inputEnabled = false;
            return;
        }

        m_board.turnCounter++;
        toggleTurn();
        startTurn();
    }
}

void GameLogic::placeMark(int r, int c)
{
    if(m_board.whoseTurn == Turn::PlayerX){
        m_board.grid[r][c] = Cell::X;
    }
    else{
        m_board.grid[r][c] = Cell::O;
    }

    auto& moves  = (m_board.whoseTurn == PlayerX) ? m_board.xMoves : m_board.oMoves;
    const int& row =  moves[moves.size()-1].rx();
    const int& col =  moves[moves.size()-1].ry();
    const QPoint& oldest_pt = moves[moves.size()-1];
    if(cellExists(oldest_pt)) m_board.grid[oldest_pt.x()][oldest_pt.y()] = Cell::Empty;

    for(int i = moves.size()-1; i >0; i--){
        moves[i] = moves[i-1];
    }
    moves[0]= QPoint{r,c};
}

void GameLogic::toggleTurn()
{
    if(m_board.whoseTurn == Turn::PlayerX){
        m_board.whoseTurn = Turn::PlayerO;
        emit messageChanged("Player O's turn");
    }
    else{
        m_board.whoseTurn = Turn::PlayerX;
        emit messageChanged("Player X's turn");
    }
}

bool GameLogic::checkWin() const
{
    const auto& moves  = (m_board.whoseTurn == PlayerX) ? m_board.xMoves : m_board.oMoves;
    const QPoint& a = moves[0];
    const QPoint& b = moves[1];
    const QPoint& c = moves[2];

    if (a.x() < 0 || a.y() < 0 ||
        b.x() < 0 || b.y() < 0 ||
        c.x() < 0 || c.y() < 0)
        return false;

    // same row
    if (a.x() == b.x() && b.x() == c.x())
        return true;

    // same column
    if (a.y() == b.y() && b.y() == c.y())
        return true;

    // main diagonal
    if ((a.x() == a.y()) && (b.x() == b.y()) && (c.x() == c.y()))
        return true;

    // anti-diagonal
    const int maxIdx = BOARD_SIZE - 1; // 2 for 3x3 board
    if ((a.x() + a.y() == maxIdx) &&
        (b.x() + b.y() == maxIdx) &&
        (c.x() + c.y() == maxIdx))
        return true;
    return false;
}


bool GameLogic::cellExists(QPoint pt) const
{
    if(pt.x()<0 || pt.x() >= BOARD_SIZE){
        return false;
    }
    else if(pt.y()<0 || pt.y() >= BOARD_SIZE){
        return false;
    }
    return true;
}


bool GameLogic::cellAvailable(QPoint pt) const
{
    if(!cellExists(pt)) return false;
    if(m_board.grid[pt.x()][pt.y()] == Cell::Empty) return true;
    return false;
}

