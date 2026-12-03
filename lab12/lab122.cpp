#include <iostream>

using namespace std;

/*
    IMPORTANT: when a virtual member function of the base class is overridden in a derived class 
    the function to be called is determined during runtime => possible processing overhead (slowing down performance)

    Key Points
    - Inheritance models "is-a" relationships - derived classes are specialized versions of base classes

    - Access control maintains encapsulation - private for internal implementation, 
    protected for derived class access, public for external interface

    - Constructor chaining ensures proper initialization - derived constructors call 
    base constructors automatically or explicitly

    - Virtual destructors prevent memory leaks - essential when using polymorphism with base class pointers

   -  Method overriding customizes behavior - derived classes can redefine base class methods while maintaining interface compatibility

    
    Common Mistakes to Avoid
    - Forgetting virtual destructors in base classes designed for inheritance

    - Using private inheritance when public inheritance is intended

    - Accessing protected members from outside the inheritance hierarchy

    - Not calling base class constructors explicitly when parameters are needed

    - Creating inheritance hierarchies for "has-a" relationships instead of "is-a" relationships
*/

class Vehicle {
private:
    string brand;       // Immutable after creation
    int year;           // Manufacturing year    
protected:
    int maxSpeed;       // Derived classes may need for calculations
    bool engineRunning; // Common to all vehicles    
public:
    Vehicle(const string& b, int y, int speed) 
        : brand(b), year(y), maxSpeed(speed), engineRunning(false) {
        cout << year << " " << brand << " vehicle created" << endl;
    }    
    virtual ~Vehicle() {
        cout << year << " " << brand << " vehicle destroyed" << endl;
    }    
    virtual void displayInfo() const {
        cout << "Baze: " << year << " " << brand << " - Max Speed: " << maxSpeed 
             << " mph, Engine: " << (engineRunning ? "Running" : "Off") << endl;
    }    
    void startEngine() {
        if (!engineRunning) {
            engineRunning = true;
            cout << brand << " engine started" << endl;
        }
    }    
    void stopEngine() {
        if (engineRunning) {
            engineRunning = false;
            cout << brand << " engine stopped" << endl;
        }
    }    
    string getBrand() const { return brand; }
    int getYear() const { return year; }
};

class Car : public Vehicle {
private:
    int numDoors;
    bool trunkOpen;    
public:
    Car(const string& brand, int year, int maxSpeed, int doors) 
        : Vehicle(brand, year, maxSpeed), numDoors(doors), trunkOpen(false) {
        cout << "Car with " << doors << " doors created" << endl;
    }    
    ~Car() {
        cout << "Car " << getBrand() << " destroyed" << endl;
    }    
    void displayInfo() const override {
        Vehicle::displayInfo(); // calls base-class member function
        cout << "Type: Car, Doors: " << numDoors 
             << ", Trunk: " << (trunkOpen ? "Open" : "Closed") << endl;
    }    
    void openTrunk() {
        trunkOpen = true;
        cout << getBrand() << " trunk opened" << endl;
    }
};

class Truck : public Vehicle {
private:
    double payloadCapacity;
    double currentLoad;    
public:
    Truck(const string& brand, int year, int maxSpeed, double capacity) 
        : Vehicle(brand, year, maxSpeed), payloadCapacity(capacity), currentLoad(0.0) {
        cout << "Truck with " << capacity << " ton capacity created" << endl;
    }    
    ~Truck() {
        cout << "Truck " << getBrand() << " destroyed" << endl;
    }    
    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Type: Truck, Capacity: " << payloadCapacity 
             << " tons, Current Load: " << currentLoad << " tons" << endl;
    }    
    bool loadCargo(double weight) {
        if (currentLoad + weight <= payloadCapacity) {
            currentLoad += weight;
            cout << "Loaded " << weight << " tons" << endl;
            return true;
        }
        cout << "Cannot load - would exceed capacity!" << endl;
        return false;
    }
};

int main() {
    Truck myTruck = Truck("GM", 1995, 250, 5000);
    myTruck.displayInfo();
    myTruck.loadCargo(50);
    myTruck.displayInfo();
    return 0;
}
