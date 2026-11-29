#include "Animal.h"

#include <algorithm>
#include <cstdlib>

Animal::Animal(std::string g, int a, int h, int px, int py)
    : gender(std::move(g)), age(a), hp(h), x(px), y(py), alive(true)
{
}

Animal::~Animal() = default;

bool Animal::isAlive() const
{
    return alive;
}

void Animal::setHp(int h)
{
    hp = h;
    if (hp <= 0)
    {
        alive = false;
    }
}

void Animal::addAge()
{
    ++age;
}

int Animal::getX() const
{
    return x;
}

int Animal::getY() const
{
    return y;
}

void Animal::setPos(int nx, int ny)
{
    x = nx;
    y = ny;
}

void Animal::move()
{
    if (!alive)
    {
        return;
    }

    x = std::clamp(x + std::rand() % 3 - 1, 0, 9);
    y = std::clamp(y + std::rand() % 3 - 1, 0, 9);
}

void Animal::saveToFile(std::ofstream& out) const
{
    out << gender << " " << age << " " << hp << " "
        << x << " " << y << " " << alive << " ";
}

void Animal::loadFromFile(std::ifstream& in)
{
    in >> gender >> age >> hp >> x >> y >> alive;
}
