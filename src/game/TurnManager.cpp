#include "TurnManager.h"

TurnManager::TurnManager()
    : m_currentPlayer(0)
{
}

int TurnManager::getCurrentPlayer() const
{
    return m_currentPlayer;
}

bool TurnManager::canMove(const Unit &unit) const
{
    return unit.getOwner() == m_currentPlayer && !unit.hasMoved();
}

void TurnManager::endTurn(std::vector<Colony> &colonies)
{
    m_currentPlayer = (m_currentPlayer + 1) % static_cast<int>(colonies.size());
    for (Colony &colony : colonies)
        colony.resetUnitsTurn();
}

void TurnManager::reset()
{
    m_currentPlayer = 0;
}
