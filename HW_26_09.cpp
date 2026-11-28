
#include <iostream>
#include <fstream>
#include "Reservoir.h"

using namespace std;

class ReservoirArray
{
private:
    Reservoir* reservoirs;
    int size;

public:
    ReservoirArray()
    {
        size = 0;
        reservoirs = nullptr;
    }

    ~ReservoirArray()
    {
        delete[] reservoirs;
    }

    void addReservoir(const Reservoir& reservoir)
    {
        Reservoir* newArray = new Reservoir[size + 1];

        for (int i = 0; i < size; i++)
        {
            newArray[i] = reservoirs[i];
        }

        newArray[size] = reservoir;

        delete[] reservoirs;

        reservoirs = newArray;
        size++;
    }

    void removeReservoir(int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Invalid index!" << endl;
            return;
        }

        Reservoir* newArray = nullptr;

        if (size > 1)
        {
            newArray = new Reservoir[size - 1];

            int j = 0;

            for (int i = 0; i < size; i++)
            {
                if (i != index)
                {
                    newArray[j] = reservoirs[i];
                    j++;
                }
            }
        }

        delete[] reservoirs;

        reservoirs = newArray;
        size--;
    }

    void print() const
    {
        if (size == 0)
        {
            cout << "The array is empty!" << endl;
            return;
        }

        for (int i = 0; i < size; i++)
        {
            cout << "\nReservoir #" << i + 1 << endl;
            reservoirs[i].print();
        }
    }

    void saveToTextFile() const
    {
        ofstream file("reservoirs.txt");

        if (!file.is_open())
        {
            cout << "Error opening text file!" << endl;
            return;
        }

        for (int i = 0; i < size; i++)
        {
            file << "Reservoir #" << i + 1 << endl;
            file << "Name: " << reservoirs[i].getName() << endl;
            file << "Type: " << reservoirs[i].getType() << endl;
            file << "Width: " << reservoirs[i].getWidth() << endl;
            file << "Length: " << reservoirs[i].getLength() << endl;
            file << "Maximum depth: "
                << reservoirs[i].getMaxDepth() << endl;
            file << "Area: "
                << reservoirs[i].calculateArea() << endl;
            file << "Volume: "
                << reservoirs[i].calculateVolume() << endl;

            file << "------------------------" << endl;
        }

        file.close();

        cout << "Text file saved successfully!" << endl;
    }

    void saveToBinaryFile() const
    {
        ofstream file("reservoirs.bin", ios::binary);

        if (!file.is_open())
        {
            cout << "Error opening binary file!" << endl;
            return;
        }

        file.write((char*)&size, sizeof(size));

        for (int i = 0; i < size; i++)
        {
            int nameLength =
                strlen(reservoirs[i].getName()) + 1;

            file.write((char*)&nameLength, sizeof(nameLength));

            file.write(reservoirs[i].getName(), nameLength);

            ReservoirType type = reservoirs[i].getType();

            file.write((char*)&type, sizeof(type));

            double width = reservoirs[i].getWidth();
            double length = reservoirs[i].getLength();
            double depth = reservoirs[i].getMaxDepth();

            file.write((char*)&width, sizeof(width));
            file.write((char*)&length, sizeof(length));
            file.write((char*)&depth, sizeof(depth));
        }

        file.close();

        cout << "Binary file saved successfully!" << endl;
    }

    int getSize() const
    {
        return size;
    }

    const Reservoir* getReservoir(int index) const
    {
        if (index >= 0 && index < size)
        {
            return &reservoirs[index];
        }

        return nullptr;
    }
};

int main()
{
    ReservoirArray array;

    int choice;

    do
    {
        cout << "\n===== RESERVOIR MANAGEMENT =====" << endl;
        cout << "1. Add reservoir" << endl;
        cout << "2. Remove reservoir" << endl;
        cout << "3. Show all reservoirs" << endl;
        cout << "4. Compare two reservoirs" << endl;
        cout << "5. Save to text file" << endl;
        cout << "6. Save to binary file" << endl;
        cout << "0. Exit" << endl;

        cout << "Choose: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            char name[100];
            int type;
            double width, length, depth;

            cout << "Enter name: ";
            cin >> ws;
            cin.getline(name, 100);

            cout << "Choose type:" << endl;
            cout << "0 - Sea" << endl;
            cout << "1 - Lake" << endl;
            cout << "2 - Pond" << endl;
            cout << "3 - Pool" << endl;

            cin >> type;

            if (type < 0 || type > 3)
            {
                cout << "Invalid type!" << endl;
                break;
            }

            cout << "Enter width: ";
            cin >> width;

            cout << "Enter length: ";
            cin >> length;

            cout << "Enter maximum depth: ";
            cin >> depth;

            if (width <= 0 || length <= 0 || depth <= 0)
            {
                cout << "Dimensions must be positive!" << endl;
                break;
            }

            Reservoir reservoir(
                name,
                static_cast<ReservoirType>(type),
                width,
                length,
                depth
            );

            array.addReservoir(reservoir);

            cout << "Reservoir added!" << endl;
            break;
        }

        case 2:
        {
            int index;

            cout << "Enter reservoir number to remove: ";
            cin >> index;

            array.removeReservoir(index - 1);
            break;
        }

        case 3:
        {
            array.print();
            break;
        }

        case 4:
        {
            int first, second;

            cout << "Enter first reservoir number: ";
            cin >> first;

            cout << "Enter second reservoir number: ";
            cin >> second;

            const Reservoir* r1 =
                array.getReservoir(first - 1);

            const Reservoir* r2 =
                array.getReservoir(second - 1);

            if (r1 == nullptr || r2 == nullptr)
            {
                cout << "Invalid reservoir number!" << endl;
                break;
            }

            if (!r1->isSameType(*r2))
            {
                cout << "Reservoirs have different types!" << endl;
                break;
            }

            int result = r1->compareArea(*r2);

            if (result == 1)
            {
                cout << r1->getName()
                    << " has a larger water surface area." << endl;
            }
            else if (result == -1)
            {
                cout << r2->getName()
                    << " has a larger water surface area." << endl;
            }
            else
            {
                cout << "Both reservoirs have equal areas." << endl;
            }

            break;
        }

        case 5:
            array.saveToTextFile();
            break;

        case 6:
            array.saveToBinaryFile();
            break;

        case 0:
            cout << "Program finished." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}
