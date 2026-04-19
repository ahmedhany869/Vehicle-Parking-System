#ifndef VEHICLE_H                  // Header guard: prevents multiple inclusions of this file
#define VEHICLE_H                  // Define the macro for the header guard
#include <string>                  // Standard string library for plate, make, and model strings
using namespace std;               // Using the standard namespace

// ================= VEHICLE (Abstract Base Class) =================
class Vehicle {                    // Base class representing a general vehicle
private:
    string plate;                  // License plate identifier
    string make;                   // Manufacturer of the vehicle
    string model;                  // Specific model of the vehicle

public:
    // Constructor to initialize vehicle details
    Vehicle(string p, string mk, string md);

    // Getter methods to access private data members
    string getplate() const;
    string getMake() const;
    string getModel() const;

    // Virtual destructor: ensures derived class destructors are called correctly
    virtual ~Vehicle() {}

    // Pure virtual function: makes this an abstract class and must be implemented by children
    virtual string vehicleType() const = 0;
};

// ================= DERIVED VEHICLE CLASSES =================

class Car : public Vehicle {                  // Car inherits from Vehicle
public:
    Car(string p, string mk, string md);      // Constructor for Car
    string vehicleType() const override;      // Returns "Car"
};

class Truck : public Vehicle {                // Truck inherits from Vehicle
public:
    Truck(string p, string mk, string md);    // Constructor for Truck
    string vehicleType() const override;      // Returns "Truck"
};

class Motorcycle : public Vehicle {           // Motorcycle inherits from Vehicle
public:
    Motorcycle(string p, string mk, string md); // Constructor for Motorcycle
    string vehicleType() const override;      // Returns "Motorcycle"
};

// ================= QUEUE (Circular Buffer Implementation) =================
class Queue {                                 // Custom Queue to manage entry order
private:
    int elements, capacity;                   // Current count and max size
    int frontindex, backindex;                // Indices for tracking the start and end
    string* arr;                              // Dynamic array to store license plate strings

public:
    Queue();                                  // Default constructor (initializes capacity 15)
    int Length();                             // Returns number of elements in queue
    void enqueue(string val);                 // Adds a plate to the end
    void dequeue();                           // Removes a plate from the front
    string front();                           // Peeks at the front plate
    string back();                            // Peeks at the last plate
    bool isEmpty();                           // Returns true if queue is empty
    bool isFull();                            // Returns true if queue is full
    ~Queue();                                 // Destructor to free dynamic memory
};

// ================= PARKING LOT MANAGEMENT =================
class ParkingLot {                            // Manages slots and parking logic
private:
    int carSlots, truckSlots, bikeSlots;      // Counters for available spots per type
    Vehicle* parked[15];                      // Array of pointers to track parked vehicles (max 15)
    int parkedCount;                          // Current number of vehicles inside the lot
    Queue entryQueue;                         // Queue for vehicles waiting to enter

public:
    ParkingLot(int c, int t, int b);          // Constructor to set slot limits

    bool alreadyExists(string plate);         // Helper to check if a vehicle is already inside
    void enter(Vehicle* v);                   // Adds vehicle to the waiting queue
    void processEntry(Vehicle* vehicles[], int totalVehicles); // Moves vehicle from queue to slot
    void exit(string plate);                  // Removes vehicle and frees up a slot
    void display();                           // Prints current status and parked list
};

#endif                                        // End of VEHICLE_H guard