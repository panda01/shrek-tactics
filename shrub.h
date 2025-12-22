#ifndef SHRUB_H
#define SHRUB_H

#include "tangible.h"

class Shrub : public Tangible {
    public:
        Shrub();
        virtual ~Shrub();
        
        // Override to provide shrub-specific menu options (none for shrub)
        virtual std::vector<std::string> get_menu_options() const override;
};

#endif // SHRUB_H

