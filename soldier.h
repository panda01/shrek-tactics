#ifndef SOLDIER_H
#define SOLDIER_H

#include "tangible.h"

class Soldier : public Tangible {
    protected:
        int attack_power;
    public:
        Soldier();
        virtual ~Soldier();

        // Getters
        int get_attack_power() const;
        
        // Override to provide soldier-specific menu options
        virtual std::vector<std::string> get_menu_options() const override;
};

#endif // SOLDIER_H

