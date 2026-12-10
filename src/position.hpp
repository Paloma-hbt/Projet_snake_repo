#pragma once

struct Position
{
    int x;
    int y;
};

inline bool operator==(Position const& a, Position const& b)
{
    return a.x == b.x && a.y == b.y ;
}
