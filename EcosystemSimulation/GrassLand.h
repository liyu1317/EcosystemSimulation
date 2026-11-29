#pragma once

#include <string>
#include <vector>

#include "Animal.h"

// 草原类：统一管理狼、羊、草对象，支持多态和 vector 容器
class GrassLand
{
private:
    std::vector<Animal*> animalVec;

public:
    GrassLand(int wolfCount, int sheepCount, int plantCount);
    ~GrassLand();

    GrassLand(const GrassLand&) = delete;
    GrassLand& operator=(const GrassLand&) = delete;

    void addAnimal(Animal* animal);
    void delAnimal(Animal* animal);

    void animalReproduce();
    void sheepEatGrass();
    void allAnimalMove();
    void hpDecay();
    void clearDeadAnimal();
    void runOneTurn();

    void showAllInfo() const;
    void showStatistics() const;
    void saveLandToFile(const std::string& filename) const;
    void loadLandFromFile(const std::string& filename);
};
