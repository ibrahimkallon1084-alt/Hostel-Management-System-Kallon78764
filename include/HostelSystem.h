#ifndef HOSTEL_SYSTEM_H
#define HOSTEL_SYSTEM_H

#include <vector>
#include "Student.h"
#include "Room.h"
#include "Allocation.h"

class HostelSystem {
private:
    std::vector<Student> students;
    std::vector<Room> rooms;
    std::vector<Allocation> allocations;

    // Helpers
    int findStudentIndexById(int studentId);
    int findRoomIndexById(int roomId);
    int findAllocationIndexById(int allocationId);
    int findActiveAllocationByStudentId(int studentId); // student active stay

    int generateStudentId();
    int generateRoomId();
    int generateAllocationId();

    // Admin operations
    void adminMenu();
    void adminAddRoom();
    void adminViewRooms();
    void adminViewAllAllocations();
    void adminForceReleaseAllocation();
    void adminReportsMenu();
    void reportRoomOccupancy();
    void reportTotalResidents();

    // Student operations
    void studentMenu();
    int studentRegister();
    int studentLogin(); // by ID
    void studentMainMenu(int studentId);
    void studentViewRooms();
    void studentRequestRoom(int studentId);
    void studentViewMyAllocation(int studentId);
    void studentCancelMyAllocation(int studentId);

public:
    HostelSystem();
    void run();
};

#endif
