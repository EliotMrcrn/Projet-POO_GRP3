#ifndef CELL_STATE_HPP
#define CELL_STATE_HPP

#include <memory>

class CellState {
public:
    virtual ~CellState() = default;

    virtual bool isAlive() const noexcept = 0;
};

class AliveState final : public CellState {
public:
    bool isAlive() const noexcept override {
        return true;
    }

    static std::shared_ptr<const CellState> instance();
};

class DeadState final : public CellState {
public:
    bool isAlive() const noexcept override {
        return false;
    }

    static std::shared_ptr<const CellState> instance();
};

#endif