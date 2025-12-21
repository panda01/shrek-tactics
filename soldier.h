#ifndef SOLDIER_H
#define SOLDIER_H

#include "tangible.h"

class Soldier : public Tangible {
    public:
        Soldier();
        virtual ~Soldier();
        
        // Override to provide soldier-specific menu options
        virtual std::vector<std::string> get_menu_options() const override;
};

#endif // SOLDIER_H

