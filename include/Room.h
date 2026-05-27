#ifndef HOSTEL_ROOM_H
#define HOSTEL_ROOM_H

#include <string>
#include <iostream>

class Room {
private:
    int id;
    std::string type;     // e.g., "Single", "Double"
    int capacity;         // how many students can stay
    int occupied;         // current occupancy
    double feePerMonth;

public:
    Room();
    Room(int id, std::string type, int capacity, int occupied, double feePerMonth);

    int getId() const;
    std::string getType() const;
    int getCapacity() const;
    int getOccupied() const;
    double getFeePerMonth() const;

    void setType(const std::string &type);
    void setCapacity(int capacity);
    void setOccupied(int occupied);
    void setFeePerMonth(double fee);

    int getAvailableSlots() const;
    bool hasVacancy() const;

    void display() const;
};

#endif
