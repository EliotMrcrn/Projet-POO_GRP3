#ifndef CELL_STATE_HPP
#define CELL_STATE_HPP

class CellState {
public:
    virtual ~CellState() = default;

    virtual bool isAlive() const noexcept = 0;
};

class AliveState final : public CellState {
public:
    bool isAlive() const noexcept override;
};

class DeadState final : public CellState {
public:
    bool isAlive() const noexcept override;
};

#endif