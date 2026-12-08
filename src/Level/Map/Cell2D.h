#ifndef CELL2D_H
#define CELL2D_H
#include <vector>
#include <nlohmann/json_fwd.hpp>
#include "../../Randomizer.h"
#include "../../../Constants.h"

namespace Game{
    class Robot;
    class IEffect;
    inline static const VisibleStatus BASE_VISIBLE_STATUS = VISIBLE;

    class Cell2D{
        Randomizer* rand;
        Position2D pos;
        Robot* unit;
        CellStatus status;
        Cell2D* up_cell;
        Cell2D* right_cell;
        Cell2D* down_cell;
        Cell2D* left_cell;
        size_t passability;
        VisibleStatus visibility;
        std::vector<IEffect*> effects;


    public:
        Cell2D();
        void init(int x, int y);
        ~Cell2D();

        CellStatus get_status();
        Robot* get_unit();
        size_t get_passability();
        VisibleStatus get_visibility() const;
        Position2D get_position() const;
        ActionDirection get_direction(Cell2D* cell);
        Cell2D* get_sibling(ActionDirection direction);

        void set_siblings(Cell2D* up, Cell2D* right, Cell2D* down, Cell2D* left);
        void set_status(CellStatus new_stat);
        void set_unit(Robot* unit);
        void set_visibility(VisibleStatus status);
        void add_effect(IEffect* effect);
        void set_passability(int value);

        nlohmann::json serialize() const;
        void deserialize(const nlohmann::json& j);
    };
}
#endif