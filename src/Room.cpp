#include "Room.h"

Room::Room() {
    id = 0;
    type = "";
    capacity = 0;
    occupied = 0;
    feePerMonth = 0.0;
}

Room::Room(int id, std::string type, int capacity, int occupied, double feePerMonth) {
    this->id = id;
    this->type = type;
    this->capacity = capacity;
    this->occupied = occupied;
    this->feePerMonth = feePerMonth;
}

int Room::getId() const {
    return id;
}

std::string Room::getType() const {
    return type;
}

int Room::getCapacity() const {
    return capacity;
}

int Room::getOccupied() const {
    return occupied;
}

double Room::getFeePerMonth() const {
    return feePerMonth;
}

void Room::setType(const std::string &type) {
    this->type = type;
}

void Room::setCapacity(int capacity) {
    this->capacity = capacity;
}

void Room::setOccupied(int occupied) {
    this->occupied = occupied;
}

void Room::setFeePerMonth(double fee) {
    this->feePerMonth = fee;
}

int Room::getAvailableSlots() const {
    return capacity - occupied;
}

bool Room::hasVacancy() const {
    return occupied < capacity;
}

void Room::display() const {
    std::cout << "Room ID: " << id << "\n";
    std::cout << "Type: " << type << "\n";
    std::cout << "Capacity: " << capacity << "\n";
    std::cout << "Occupied: " << occupied << "\n";
    std::cout << "Available Slots: " << getAvailableSlots() << "\n";
    std::cout << "Fee per Month: " << feePerMonth << "\n";
}
