#ifndef RESTAURANT_H
#define RESTAURANT_H

#include<vector>
#include<memory>
#include "student.h"
#include "menu.h"
#include<algorithm>
#include <sstream>   //to use the strignstream
#include <fstream>   // to use the file stream
#include <string>    // to use the function getline
#include <cctype>

class Restaurant {
    std::string name ; 
    int capacity ;  
    Menu dailyMenu ;
    std::vector<std::weak_ptr< Student>> students;
    public:
    Restaurant(const std::string & ="unkown", int = 0 );
    bool addStudent( std::shared_ptr<Student> ); 
    bool removeStudent(int id  );
    bool isFull()const  ; 
    bool isEmpty()const  ;
    void display()const  ; 
    void setCapacity(int);
    const std::string  & getName()const ; 
    int getCapacity()const ;
    Menu& getMenu() ;
    void cleanUp();
  const std::vector<std::weak_ptr<Student>> & getStudents() const;
  void setName(const std::string& name);
  void saveToFile()const ;
  void loadFromFile() ;


};

#endif 