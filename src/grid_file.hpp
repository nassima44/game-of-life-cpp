
#pragma once

#include <string>
#include "grid.hpp"

class GridFile
{
public:
    virtual ~GridFile() = default;

    virtual bool Load(
        const std::string& filename,
        Grid& grid
    ) const = 0;
};
