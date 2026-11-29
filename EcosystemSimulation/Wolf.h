#pragma once

#include "Animal.h"

class Sheep;

// 狼类：公有继承 Animal
class Wolf : public Animal
{
public:
    Wolf(std::string g, int a, int h, int px, int py);

    // Wolf 依赖 Sheep，头文件中使用前置声明，源文件中再包含 Sheep.h
    void hunt(Sheep& sheep);

    void showInfo() const override;
    bool canBear() const override;
    void saveToFile(std::ofstream& out) const override;
};
