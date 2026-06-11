#include <iostream>
#include <cstring>

using namespace std;

class Car 
{
protected:
    char* brand;
    int cylinders;
    int power;

public:
    Car(const char* b, int cyl, int p) 
    {
        brand = new char[strlen(b) + 1];
        strcpy(brand, b);
        cylinders = cyl;
        power = p;
        cout << "-> Виклик конструктора Car (" << brand << ")" << endl;
    }

    ~Car() 
    {
        cout << "-> Виклик деструктора Car для " << (brand ? brand : "empty") << endl;
        delete[] brand;
    }

    void show() const 
    {
        cout << "Марка: " << brand << ", Циліндри: " << cylinders 
             << ", Потужність: " << power << " к.с.";
    }
};

class Truck : public Car 
{
private:
    double load_capacity;

public:
    Truck() : Car("Невідомо", 4, 100), load_capacity(0.0) 
    {
        cout << "-> Виклик конструктора Truck за замовчуванням" << endl;
    }

    Truck(const char* b, int cyl, int p, double load) : Car(b, cyl, p), load_capacity(load) 
    {
        cout << "-> Виклик конструктора Truck з параметрами" << endl;
    }

    ~Truck() 
    {
        cout << "-> Виклик деструктора Truck" << endl;
    }

    void setBrand(const char* new_brand) 
    {
        delete[] brand;
        brand = new char[strlen(new_brand) + 1];
        strcpy(brand, new_brand);
    }

    void setLoadCapacity(double new_load) 
    {
        load_capacity = new_load;
    }

    void show() const 
    {
        Car::show();
        cout << ", Вантажопідйомність: " << load_capacity << " т" << endl;
    }
};

int main() 
{
    cout << "=== Створення першого об'єкта (за замовчуванням) ===" << endl;
    Truck truck1;
    cout << "Дані truck1: ";
    truck1.show();
    cout << endl;

    cout << "=== Створення другого об'єкта (з параметрами) ===" << endl;
    Truck truck2("MAN", 6, 400, 15.5);
    cout << "Дані truck2: ";
    truck2.show();
    cout << endl;

    cout << "=== Демонстрація функцій перепризначення ===" << endl;
    cout << "Змінюємо марку MAN на Volvo, а вантажність на 20.0 т..." << endl;
    truck2.setBrand("Volvo");
    truck2.setLoadCapacity(20.0);
    
    cout << "Оновлені дані truck2: ";
    truck2.show();
    cout << endl;

    cout << "=== Завершення роботи програми (руйнування об'єктів) ===" << endl;
    return 0;
}