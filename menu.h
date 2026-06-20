#ifndef MENU_H
#define MENU_H
#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
class Menu{
    std::vector<std::string> breakfast ; 
    std::vector<std::string> lunch ; 
    std::vector<std::string>dinner ; 
    public:
    Menu();
    void setBreakfast(const  std::vector<std::string>& );
    void setLunch(const std::vector<std::string> & );
    void setDinner(const std::vector<std::string> &  );
    void display()const ;
    const std::vector<std::string>& getBreakfast()const ;
    const std::vector<std::string>& getLunch()const;
    const std::vector<std::string>& getDinner()const ;
    bool addBreakfast(const std::string& item);
    bool addLunch(const std::string& item);
   bool addDinner(const std::string& item);

    bool removeBreakfast(const std::string& item);
    bool removeLunch(const std::string& item);
    bool removeDinner(const std::string& item);
   void clearAll();
};

#endif 