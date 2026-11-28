#pragma once

enum ReservoirType
{
    Sea,
    Lake,
    Pond,
    Pool
};

class Reservoir
{
private:
    char* name;
    ReservoirType type;
    double width;
    double length;
    double maxDepth;

public:
    Reservoir();
    explicit Reservoir(const char* name,
        ReservoirType type,
        double width,
        double length,
        double maxDepth);

    Reservoir(const Reservoir& other);

    ~Reservoir();

    Reservoir& operator=(const Reservoir& other);

    const char* getName() const;
    ReservoirType getType() const;
    double getWidth() const;
    double getLength() const;
    double getMaxDepth() const;

    void setName(const char* name);
    void setDimensions(double width,
        double length,
        double maxDepth);

    double calculateVolume() const;
    double calculateArea() const;
    bool isSameType(const Reservoir& other) const;
    int compareArea(const Reservoir& other) const;

    void print() const;
};
