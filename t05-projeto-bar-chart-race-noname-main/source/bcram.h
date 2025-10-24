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
#include <cmath>
#include "text_color.h"
#include <filesystem>
#include "database.h"

namespace fs = std::filesystem;

/*!
 * Associates each unique category with a certain color.

 * If there is more categories than colors in the list then
 * all categories will be assinged white.
 * 
 * @param db Reference to the Database containing the categories
 * and storing the color mapping.
 */

void corCategorias(DataBase& db){
    if(db.getUniqueCategories().size() < Color::color_list.size()){
    for(int i = 0; i  < db.getUniqueCategories().size(); i++){
        int cor = i;
        auto pointer =  db.getUniqueCategories().begin();
        std::advance(pointer,i);
        db.setColorCategories(*pointer, Color::color_list[cor]);
    }
    }else{
          for(int i = 0; i  < db.getUniqueCategories().size(); i++){
        int cor = 15;
        auto pointer =  db.getUniqueCategories().begin();
        std::advance(pointer,i);
        db.setColorCategories(*pointer, Color::color_list[cor]);
    }
    }
}



/*!
 * Class responsable for controling the animation process,
 * managing data, initilize and welcoming process.
 */
class AnimationController {
    private:
    int currentframe{0};
    bool over{false};
    DataBase database;
    public:
    
/*!
* Inicialization process, it will take the arguments of the user and
* pass to the program.
*
* @param argc Number of command-line arguments. 
* @param argv Vector with the arguments.
* @param RO Structure containing runtime options.
*/
    void initialize(int argc, char* argv[] ,RunningOpt& RO){
    
    if(argc == 1){
        
        help();
        exit(0);
    }
        for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    
    if (arg == "-b") {
        
        if(i+1 < argc){
         RO.numberBar = std::stoi(argv[i+1]);
            if(RO.numberBar > 15){
                RO.numberBar = 15;
            }else if(RO.numberBar < 1){
                RO.numberBar = 1;
            }
         i++;
        }else{
            std::cerr << "Missing argument";
        }
      
    }
    else if (arg == "-f") {
        if(i+1 < argc){
            RO.fps = std::stoi(argv[i+1]);
            if(RO.fps > 24){
                RO.fps = 24;
            }else if(RO.fps < 1){
                RO.fps = 1;
            }
            i++;
        }else{
            std::cerr << "Missing argument";
        }
      
    }else if (arg[0] != '-') {
        
      fs::path dirpath = argv[i];
      if (fs::exists(dirpath)) {RO.fileName = dirpath;}
      else {std::cerr << "File path " << dirpath.filename() << " does not exist."; break;}
    }
  }
    
    }


/*!
* Process events and manages the welcoming process.
*
* @param RO Structure containing runtime options.
* @param es Struct that controls the welcoming process.
*/
    void process_events(RunningOpt& RO, Estado& es){
        if(es.bemvindo){
            bemvindo1(RO);
            database.readfile(RO);
            corCategorias(database);
            es.bemvindo = false;
            es.lendo = true;

        }else if(es.lendo){
            bemvindo2(database,RO);
            for(int i = 0; i < 100; i++){
                std::cout << std::endl;
            }
            es.lendo = false;
        }
        
    }
/*!
* Updates the frame
*/
    void update(){
        currentframe++;
       
    }
/*!
* Renders the bar chart in the terminal
* Displays:
* - Title
* - TimeStamp
* - Colored bars
* - Labels
* - legend
* - data source
*
* @param RO Structure containing runtime options.
*/
    void render(RunningOpt RO){

        BarChart barra = database.getChartItens().at(currentframe);
        
        std::cout << std::endl;
        for(int i = 0; i < (RO.width/2) - database.getTitle().size()/2;i++){
            std::cout<< " ";
        }
        std::cout << Color::tcolor(database.getTitle(),Color::BRIGHT_BLUE) << std::endl;

        std::cout << std::endl;

        for(int i = 0; i < (RO.width/2) - (barra.getTimeStamp().size()+12)/2;i++){
            std::cout<< " ";
        }

        std::cout << Color::tcolor("Time Stamp: ", Color::BRIGHT_BLUE) << Color::tcolor(barra.getTimeStamp(),Color::BRIGHT_BLUE) << std::endl << std::endl;


        int maxTamBarra = (RO.width/2);
        for(int i = 0; i  < RO.numberBar; i++){

            std::string n_cat = barra.getBarItens().at(i).category;

            double div = (static_cast<double>(barra.getBarItens().at(i).value) / barra.getBarItens().at(0).value);
            float tamBarra =  div * maxTamBarra; 
            for(int k = 0; k < tamBarra; k++){
                std::cout << Color::tcolor("█",database.getColorCategories().at(n_cat),Color::BOLD);
            }
            std::cout << " " << Color::tcolor(barra.getBarItens().at(i).label, database.getColorCategories().at(n_cat),Color::BOLD) << "  [" <<  barra.getBarItens().at(i).value <<"]";
            std::cout << std::endl << std::endl;

        }
      
         for(int i = 0; i < RO.width;i++){
            std::cout<< Color::tcolor("-",Color::BOLD);
        }
        std::cout << std::endl;

        std::cout << std::endl;
        std::cout << Color::tcolor(database.getLabel(),Color::BRIGHT_YELLOW);
        std::cout << std::endl << std::endl;

        std::cout << Color::tcolor(database.getSource(),Color::BOLD);
        std::cout << std::endl;

        if(database.getUniqueCategories().size() < Color::color_list.size()){
        for(int i = 0; i < database.getUniqueCategories().size();i++){
            auto pointer =  database.getUniqueCategories().begin();
            std::advance(pointer,i);
            std::cout << Color::tcolor("█",database.getColorCategories().at(*pointer),Color::BOLD) << ": " << Color::tcolor(*pointer,database.getColorCategories().at(*pointer),Color::BOLD);
            std::cout << " ";
        }
        }
        std::cout << std::endl;
        std::cout << std::endl;
   
    

    }
/*
* Checks if it already displayed all ChartItens
*/
    bool is_over(){
         if(currentframe < database.getChartItens().size()-1){
            return false;
         }
        return true;
    }



};
