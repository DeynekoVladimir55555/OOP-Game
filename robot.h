#include <cstddef>
using namespace std;

class Robot{
    size_t hp, max_hp;
    size_t energy, max_energy;
    size_t attack;
    size_t exp, level_up_exp, level;

    void level_up();

public:
    Robot():hp(0),max_hp(0),energy(0),max_energy(0),
    attack(0),exp(0),level_up_exp(0),level(1){}

    Robot(size_t hp, size_t max_hp, size_t energy,
        size_t max_energy, size_t attack, size_t exp,
        size_t level_up_exp, size_t level)
    :hp(hp),max_hp(max_hp),energy(energy),max_energy(max_energy),
    attack(attack),exp(exp),level_up_exp(level_up_exp),level(level){}
    
    
};