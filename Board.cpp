#include "Board.h"
#include <vector>
#include <numeric>
#include <random>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

Pawn::Pawn() :
    m_fruit(Pawn::Fruit::BANANA),
    m_state(Pawn::State::ALIVE),
    m_cell(nullptr)
{}

Pawn::Pawn(Pawn::Fruit fruit, Pawn::State state) :
    m_fruit(fruit),
    m_state(state),
    m_cell(nullptr)
{}

void Pawn::setFruit(Pawn::Fruit fruit) {
    m_fruit = fruit;
}

void Pawn::setCell(Cell* cell) {
    m_cell = cell;
}

Cell::Cell() :
    m_posX(-1),
    m_posY(-1),
    m_pawn(nullptr)
{}

Cell::Cell(int posX, int posY) :
    m_posX(posX),
    m_posY(posY),
    m_pawn(nullptr)
{}

void Cell::setPawn(Pawn* pawn) {
    m_pawn = pawn;
}

Board::Board() {
    init();
}

void Board::init() {
    std::vector<int> indices(64);
    std::iota(indices.begin(), indices.end(), 0);

    std::random_device rd;
    std::mt19937 rng(rd());
    for(int i{0}; i < 64; ++i) {
        std::uniform_int_distribution<int> distribution(0, 63-i);
        int rndNumber = distribution(rng);
        int index = indices[rndNumber];
        indices[rndNumber] = indices.back();
        indices.pop_back();

        m_cells[index].m_posX = index % 8;
        m_cells[index].m_posY = index / 8;
        if(i < 32) {
            m_cells[index].setPawn(&m_bananas[i]);
            m_bananas[i].setCell(&m_cells[index]);
        } else {
            m_cells[index].setPawn(&m_oranges[i - 32]);
            m_oranges[i - 32].setCell(&m_cells[index]);
            m_oranges[i - 32].setFruit(Pawn::Fruit::ORANGE);
        }
    }
}

QJsonArray Board::toJson() const {
    QJsonArray boardJson;
    for(const Cell & cell : m_cells) {
        int x = cell.m_posX;
        int y = cell.m_posY;
        Pawn::Fruit fruit = cell.m_pawn->m_fruit;
        QJsonObject cellJson;
        cellJson["x"] = x;
        cellJson["y"] = y;
        cellJson["fruit"] = fruit == Pawn::Fruit::BANANA ? "b" : "o";
        boardJson.append(cellJson);
    }
    return boardJson;
}

std::ostream& operator<<(std::ostream& out, const Board & board) {
    out << "==================\n";
    for(int r{0}; r < 8; ++r) {
        out << '|';
        for(int c{0}; c < 8; ++c) {
            const int index{r*8+c};
            const Cell & cell {board.m_cells[index]};
            if(cell.m_pawn != nullptr) {
                if(cell.m_pawn->m_fruit == Pawn::Fruit::BANANA) {
                    out << DebugTextColor::YELLOW;
                    out << "B ";
                    out << DebugTextColor::RESET;
                } else {
                    out << DebugTextColor::ORANGE;
                    out << "O ";
                    out << DebugTextColor::RESET;
                }
            } else {
                out << DebugTextColor::GREEN;
                out << "X ";
                out << DebugTextColor::RESET;
            }
        }
        out << "|\n";
    }
    out << "==================\n";
    return out;
}
