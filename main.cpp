#include <iostream>

using namespace std;

class Animal {
private:
    string name;
    int age;

public:
    Animal() : name("NN"), age(5) {
        cout << "Animal() Constructor" << endl;
    }

    Animal(string name, int age) : name(name), age(age) {
        cout << "Animal(string name, int age) Constructor" << endl;
    }

    Animal(const Animal& animal) : name(animal.name), age(animal.age) {
        cout << "Animal(Animal) Copy Constructor" << endl;
    }

    virtual ~Animal() {
        cout << "Animal(~Animal) Destructor" << endl;
    }

    string getName() {
        return name;
    }

    int getAge() {
        return age;
    }

    void print() {
        cout << "Animal: " << name << " " << getAge() << endl;
    }

    void rename(string newName);

    void birthday();
};

void Animal::birthday() {
    age++;
    cout << "Animal Birthday: " << age << endl;
}

void Animal::rename(string newName) {
    name = newName;
    cout << "Animal Rename: " << name << endl;
}

class Tail {
private:
    int len;

public:
    Tail() : len(10) {
        cout << "Tail() Constructor" << endl;
    }

    Tail(int len) : len(len) {
        cout << "Tail(int len) Constructor" << endl;
    }

    Tail(const Tail &tail) : len(tail.len) {
        cout << "Tail(Tail) Copy Constructor" << endl;
    }

    ~Tail() {
        cout << "Tail() Destructor" << endl;
    }

    int getLen() {
        return len;
    }

    void print() {
        cout << "Tail: " << len << endl;
    }
};

class Owner {
private:
    string Name;

public:
    Owner() : Name("New owner") {
        cout << "Owner() Constructor" << endl;
    }

    Owner(string name) : Name(name) {
        cout << "Owner(string name) Constructor" << endl;
    }

    Owner(const Owner &owner) : Name(owner.Name) {
        cout << "Owner(Owner) Copy Constructor" << endl;
    }

    ~Owner() {
        cout << "Owner() Destructor" << endl;
    }

    string getName() {
        return Name;
    }

    void print() {
        cout << "Owner: " << Name << endl;
    }
};

class Dog : public Animal {
protected:
    string poroda;
    Tail tail;
    Owner *owner;

public:
    Dog() : Animal(), poroda("дворняшка"), tail() {
        owner = new Owner();
        cout << "Dog() Constructor" << endl;
    }

    Dog(string name, int age, string poroda, int tailLen, string ownerName) : Animal(name, age), poroda(poroda), tail(tailLen)  {
        owner = new Owner(ownerName);
        cout << "Dog(string name, int age, string poroda, int tailLen, string ownerName) Constructor" << endl;
    }

    Dog(const Dog &dog) : Animal(dog), poroda(dog.poroda), tail(dog.tail) {
        owner = dog.owner;
        cout << "Dog() Copy Constructor" << endl;
    }

    ~Dog() override {
        cout << "Dog() Destructor" << endl;
        delete owner;
    }

    void print() {
        cout << "Dog: " << endl;
        Animal::print();
        cout << "poroda: " << poroda << endl;
        tail.print();
        owner->print();
    }

    void bark() {
        cout << "Dog bark " << getName() << endl;
    }
};

class Cat : public Animal {
protected:
    string color;
    Tail *tail;
    Owner owner;

public:
    Cat() : Animal(), color("черный"), owner() {
        tail = new Tail();
        cout << "Cat() Constructor" << endl;
    }

    Cat(string name, int age, string color, int tailLen, string ownerName) : Animal(name, age), color(color), owner(ownerName) {
        tail = new Tail(tailLen);
        cout << "Cat(string name, int age, string color, int tailLen, string ownerName) \n";
    }

    Cat(const Cat &c) : Animal(c), color(c.color), owner(c.owner) {
        tail = new Tail(*c.tail);
        cout << "Cat(Cat) Copy Constructor" << endl;
    }

    ~Cat() override {
        cout << "Cat() Destructor" << endl;
        delete tail;
    }

    void print() {
        Animal::print();
        cout << "Cat color: " << color << endl;
        tail->print();
        owner.print();
    }
};

int main() {

    {
        Dog d1;
        Dog d2(d1);
    }

    Animal an1;
    Animal an2("animal", 10);
    Animal *an3 = new Animal(an2);
    delete an3;

    cout << endl;

    Dog d1("Sobaka", 10, "Krytaya", 10, "Kakoi to chel");
    Animal sliced = d1;
    sliced.print();

    cout << endl;

    Dog *d2 = new Dog(d1);
    d1.rename("barsik");

    d1.print();
    d2->print();

    delete d2;

    cout << endl;

    Cat c1("meowkaet", 10, "da", 10, "aga");
    c1.print();

    cout << endl;
}