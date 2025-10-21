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
#include "database.h"

namespace fs = std::filesystem;







////////////////////////botar em outro arquivo////////////////////

void corCategorias(DataBase& db){
    for(int i = 0; i  < db.getUniqueCategories().size(); i++){
        int cor = i;
        while(cor >= Color::color_list.size()){
            cor = cor - Color::color_list.size();
        }
        auto pointer =  db.getUniqueCategories().begin();
        std::advance(pointer,i);
        db.setColorCategories(*pointer, Color::color_list[cor]);
    }
}


void checkNumberMaxBar(RunningOpt& RO, DataBase db){

     const BarChart cha = db.getChartItens().at(0);
    int n_bars = cha.getBarItens().size();
        if(RO.numberBar > n_bars){
            RO.numberBar = n_bars;
        }
}




class AnimationController {
    private:
    int currentframe{0};
    bool over{false};
    DataBase database;
    public:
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
         i++;
        }else{
            std::cerr << "Missing argument";
        }
      
    }
    else if (arg == "-f") {
        if(i+1 < argc){
            RO.fps = std::stoi(argv[i+1]);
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

    void process_events(RunningOpt& RO, Estado& es){
        if(es.bemvindo){
            //Adicionar ler arquivo aqui
            //dar um cout que esta preparando para ler o arquivo
            bemvindo1(RO);
            database.readfile(RO);
            corCategorias(database);
            checkNumberMaxBar(RO,database);
            es.bemvindo = false;
            es.lendo = true;

        }else if(es.lendo){
            bemvindo2(database,RO);
            //Esperar pelo enter tbm
            std::cin.get();
            for(int i = 0; i < 100; i++){
                std::cout << std::endl;
            }
            es.lendo = false;
        }else{
            //Tempo de espera  é aqui
        }
        
    }

    void update(){
        currentframe++;
       
    }

    void render(RunningOpt RO){
        //Substituir os numeros  para um so que o usario possa escolher
        //Aqui que vai incrementar para animacao
        
        // std::cout << "\033[H";

        BarChart barra = database.getChartItens().at(currentframe);
        
        std::cout << std::endl;
        //center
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
           // std::cout << "\033[K";

            std::string n_cat = barra.getBarItens().at(i).category;

            double div = (static_cast<double>(barra.getBarItens().at(i).value) / barra.getBarItens().at(0).value);
            float tamBarra =  div * maxTamBarra; 
            for(int k = 0; k < tamBarra; k++){
                std::cout << Color::tcolor("█",database.getColorCategories().at(n_cat),Color::BOLD);//A cor tem que mudar dependendo da categoria para isso tem que fazer uma liste cores e relacionar com a categoria
            }
            std::cout << " " << Color::tcolor(barra.getBarItens().at(i).label, database.getColorCategories().at(n_cat),Color::BOLD) << "  [" <<  barra.getBarItens().at(i).value <<"]";
            std::cout << std::endl << std::endl;

        }

        //Aqui tem que representar os numeros   
         for(int i = 0; i < RO.width;i++){
            std::cout<< Color::tcolor("-",Color::BOLD);
        }
        std::cout << std::endl << std::endl;
        std::cout << Color::tcolor(database.getLabel(),Color::BRIGHT_YELLOW);
        std::cout << std::endl << std::endl;

        std::cout << Color::tcolor(database.getSource(),Color::BOLD);
        std::cout << std::endl;

        if(RO.width > database.getUniqueCategories().size()*4){
        for(int i = 0; i < database.getUniqueCategories().size();i++){
            //Aqui botar as categorias e sua cor
            auto pointer =  database.getUniqueCategories().begin();
            std::advance(pointer,i);
            std::cout << Color::tcolor("█",database.getColorCategories().at(*pointer),Color::BOLD) << ": " << Color::tcolor(*pointer,database.getColorCategories().at(*pointer),Color::BOLD);
            std::cout << " ";
        }
        }
        std::cout << std::endl;
        std::cout << std::endl;
   
    

    }

    bool is_over(){
         if(currentframe < database.getChartItens().size()-1){
            return false;
         }
        return true;
    }



};
