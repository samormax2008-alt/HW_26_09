#include "Reservoir.h"
#include <iostream>
#include <cstring>

using namespace std;

Reservoir::Reservoir()
    : type(Pool), width(0), length(0), maxDepth(0)
{
    name = new char[8];
    strcpy_s(name, 8, "Unknown");
}

Reservoir::Reservoir(const char* name,
    ReservoirType type,
    double width,
    double length,
    double maxDepth)
    : type(type), width(width), length(length), maxDepth(maxDepth)
{
    this->name = new char[strlen(name) + 1];
    strcpy_s(this->name, strlen(name) + 1, name);
}

Reservoir::Reservoir(const Reservoir& other)
    : type(other.type),
    width(other.width),
    length(other.length),
    maxDepth(other.maxDepth)
{
    name = new char[strlen(other.name) + 1];
    strcpy_s(name, strlen(other.name) + 1, other.name);
}

Reservoir::~Reservoir()
{
    delete[] name;
}

Reservoir& Reservoir::operator=(const Reservoir& other)
{
    if (this != &other)
    {
        char* newName = new char[strlen(other.name) + 1];
        strcpy_s(newName, strlen(other.name) + 1, other.name);

        delete[] name;
        name = newName;

        type = other.type;
        width = other.width;
        length = other.length;
        maxDepth = other.maxDepth;
    }

    return *this;
}

const char* Reservoir::getName() const
{
    return name;
}

ReservoirType Reservoir::getType() const
{
    return type;
}

double Reservoir::getWidth() const
{
    return width;
}

double Reservoir::getLength() const
{
    return length;
}

double Reservoir::getMaxDepth() const
{
    return maxDepth;
}

void Reservoir::setName(const char* name)
{
    char* newName = new char[strlen(name) + 1];
    strcpy_s(newName, strlen(name) + 1, name);

    delete[] this->name;
    this->name = newName;
}

void Reservoir::setDimensions(double width,
    double length,
    double maxDepth)
{
    if (width > 0 && length > 0 && maxDepth > 0)
    {
        this->width = width;
        this->length = length;
        this->maxDepth = maxDepth;
    }
}

double Reservoir::calculateVolume() const
{
    return width * length * maxDepth;
}

double Reservoir::calculateArea() const
{
    return width * length;
}

bool Reservoir::isSameType(const Reservoir& other) const
{
    return type == other.type;
}

// 1 - перший водойм більше
// -1 - другий водойм більше
// 0 - площі однакові
int Reservoir::compareArea(const Reservoir& other) const
{
    if (!isSameType(other))
    {
        return 2;
    }

    if (calculateArea() > other.calculateArea())
    {
        return 1;
    }
    else if (calculateArea() < other.calculateArea())
    {
        return -1;
    }

    return 0;
}

void Reservoir::print() const
{
    cout << "Name: " << name << endl;

    cout << "Type: ";

    switch (type)
    {
    case Sea:
        cout << "Sea";
        break;

    case Lake:
        cout << "Lake";
        break;

    case Pond:
        cout << "Pond";
        break;

    case Pool:
        cout << "Pool";
        break;
    }

    cout << endl;
    cout << "Width: " << width << endl;
    cout << "Length: " << length << endl;
    cout << "Maximum depth: " << maxDepth << endl;
    cout << "Area: " << calculateArea() << endl;
    cout << "Volume: " << calculateVolume() << endl;
}
