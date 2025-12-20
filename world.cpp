
/*
* world.cpp
*
* This file contains the implementation of the world class.
*
* The world class is responsible for creating and managing the world.
*
*/

class World {
    private:
        int** world;
    public:
        World();
        ~World();
        void update();
        void render();
};

World::World() {
    world = new int*[100];
    for (int i = 0; i < 100; i++) {
        world[i] = new int[100];
    }
}

World::~World() {
    for (int i = 0; i < 100; i++) {
        delete[] world[i];
    }
    delete[] world;
}