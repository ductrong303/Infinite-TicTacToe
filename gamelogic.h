#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <QObject>
#include <QPoint>
#include <array>
enum Cell{
    Empty=0,//value-initialization
    X,
    O
};

inline QString cellToString(Cell c) {
    switch (c) {
    case Empty: return " ";
    case X:     return "X";
    case O:     return "O";
    }
    return "?";
}

enum Turn{
    PlayerX = 0,
    PlayerO = 1
};

constexpr int BOARD_SIZE = 3;
constexpr int MAX_PIECES = 3;

struct BoardState{
    std::array<std::array<Cell, BOARD_SIZE>, BOARD_SIZE> grid = std::array<std::array<Cell, BOARD_SIZE>, BOARD_SIZE>(); //“Initialize the underlying integral value to 0, then convert it to the enum type.”
    // std::array<Cell, BOARD_SIZE*BOARD_SIZE> grid = std::array<Cell, 9>();
    std::array<QPoint,MAX_PIECES> xMoves{QPoint(-1,-1), QPoint(-1,-1), QPoint(-1,-1)}; //array for no heap usage, only stack
    std::array<QPoint,MAX_PIECES> oMoves{QPoint(-1,-1), QPoint(-1,-1), QPoint(-1,-1)};
    int turnCounter = 0;
    Turn whoseTurn = PlayerX;
    bool inputEnabled = false;
};

class GameLogic : public QObject
{
    Q_OBJECT
public:
    explicit GameLogic(QObject *parent = nullptr);

private:
    BoardState m_board;

public slots:
    void processCellClick(int r, int c); //(checks rules, updates BoardState)
    void restartGame();

signals:
    void stateUpdated(const BoardState& s);
    void messageChanged(const QString& msg, bool highlight=false);

private:
    void startTurn();
    void shiftMoveLog();
    bool cellAvailable(QPoint pt) const; //check if such field valid
    bool cellExists(QPoint pt) const; //check if such cell exists
    void placeMark(int r, int c);
    void toggleTurn();
    bool checkWin() const;


};

#endif // GAMELOGIC_H
