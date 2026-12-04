
#pragma once

#include "grid_file.hpp"

class TextGridFile : public GridFile
{
public:
    bool Load(
        const std::string& filename,
        Grid& grid
    ) const override;
};
