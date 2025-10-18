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

namespace fs = std::filesystem;

struct Estado{
    bool bemvindo{true};
    bool lendo{false};
    bool correndo{false};    

};

struct  RunningOpt
{
    std::string fileName;
    int numberBar = 5;
    int fps = 24;
    int width = 114;
    int height = 31;
};


struct BarItem{
    
    //std:: string other_info; // Informação sobre o dado que não será usado na vizualização
    std::string label; // Nome do dado
    int value{}; // O valor do item de dados a ser representado por uma única barra em um gráfico.
    std::string category; // Categoria ao qual os dados pertencem

    BarItem(std::string label, int value, std::string category){ // Construtor padrão

         //Passando os elementos para os atributos

         this->label = label;
         this->value = value;
         this->category = category;
       
    }

};


class BarChart{
    private:
    std::vector<BarItem> BarItens; // Vector de BarItem(itens do gráfico)
    std::string time_stamp; // Tempo em que os dados foram capturados
    
    public:
    // Métodos setters para acessar os elementos da classe
    void setTimeStamp(const std::string& time_stamp){
        this->time_stamp = time_stamp;
    }

    void setBarItens(const BarItem& BarItem){
        this->BarItens.push_back(BarItem);
    }

    // Ordenar em ordem decrescente após colocar todos os elementos(BarItens)
    void sortBarItens(){
        std::sort(BarItens.begin(),BarItens.end(),[](const BarItem& a, const BarItem& b){
                  return a.value > b.value; 
              });   
    }
    // Métodos getters para retornar os elementos da classe 
    std::string getTimeStamp() const{
        return this->time_stamp;
    }


    const std::vector<BarItem>& getBarItens() const{
        return this->BarItens;
    }


};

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




////////////////////////botar em outro arquivo////////////////////
void help(){
std::cout << "Usage: bcr [<options>] <input_data_file>" << std::endl
    << "  Bar Chart Race options:" << std::endl
    << "      -b <num>  Maximum number of bars in a single chart." << std::endl
    << "                The valid range depends on the terminal's height and font size. Default value is 5." << std::endl
    << "      -f <num>  Animation speed in frames per second (fps)." << std::endl
    << "                Valid range is [1, 48]. Default value is 24." << std::endl
    << "      -w <num>  Width of the screen in characters." << std::endl
    << "                This should be the number of characters that fit horizontally in the terminal. Default value is 114." << std::endl
    << Color::tcolor("                WARNING: IF THE VALUES DIFFER, IT MAY CAUSE VISUAL ISSUES", Color::BOLD) << std::endl
    << "      -a <num>  Height of the screen in characters." << std::endl
    << "                This should be the number of characters that fit vertically in the terminal. Default value is 31." << std::endl
    << Color::tcolor("                WARNING: IF THE VALUES DIFFER, IT MAY CAUSE VISUAL ISSUES", Color::BOLD) << std::endl;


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
   if((RO.numberBar*2)+10 > RO.height){
     const BarChart cha = db.getChartItens().at(0);
    int n_bars = cha.getBarItens().size();
        if((RO.height-10)/2 > n_bars){
            RO.numberBar = n_bars;
        }else{
            RO.numberBar = (RO.height-10)/2;
        }
    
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
      
    }else if(arg == "-w"){
        if(i+1 < argc){
            RO.width = std::stoi(argv[i+1]);
            i++;
        }else{
            std::cerr << "Missing argument";
        }
    }else if(arg == "-a"){
        if(i+1 < argc){
            RO.height = std::stoi(argv[i+1]);
            i++;
        }else{
            std::cerr << "Missing argument";
        }
    }else if(arg == "-h"){
        help();
        exit(0);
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
            system("clear");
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
        
        std::cout << "\033[H";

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


        int maxTamBarra = (RO.width/2) + (RO.width/10);
        for(int i = 0; i  < RO.numberBar; i++){
            std::cout << "\033[K";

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
   
    

    }

    bool is_over(){
         if(currentframe < database.getChartItens().size()-1){
            return false;
         }
        return true;
    }



};
