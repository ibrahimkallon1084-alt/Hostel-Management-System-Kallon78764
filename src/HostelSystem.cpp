#include "HostelSystem.h"
#include <iostream>
#include <limits>

using namespace std;

HostelSystem::HostelSystem() {
    // Seed some rooms for demo
    rooms.push_back(Room(1, "Single", 1, 0, 1000.0));
    rooms.push_back(Room(2, "Double", 2, 0, 800.0));
    rooms.push_back(Room(3, "Triple", 3, 0, 600.0));
}

// ===== Helper finders =====

int HostelSystem::findStudentIndexById(int studentId) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].getId() == studentId) return i;
    }
    return -1;
}

int HostelSystem::findRoomIndexById(int roomId) {
    for (int i = 0; i < (int)rooms.size(); i++) {
        if (rooms[i].getId() == roomId) return i;
    }
    return -1;
}

int HostelSystem::findAllocationIndexById(int allocationId) {
    for (int i = 0; i < (int)allocations.size(); i++) {
        if (allocations[i].getId() == allocationId) return i;
    }
    return -1;
}

int HostelSystem::findActiveAllocationByStudentId(int studentId) {
    for (int i = 0; i < (int)allocations.size(); i++) {
        if (allocations[i].getStudentId() == studentId &&
            allocations[i].getStatus() == "Active") {
            return i;
        }
    }
    return -1;
}

// ===== ID generators =====

int HostelSystem::generateStudentId() {
    return (int)students.size() + 1;
}

int HostelSystem::generateRoomId() {
    return (int)rooms.size() + 1;
}

int HostelSystem::generateAllocationId() {
    return (int)allocations.size() + 1;
}

// ===== Admin operations =====

void HostelSystem::adminAddRoom() {
    string type;
    int capacity;
    double fee;

    cout << "Enter room type (Single/Double/Triple): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, type);
    cout << "Enter capacity: ";
    cin >> capacity;
    cout << "Enter fee per month: ";
    cin >> fee;

    if (capacity <= 0 || fee <= 0) {
        cout << "Invalid capacity or fee.\n";
        return;
    }

    int id = generateRoomId();
    rooms.push_back(Room(id, type, capacity, 0, fee));
    cout << "Room added with ID: " << id << "\n";
}

void HostelSystem::adminViewRooms() {
    if (rooms.empty()) {
        cout << "No rooms available.\n";
        return;
    }
    cout << "=== Rooms ===\n";
    for (int i = 0; i < (int)rooms.size(); i++) {
        cout << "------------------------\n";
        rooms[i].display();
    }
}

void HostelSystem::adminViewAllAllocations() {
    if (allocations.empty()) {
        cout << "No allocations.\n";
        return;
    }
    cout << "=== All Allocations ===\n";
    for (int i = 0; i < (int)allocations.size(); i++) {
        cout << "------------------------\n";
        allocations[i].display();
    }
}

void HostelSystem::adminForceReleaseAllocation() {
    if (allocations.empty()) {
        cout << "No allocations to release.\n";
        return;
    }

    int allocationId;
    cout << "Enter Allocation ID to cancel/release: ";
    cin >> allocationId;

    int aIndex = findAllocationIndexById(allocationId);
    if (aIndex == -1) {
        cout << "Allocation not found.\n";
        return;
    }

    Allocation &alloc = allocations[aIndex];
    if (alloc.getStatus() != "Active") {
        cout << "Allocation is already " << alloc.getStatus() << ".\n";
        return;
    }

    int rIndex = findRoomIndexById(alloc.getRoomId());
    if (rIndex != -1) {
        int current = rooms[rIndex].getOccupied();
        rooms[rIndex].setOccupied(current - 1);
    }

    alloc.setStatus("Cancelled");
    cout << "Allocation released.\n";
}

// Reports

void HostelSystem::reportRoomOccupancy() {
    if (rooms.empty()) {
        cout << "No rooms.\n";
        return;
    }

    cout << "\n=== Room Occupancy Report ===\n";
    for (int i = 0; i < (int)rooms.size(); i++) {
        cout << "Room ID: " << rooms[i].getId()
             << " | Type: " << rooms[i].getType()
             << " | Occupied: " << rooms[i].getOccupied()
             << " / " << rooms[i].getCapacity() << "\n";
    }
}

void HostelSystem::reportTotalResidents() {
    int count = 0;
    for (int i = 0; i < (int)allocations.size(); i++) {
        if (allocations[i].getStatus() == "Active") count++;
    }
    cout << "\n=== Total Active Residents ===\n";
    cout << "Active residents: " << count << "\n";
}

