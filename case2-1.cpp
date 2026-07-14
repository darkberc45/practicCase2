// case2-1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <clocale>
using namespace std;

// Базовый класс
class Animal {
protected:
    string name;
public:
    Animal(string n) : name(n) {
        cout << "Создано животное: " << name << endl;
    }

    virtual ~Animal() {
        cout << "Уничтожено животное: " << name << endl;
    }

    virtual void makeSound() const {
        cout << name << " издаёт звук" << endl;
    }

    virtual void move() const {
        cout << name << " двигается" << endl;
    }

    void info() const {
        cout << "Животное: " << name << endl;
    }
};

// Производный класс 1
class Dog : public Animal {
private:
    string breed;
public:
    Dog(string n, string b) : Animal(n), breed(b) {
        cout << "   Создана собака породы " << breed << endl;
    }

    ~Dog() {
        cout << "   Уничтожена собака: " << name << endl;
    }

    void makeSound() const override {
        cout << name << " лает: Гав-гав!" << endl;
    }

    void move() const override {
        cout << name << " бегает на четырёх лапах" << endl;
    }

    void fetch() const {
        cout << name << " приносит палку!" << endl;
    }
};

// Производный класс 2
class Bird : public Animal {
private:
    double wingSpan;
public:
    Bird(string n, double ws) : Animal(n), wingSpan(ws) {
        cout << "   Создана птица с размахом крыльев " << ws << " м" << endl;
    }

    ~Bird() {
        cout << "   Уничтожена птица: " << name << endl;
    }

    void makeSound() const override {
        cout << name << " чирикает: Чик-чирик!" << endl;
    }

    void move() const override {
        cout << name << " летает в небе" << endl;
    }

    void fly() const {
        cout << name << " парит в воздухе!" << endl;
    }
};

// Демонстрационная функция
void demonstratePolymorphism(Animal* animal) {
    cout << "\n--- Демонстрация полиморфизма ---" << endl;
    animal->info();
    animal->makeSound();
    animal->move();
}

int main() {
    // Подключение русского языка через setlocale
    setlocale(LC_ALL, "Russian");
    // Для Linux/Mac используйте: setlocale(LC_ALL, "ru_RU.UTF-8");
    // Для системной локали: setlocale(LC_ALL, "");

    cout << "=== ДЕМОНСТРАЦИЯ РАБОТЫ КЛАССОВ ===\n\n";

    // Создание объектов
    Dog dog("Шарик", "Овчарка");
    cout << endl;

    Bird bird("Кеша", 0.5);
    cout << endl;

    // Прямой вызов методов
    cout << "--- Прямой вызов методов ---" << endl;
    dog.makeSound();
    dog.move();
    dog.fetch();  // Специфичный метод Dog

    cout << endl;

    bird.makeSound();
    bird.move();
    bird.fly();   // Специфичный метод Bird

    cout << endl;

    // Полиморфизм через указатели на базовый класс
    cout << "--- Полиморфизм через указатели ---" << endl;

    Animal* animals[2];
    animals[0] = &dog;
    animals[1] = &bird;

    for (int i = 0; i < 2; i++) {
        demonstratePolymorphism(animals[i]);
    }

    // Работа с массивами
    cout << "\n--- Массив указателей на базовый класс ---" << endl;

    Animal* zoo[3];
    zoo[0] = new Dog("Рекс", "Доберман");
    zoo[1] = new Bird("Попугай", 0.3);
    zoo[2] = new Dog("Бобик", "Дворняжка");

    for (int i = 0; i < 3; i++) {
        cout << "\nЗверь " << i + 1 << ": ";
        zoo[i]->makeSound();
    }

    // Очистка памяти
    for (int i = 0; i < 3; i++) {
        delete zoo[i];
    }

    cout << "\n=== КОНЕЦ ДЕМОНСТРАЦИИ ===\n";

    return 0;
}