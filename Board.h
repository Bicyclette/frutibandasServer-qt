#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <iostream>
#include <vector>
#include <QString>
#include <QJsonArray>

namespace DebugTextColor{
inline constexpr const char * RED("\033[31m");
inline constexpr const char * ORANGE = "\033[38;2;255;140;0m";
inline constexpr const char * YELLOW("\033[33m");
inline constexpr const char * GREEN("\033[32m");
inline constexpr const char * BLACK("\033[30m");
inline constexpr const char * WHITE("\033[37m");
inline constexpr const char * RESET("\033[0m");
}

class Cell;

/**
 * @class Pawn
 * @brief A pawn standing on a board's cell.
 */
class Pawn {
public:
    enum class Fruit {
        BANANA,
        ORANGE
    };

    enum class State {
        ALIVE,
        DEAD,
        PETRIFIED
    };

public:
    Pawn();
    Pawn(Pawn::Fruit fruit, Pawn::State state);
    void setFruit(Pawn::Fruit fruit);
    void setCell(Cell* cell);

public:
    Pawn::Fruit m_fruit;
    Pawn::State m_state;
    Cell * m_cell;
};

/**
 * @class Cell
 * @brief A single cell of the board.
 */

class Cell {
public:
    Cell();
    Cell(int posX, int posY);
    void setPawn(Pawn* pawn);
public:
    int m_posX;
    int m_posY;
    Pawn * m_pawn;
};

/**
 * @class Board
 * @brief An 8*8 board containing 64 cells.
 */
class Board {
public:
    Board();
    void init();
    QJsonArray toJson() const;
friend std::ostream& operator<<(std::ostream& out, const Board & board);

private:
    std::array<Cell, 64> m_cells;
    std::array<Pawn, 32> m_bananas;
    std::array<Pawn, 32> m_oranges;
};

#endif // BOARD_H
