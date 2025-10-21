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
#include "text_color.h"//nao consegui incluir quando text_color.h tava na libs ver isso depois
#include <filesystem>
#include "charItens.h"
namespace fs = std::filesystem;

class DataBase{
    private:
    std::string title; // Titulo do gráfico
    std::string label; // Rótulo 
    std::string source; // A fonte da informação
    std::vector<BarChart> ChartItens; // Vector de BarCharts(gráficos em determinados instantes)
    
    std::set<std::string> uniqueCategories; // Categorias
    //std::vector<Color::value_t> colorCategories; //Cor Categoria
    std::unordered_map<std::string,Color::value_t> colorCategories;

    public:
    // Métodos setters para acessar os elementos da classe 
    void setTitle(const std::string& title){
        this->title = title;
    }
    void setLabel(const std::string& label){
        this->label = label;
    }
    void setSource(const std::string& source){
        this->source = source;
    }
    void setChartItens(const BarChart& ChartItem){
        this->ChartItens.push_back(ChartItem);
    }

     void setUniqueCategories(const std::string& category){
        this ->uniqueCategories.insert(category);
    }   

    void setColorCategories(const std::string& category, const Color::value_t& cor){
        this ->colorCategories[category] = cor;
    }

    
    // Métodos getters para retornar os elementos da classe
    std::string getTitle() const{
        return this->title;
    }
    
    std::string getLabel() const{
        return this->label;
    }


    std::string getSource() const{
        return this->source;
    }
    const std::vector<BarChart>& getChartItens() const{
        return this->ChartItens;
    }

    const std::set<std::string>& getUniqueCategories() const{
        return this -> uniqueCategories;
    }

    const std::unordered_map<std::string, Color::value_t>& getColorCategories() const{
        return this -> colorCategories;
    }
   
    bool parseLine(const std::string& line,
                   std::string& time_stamp,
                   std::string& bar_label, 
                   std::string& other_info,
                   int& value,
                   std::string& category) {


                int inicio{0};
                while(line[inicio]!= ','){
                    time_stamp += line[inicio];
                    inicio++;
                }

                int inicio2 = inicio + 1;
                while(line[inicio2]!= ','){
                    bar_label += line[inicio2];
                    inicio2++;
                }    

                int inicio3 = inicio2 + 1;
                while(line[inicio3]!= ','){
                    other_info += line[inicio3];
                    inicio3++;
                }

                int inicio4 = inicio3 + 1;
                std::string converte_value = "";
                while(line[inicio4] != ','){
                    converte_value+=line[inicio4];
                    inicio4++;
                }

                value = std::stoi(converte_value);

                int inicio5 = inicio4 + 1;
                while(inicio5 < line.size()){
                    category+=line[inicio5];
                    inicio5++;
                }
                
                return true;
        
                   }
   
    //Ler o arquivo
    bool readfile(RunningOpt& RunningOption){
        
        std::ifstream file(RunningOption.fileName);
    
        if(!file.is_open()){
            return false;
        }

       std::getline(file,title);
       std::getline(file,label);
       std::getline(file,source);

       std::string line;
       while(std::getline(file,line)){
        if(line.empty()) continue;

        int n_bars = std::stoi(line);

        BarChart barchart;
        std::string barchart_time_stamp;        

        for (int i = 0; i < n_bars; i++){

            if (!std::getline(file, line)) break;

            std::string time_stamp;
            std::string bar_label;
            std::string other_info;
            std::string category;
            int value;

            if(parseLine(line, time_stamp, bar_label, other_info, value, category)){
                BarItem item(bar_label,value,category);
                barchart.setBarItens(item);
                setUniqueCategories(item.category);
                if(barchart_time_stamp.empty()){
                    barchart_time_stamp = time_stamp;
                }

            }
        }
        
        barchart.setTimeStamp(barchart_time_stamp);
        barchart.sortBarItens();
        ChartItens.push_back(barchart);

       }
     
       file.close();
       return true;
    }

};