void HostelSystem::adminReportsMenu() {
    int choice;
    do {
        cout << "\n--- Reports Menu ---\n";
        cout << "1. Room Occupancy\n";
        cout << "2. Total Active Residents\n";
        cout << "0. Back to Admin Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: reportRoomOccupancy(); break;
            case 2: reportTotalResidents(); break;
            case 0: cout << "Returning to Admin Menu...\n"; break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

void HostelSystem::adminMenu() {
    int choice;
    do {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add Room\n";
        cout << "2. View Rooms\n";
        cout << "3. View All Allocations\n";
        cout << "4. Force Release Allocation\n";
        cout << "5. Reports\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: adminAddRoom(); break;
            case 2: adminViewRooms(); break;
            case 3: adminViewAllAllocations(); break;
            case 4: adminForceReleaseAllocation(); break;
            case 5: adminReportsMenu(); break;
            case 0: cout << "Returning to main menu...\n"; break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

// ===== Student operations =====

int HostelSystem::studentRegister() {
    string name, department, contact;
    int year;

    cout << "Enter your full name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);
    cout << "Enter department: ";
    getline(cin, department);
    cout << "Enter year of study (1-4): ";
    cin >> year;
    cout << "Enter contact (phone/email): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, contact);

    if (year < 1 || year > 6) {
        cout << "Invalid year.\n";
        return 0;
    }

    int id = generateStudentId();
    students.push_back(Student(id, name, department, year, contact));
    cout << "Registration successful. Your Student ID is: " << id << "\n";
    return id;
}

int HostelSystem::studentLogin() {
    int id;
    cout << "Enter your Student ID: ";
    cin >> id;

    int index = findStudentIndexById(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return 0;
    }

    cout << "Welcome, " << students[index].getName() << "!\n";
    return id;
}

void HostelSystem::studentViewRooms() {
    adminViewRooms();
}

void HostelSystem::studentRequestRoom(int studentId) {
    if (rooms.empty()) {
        cout << "No rooms available.\n";
        return;
    }

    // Check if student already has an active allocation
    int existing = findActiveAllocationByStudentId(studentId);
    if (existing != -1) {
        cout << "You already have an active room allocation.\n";
        return;
    }

    studentViewRooms();
    int roomId;
    cout << "Enter Room ID to request: ";
    cin >> roomId;

    int rIndex = findRoomIndexById(roomId);
    int sIndex = findStudentIndexById(studentId);

    if (rIndex == -1 || sIndex == -1) {
        cout << "Invalid room or student.\n";
        return;
    }

    if (!rooms[rIndex].hasVacancy()) {
        cout << "Selected room is full.\n";
        return;
    }

    int allocId = generateAllocationId();
    allocations.push_back(Allocation(allocId, studentId, roomId, "Active"));

    rooms[rIndex].setOccupied(rooms[rIndex].getOccupied() + 1);

    cout << "Room allocated successfully. Allocation ID: " << allocId << "\n";
    cout << "Monthly fee: " << rooms[rIndex].getFeePerMonth() << "\n";
}

void HostelSystem::studentViewMyAllocation(int studentId) {
    int aIndex = findActiveAllocationByStudentId(studentId);
    if (aIndex == -1) {
        cout << "You have no active allocation.\n";
        return;
    }

    cout << "=== Your Active Allocation ===\n";
    allocations[aIndex].display();

    int rIndex = findRoomIndexById(allocations[aIndex].getRoomId());
    if (rIndex != -1) {
        cout << "Room Details:\n";
        rooms[rIndex].display();
    }
}

void HostelSystem::studentCancelMyAllocation(int studentId) {
    int aIndex = findActiveAllocationByStudentId(studentId);
    if (aIndex == -1) {
        cout << "You have no active allocation to cancel.\n";
        return;
    }

    int confirm;
    cout << "Are you sure you want to cancel your allocation? (1 = Yes, 0 = No): ";
    cin >> confirm;
    if (confirm != 1) {
        cout << "Cancellation aborted.\n";
        return;
    }

    Allocation &alloc = allocations[aIndex];
    int rIndex = findRoomIndexById(alloc.getRoomId());
    if (rIndex != -1) {
        int current = rooms[rIndex].getOccupied();
        rooms[rIndex].setOccupied(current - 1);
    }

    alloc.setStatus("Cancelled");
    cout << "Allocation cancelled.\n";
}

void HostelSystem::studentMainMenu(int studentId) {
    int choice;
    do {
        cout << "\n--- Student Menu ---\n";
        cout << "1. View Rooms\n";
        cout << "2. Request Room\n";
        cout << "3. View My Allocation\n";
        cout << "4. Cancel My Allocation\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: studentViewRooms(); break;
            case 2: studentRequestRoom(studentId); break;
            case 3: studentViewMyAllocation(studentId); break;
            case 4: studentCancelMyAllocation(studentId); break;
            case 0: cout << "Logging out...\n"; break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

void HostelSystem::studentMenu() {
    int choice;
    do {
        cout << "\n--- Student Access ---\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int id = studentRegister();
                if (id != 0) studentMainMenu(id);
                break;
            }
            case 2: {
                int id = studentLogin();
                if (id != 0) studentMainMenu(id);
                break;
            }
            case 0:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice.\n";
                break;
        }
    } while (choice != 0);
}

// ===== Main run =====

void HostelSystem::run() {
    int choice;
    do {
        cout << "\n=== Hostel Management System ===\n";
        cout << "1. Student\n";
        cout << "2. Admin\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: studentMenu(); break;
            case 2: adminMenu(); break;
            case 0: cout << "Exiting system...\n"; break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);
}
