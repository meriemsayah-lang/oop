#ifndef DORMITORY_H
#define DORMITORY_H
#include <memory>
#include<vector>
#include "room.h"
#include "restaurant.h"
#include "student.h"
class Dormitory {
    std::string name ; 
    int capacity ; 
    std::vector<std::unique_ptr<Room>>rooms;
    Restaurant restaurant ; 
   
    public :
    Dormitory(const std::string & ="dorm" , int = 0, const std::string& ="restaurant",int=0);
    bool addStudent( std::shared_ptr<Student> );
    bool removeStudent(  std::shared_ptr<Student> );
    bool isFull()const  ;//hasReachedMaxRooms()
    bool isEmpty()const ;
    void setName(const std::string &);
   
    std::string getName()const; 
    void setCapacity(int );
    int getCapacity()const ; 
    void display ()const ;
   
    bool addRoom(std::unique_ptr<Room> r);
    bool removeRoom(const std::string &);
    const std::vector<std::unique_ptr<Room>>& getRooms()const ;
    std::string findStudentRoomById(int )const;
    Room * findRoom(const std::string & )const ;
    Restaurant & getRestaurant();
    const Restaurant & getRestaurant()const ;
    bool addStudentToRestaurant(int);
     std::shared_ptr<Student> findStudent(int );
    
};
#endif