void help(){
std::cout << "Usage: bcr [<options>] <input_data_file>" << std::endl
    << "  Bar Chart Race options:" << std::endl
    << "      -b <num>  Number of bars printed in a single chart." << std::endl
    << "                The valid range depends on the terminal's height and font size. Default value is 5." << std::endl
    << "      -f <num>  Animation speed in frames per second (fps)." << std::endl
    << "                Valid range is [1, 48]. Default value is 24." << std::endl;


}

void bemvindo1(RunningOpt RO){
    std::cout << std::endl;
    for(int i = 0; i < 50;i++){
    std::cout << "=";
    }
    std::cout << std::endl;

    std::cout << "  Welcome to the Bar Chart Race v1.0\n";
    std::cout << "  Copyright (C) 2020, Selan R. dos Santos\n";

    for(int i = 0; i < 50;i++){
    std::cout << "=";
    }
    std::cout << std::endl;
    std::cout << std::endl;

    std::cout << Color::tcolor(">>> Preparing to read input file ",Color::GREEN,Color::BOLD) << 
    Color::tcolor("\"",Color::GREEN,Color::BOLD) << Color::tcolor(RO.fileName,Color::GREEN,Color::BOLD) << Color::tcolor("\"",Color::GREEN) << std::endl << std::endl;
    std::cout << Color::tcolor(">>> Processing data, please wait.",Color::GREEN,Color::BOLD) << std::endl;
}

void bemvindo2(DataBase db,RunningOpt RO){

    std::cout << Color::tcolor(">>> Input file successfuly read.",Color::GREEN,Color::BOLD) << std::endl << std::endl;

    //Diz quantos charts tem e quantas barras ao total
    if (db.getChartItens().empty()){
    std::cerr << "Erro: Nenhum dado foi carregado!" << std::endl;
    return;
    }
   
    const BarChart cha = db.getChartItens().at(0);
    int n_bars = cha.getBarItens().size();
    int n_categories = db.getUniqueCategories().size();
    
     //botar tamanho da tela
    std::cout << Color::tcolor(">>> We have ",Color::GREEN,Color::BOLD) << 
    Color::tcolor("\"",Color::GREEN,Color::BOLD) << Color::tcolor(std::to_string(db.getChartItens().size()),Color::GREEN,Color::BOLD) 
    << Color::tcolor("\"",Color::GREEN,Color::BOLD) << Color::tcolor(" charts, each with ",Color::GREEN,Color::BOLD) << 
    Color::tcolor("\"",Color::GREEN,Color::BOLD) << Color::tcolor(std::to_string(n_bars),Color::GREEN,Color::BOLD) 
    << Color::tcolor("\" bars",Color::GREEN,Color::BOLD)  << std::endl << std::endl;

   
    std::cout << Color::tcolor(">>> Animation speed is: ",Color::GREEN,Color::BOLD) << Color::tcolor(std::to_string(RO.fps), Color::GREEN,Color::BOLD) << std::endl;
    std::cout << Color::tcolor(">>> Title: ",Color::GREEN,Color::BOLD) << Color::tcolor(db.getTitle(), Color::GREEN,Color::BOLD) << std::endl;
    std::cout << Color::tcolor(">>> Value is: ",Color::GREEN,Color::BOLD) << Color::tcolor(db.getLabel(), Color::GREEN,Color::BOLD) << std::endl;
    std::cout << Color::tcolor(">>> Source: ",Color::GREEN,Color::BOLD) << Color::tcolor(db.getSource(), Color::GREEN,Color::BOLD) << std::endl;
    std::cout << Color::tcolor(">>> # of categories found: ",Color::GREEN,Color::BOLD) << Color::tcolor(std::to_string(n_categories), Color::GREEN,Color::BOLD) << std::endl;
    std::cout << Color::tcolor(">>> Press enter to begin the animation.",Color::GREEN,Color::BOLD) << std::endl;
    std::cin.get();
}
