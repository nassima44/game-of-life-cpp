
#pragma once

class Cell
{
public:
    Cell(bool alive = false)
        : alive(alive)
    {}

    bool IsAlive() const
    {
        return alive;
    }

    void SetAlive(bool state)
    {
        alive = state;
    }

    void Toggle()
    {
        alive = !alive;
    }

private:
    bool alive;
};
