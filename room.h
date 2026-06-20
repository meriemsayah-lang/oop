  #ifndef ROOM_H
#define ROOM_H


#include <vector>
#include <algorithm>
#include <memory>
#include "student.h"
class Room
{
    std::string roomNumber;
    int capacity;
    std::vector<std::weak_ptr<Student>> students;

public:
    Room(const std::string & = "unkown ", int = 0);
    bool addStudent(std::shared_ptr<Student>);
    bool removeStudent(std::shared_ptr<Student>);
    bool isFull()const ;
    bool isEmpty()const ;
    void setCapacity(int);
    void setRoomNumber(const std::string &);
    std::string getRoomNumber() const;
    int getCapacity() const;
    void display()const ;

    bool findStudentById(int ) const;
    std::vector<std::weak_ptr<Student>>getStudents()const ;
    int currentSize() const;
};

#endif