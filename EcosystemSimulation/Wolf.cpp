#include "Wolf.h"

#include <cstdlib>
#include <iostream>

#include "Sheep.h"

Wolf::Wolf(std::string g, int a, int h, int px, int py)
    : Animal(std::move(g), a, h, px, py)
{
}

void Wolf::hunt(Sheep& sheep)
{
    if (!this->alive)
    {
        std::cout << "狼已死亡，无法捕食\n";
        return;
    }

    if (!sheep.isAlive())
    {
        std::cout << "目标羊已经死亡\n";
        return;
    }

    const int dx = std::abs(this->x - sheep.getX());
    const int dy = std::abs(this->y - sheep.getY());

    if (dx <= 1 && dy <= 1)
    {
        sheep.setHp(0);
        this->hp += 25;
        std::cout << "狼捕食成功，羊死亡，狼血量+25\n";
    }
    else
    {
        std::cout << "抓捕失败";
        sheep.escape();
    }
}

void Wolf::showInfo() const
{
    std::cout << "【狼】性别:" << gender << " 年龄:" << age
              << " 血量:" << hp << " 位置(" << x << "," << y << ") "
              << (alive ? "存活" : "死亡") << '\n';
}

bool Wolf::canBear() const
{
    return alive && age >= 2 && age <= 6;
}

void Wolf::saveToFile(std::ofstream& out) const
{
    out << 1 << " ";
    Animal::saveToFile(out);
    out << '\n';
}
