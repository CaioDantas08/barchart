#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <cstdlib> 
#include <set>
#include <sstream>
#include <filesystem>
#include <unordered_map>
#include <stdlib.h>
#include "text_color.h"
#include <filesystem>


/*!
 * Represents the current state of the application.
 */
struct Estado{
    bool bemvindo{true};
    bool lendo{false};
    bool correndo{false};    
    
};

/*!
 * Holds runtime options for the application.
 */
struct  RunningOpt
{
    std::string fileName;
    int numberBar = 5;
    int fps = 24;
    int width = 114; //Isnt going to be changed by the user

    
};

/*!
 * Represents a single item in the bar chart.
 */
struct BarItem{

    std::string label;
    int value{};
    std::string category;

/*!
* Constructor for BarItem
*
* @param label The label of the bar
* @param value The value of the bar
* @param category The category of the bar
*/
    BarItem(std::string label, int value, std::string category){

         this->label = label;
         this->value = value;
         this->category = category;
       
    }

};

/*!
 * Represents a bar chart containing multiple BarItems.
 */
class BarChart{
    private:
    std::vector<BarItem> BarItens;
    std::string time_stamp;
    
    public:
 
    void setTimeStamp(const std::string& time_stamp){
        this->time_stamp = time_stamp;
    }

    void setBarItens(const BarItem& BarItem){
        this->BarItens.push_back(BarItem);
    }

    void sortBarItens(){
        std::sort(BarItens.begin(),BarItens.end(),[](const BarItem& a, const BarItem& b){
                  return a.value > b.value; 
              });   
    }

    std::string getTimeStamp() const{
        return this->time_stamp;
    }
    
    const std::vector<BarItem>& getBarItens() const{
        return this->BarItens;
    }


};


