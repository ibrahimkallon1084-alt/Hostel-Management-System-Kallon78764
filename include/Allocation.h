#ifndef HOSTEL_ALLOCATION_H
#define HOSTEL_ALLOCATION_H

#include <iostream>

class Allocation {
private:
    int id;
    int studentId;
    int roomId;
    std::string status;   // "Active", "Cancelled"

public:
    Allocation();
    Allocation(int id, int studentId, int roomId, std::string status);

    int getId() const;
    int getStudentId() const;
    int getRoomId() const;
    std::string getStatus() const;

    void setStatus(const std::string &status);

    void display() const;
};

#endif
