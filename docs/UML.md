# Diagrammes UML du Jeu de la vie

## 1. Diagramme de classes

```mermaid
classDiagram

class CellState {
    <<abstract>>
    +isAlive() bool
}

class AliveState {
    +isAlive() bool
}

class DeadState {
    +isAlive() bool
}

class Cell {
    -state CellState
    -obstacle bool
    +isAlive() bool
    +setAlive(bool)
    +isObstacle() bool
    +setObstacle(bool)
}

class Grid {
    -rows size_t
    -cols size_t
    -toroidal bool
    +countAliveNeighbors() int
    +setToroidal(bool)
    +clear()
}

class Game {
    -grid Grid
    -rule IRule
    +nextGeneration(bool) bool
}

class IRule {
    <<interface>>
    +computeNextState() bool
}

class LifeRule {
    +computeNextState() bool
}

CellState <|-- AliveState
CellState <|-- DeadState
Cell --> CellState
Grid --> Cell
Game --> Grid
Game --> IRule
IRule <|.. LifeRule