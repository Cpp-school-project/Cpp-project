#ifndef TURNMANAGER_H
#define TURNMANAGER_H

#include <vector>

#include "colony/Colony.h"
#include "units/Unit.h"

class TurnManager
{
public:
    TurnManager();

    int getCurrentPlayer() const;
    bool canMove(const Unit &unit) const;
    void endTurn(std::vector<Colony> &colonies);
    void reset();

private:
    int m_currentPlayer;
};

#endif
