#include <iostream>
#include "Header.h"                  // Include the header definitions
using namespace std;

// ================= VEHICLE IMPLEMENTATION =================
// Base constructor initializing the private member variables
Vehicle::Vehicle(string p, string mk, string md) {
    plate = p;
    make = mk;
    model = md;
}

// Return the license plate
string Vehicle::getplate() const {
    return plate;
}

// Return the manufacturer
string Vehicle::getMake() const {
    return make;
}

// Return the model name
string Vehicle::getModel() const {
    return model;
}

// Derived class constructors: pass parameters up to the parent constructor
Car::Car(string p, string mk, string md) : Vehicle(p, mk, md) {}
string Car::vehicleType() const { return "Car"; }

Truck::Truck(string p, string mk, string md) : Vehicle(p, mk, md) {}
string Truck::vehicleType() const { return "Truck"; }

Motorcycle::Motorcycle(string p, string mk, string md) : Vehicle(p, mk, md) {}
string Motorcycle::vehicleType() const { return "Motorcycle"; }

// ================= QUEUE IMPLEMENTATION =================
Queue::Queue() {                     // Initialize the circular queue state
    elements = 0;
    capacity = 15;
    frontindex = 0;
    backindex = -1;
    arr = new string[capacity];      // Dynamically allocate memory for the queue
}

int Queue::Length() {
    return elements;
}

void Queue::enqueue(string val) {
    if (isFull()) {
        cout << "Queue is full\n";
        return;
    }
    // Circular logic: if backindex reaches capacity, wrap around to 0
    backindex = (backindex + 1) % capacity;
    arr[backindex] = val;
    elements++;
}

void Queue::dequeue() {
    if (isEmpty()) {
        cout << "Queue is empty\n";
        return;
    }
    // Circular logic: advance frontindex and wrap around if necessary
    frontindex = (frontindex + 1) % capacity;
    elements--;
}

string Queue::front() {
    if (isEmpty()) return "";
    return arr[frontindex];
}

string Queue::back() {
    if (isEmpty()) return "";
    return arr[backindex];
}

bool Queue::isEmpty() { return elements == 0; }
bool Queue::isFull() { return elements == capacity; }

Queue::~Queue() {
    delete[] arr;                    // Prevent memory leaks by deleting dynamic array
}

// ================= PARKING LOT IMPLEMENTATION =================
ParkingLot::ParkingLot(int c, int t, int b) {
    carSlots = c;
    truckSlots = t;
    bikeSlots = b;
    parkedCount = 0;
}

// Loop through current parked vehicles to see if the plate is already registered
bool ParkingLot::alreadyExists(string plate) {
    for (int i = 0; i < parkedCount; i++) {
        if (parked[i]->getplate() == plate) return true;
    }
    return false;
}

// Add a vehicle's plate to the entry queue
void ParkingLot::enter(Vehicle* v) {
    if (alreadyExists(v->getplate())) {
        cout << "Duplicate entry not allowed: " << v->getplate() << endl;
        return;
    }
    entryQueue.enqueue(v->getplate());
    cout << v->getplate() << " added to queue\n";
}

// Helper function (Global scope) to validate and decrement slots based on type
bool assignSlotHelper(Vehicle* v, int& carSlots, int& truckSlots, int& bikeSlots) {
    string type = v->vehicleType();

    if (type == "Car") {
        if (carSlots <= 0) { cout << "No car slots available\n"; return false; }
        carSlots--;
    }
    else if (type == "Truck") {
        if (truckSlots <= 0) { cout << "No truck slots available\n"; return false; }
        truckSlots--;
    }
    else if (type == "Motorcycle") {
        if (bikeSlots <= 0) { cout << "No motorcycle slots available\n"; return false; }
        bikeSlots--;
    }
    return true;
}

// Main logic to move a vehicle from the queue to the actual parking slots
void ParkingLot::processEntry(Vehicle* vehicles[], int totalVehicles) {
    if (entryQueue.isEmpty()) {
        cout << "Queue is empty\n";
        return;
    }

    if (parkedCount >= 15) {          // Hard limit of 15 spots in the array
        cout << "Parking storage is full\n";
        return;
    }

    string plate = entryQueue.front(); // Get the next plate in line
    entryQueue.dequeue();             // Remove it from the queue

    Vehicle* v = NULL;                // Find the actual object pointer by matching the plate
    for (int i = 0; i < totalVehicles; i++) {
        if (vehicles[i]->getplate() == plate) {
            v = vehicles[i];
            break;
        }
    }

    if (v == NULL) {
        cout << "Vehicle not found\n";
        return;
    }

    if (alreadyExists(plate)) {       // Final check to prevent double parking
        cout << "Vehicle already parked: " << plate << endl;
        return;
    }

    // Try to assign a physical slot
    if (assignSlotHelper(v, carSlots, truckSlots, bikeSlots)) {
        parked[parkedCount] = v;      // Add pointer to the parked array
        parkedCount++;
        cout << plate << " parked successfully\n";
    }
}

// Logic to remove vehicle and shift elements in the array to fill the gap
void ParkingLot::exit(string plate) {
    for (int i = 0; i < parkedCount; i++) {
        if (parked[i]->getplate() == plate) {
            string type = parked[i]->vehicleType();

            // Increment available slots when vehicle leaves
            if (type == "Car") carSlots++;
            else if (type == "Truck") truckSlots++;
            else if (type == "Motorcycle") bikeSlots++;

            cout << plate << " exited\n";

            // Array shifting: move everything after the removed item one index to the left
            for (int j = i; j < parkedCount - 1; j++) {
                parked[j] = parked[j + 1];
            }

            parkedCount--;
            return;
        }
    }
    cout << "Vehicle not found\n";
}

// Print status summary
void ParkingLot::display() {
    cout << "\n--- Parking Status ---\n";
    cout << "Available Car Slots: " << carSlots << endl;
    cout << "Available Truck Slots: " << truckSlots << endl;
    cout << "Available Motorcycle Slots: " << bikeSlots << endl;

    cout << "\nParked Vehicles:\n";
    if (parkedCount == 0) {
        cout << "No vehicles parked\n";
    }
    else {
        // Iterate and call polymorphic methods (vehicleType) and getters
        for (int i = 0; i < parkedCount; i++) {
            cout << parked[i]->getplate()
                << " (" << parked[i]->vehicleType() << ") "
                << parked[i]->getMake() << " "
                << parked[i]->getModel() << endl;
        }
    }
    cout << "----------------------\n";
}