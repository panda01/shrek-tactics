#ifndef WORLD_H
#define WORLD_H

class World {
    private:
        int** grid;
        int size;
        
    public:
        World(int dimension = 15);
        ~World();
        void render();
        void tick();
};

#endif // WORLD_H

