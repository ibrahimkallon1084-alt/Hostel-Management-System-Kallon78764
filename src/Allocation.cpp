#include "Allocation.h"

Allocation::Allocation() {
    id = 0;
    studentId = 0;
    roomId = 0;
    status = "Active";
}

Allocation::Allocation(int id, int studentId, int roomId, std::string status) {
    this->id = id;
    this->studentId = studentId;
    this->roomId = roomId;
    this->status = status;
}

int Allocation::getId() const {
    return id;
}

int Allocation::getStudentId() const {
    return studentId;
}

int Allocation::getRoomId() const {
    return roomId;
}

std::string Allocation::getStatus() const {
    return status;
}

void Allocation::setStatus(const std::string &status) {
    this->status = status;
}

void Allocation::display() const {
    std::cout << "Allocation ID: " << id << "\n";
    std::cout << "Student ID: " << studentId << "\n";
    std::cout << "Room ID: " << roomId << "\n";
    std::cout << "Status: " << status << "\n";
}
