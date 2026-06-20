#include "menu.h"
Menu::Menu() {}
void Menu::setBreakfast(const std::vector<std::string> &v)
{
    breakfast = v;
}
void Menu::setLunch(const std::vector<std::string> &v)
{
    lunch = v;
}
void Menu::setDinner(const std::vector<std::string> &v)
{
    dinner = v;
}

void Menu::display() const
{
    std::cout << "the menu of today is " << std::endl;
    std::cout << "Breakfast :  ";
    for (const std::string &item : breakfast)
    {
        std::cout << item << " | ";
    }
    std::cout << std::endl;
    std::cout << "lunch : ";
    for (const std::string &item : lunch)
    {
        std::cout << item << " | ";
    }
    std::cout << std::endl;
    std::cout << "dinner : ";
    for (const std::string &item : dinner)
    {
        std::cout << item << " | ";
    }
    std::cout << std::endl;
}
const std::vector<std::string>&Menu:: getBreakfast()const {
    return breakfast ;
}
const std::vector<std::string>&Menu:: getLunch()const {
    return lunch ;
}
const std::vector<std::string>&Menu:: getDinner()const {
    return dinner; 
}
bool  Menu::addBreakfast(const std::string& item)
{
    for(const auto & i : breakfast){
        if(i==item ){
            return false ;
        }
    }
    breakfast.push_back(item);
    return true ;
}
bool  Menu::addLunch(const std::string& item)
{
    for(const auto & i : lunch ){
        if(i==item ){
            return false ;
        }
    }
    lunch.push_back(item);
    return true ;
}
bool  Menu::addDinner(const std::string& item)
{
        for(const auto & i : dinner){
        if(i==item ){
            return false ;
        }
    }
    dinner.push_back(item);
    return true ;
}
bool Menu::removeBreakfast(const std::string& item)
{
    auto it = std::find(breakfast.begin(), breakfast.end(), item);

    if (it == breakfast.end())
        return false;

    breakfast.erase(it);
    return true;
}
bool Menu::removeLunch(const std::string& item)
{
    auto it = std::find(lunch.begin(), lunch.end(), item);

    if (it == lunch.end())
        return false;

    lunch.erase(it);
    return true;
}
bool Menu::removeDinner(const std::string& item)
{
    auto it = std::find(dinner.begin(), dinner.end(), item);

    if (it == dinner.end())
        return false;

    dinner.erase(it);
    return true;
}
void Menu::clearAll(){
    breakfast.clear();
    lunch.clear();
    dinner.clear();
}