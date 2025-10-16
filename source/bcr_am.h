#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

struct Estado{
    bool bemvindo{true};
    bool lendo{false};
    bool correndo{false};    

};

struct BarItem{
    
    //std:: string other_info; // Informação sobre o dado que não será usado na vizualização
    std::string label; // Nome do dado
    int value{}; // O valor do item de dados a ser representado por uma única barra em um gráfico.
    std::string category; // Categoria ao qual os dados pertencem

    BarItem(std::string label, int value, std::string category){ // Construtor padrão

         //Passando os elementos para os atributos
       
        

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

};

struct  RunningOpt
{
    std::string fileName;
    int numberBar = 5;
    int fps = 24;
};



class AnimationController {
    public:
    void initialize(int argc, char* argv[] ,RunningOpt& RO){// tem que adicionar o help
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

    void process_events(RunningOpt RO, Estado& es){
        if(es.bemvindo){
            //Adicionar ler arquivo aqui
        }else if(es.lendo){
            //Esperar pelo enter tbm
        }else{
            //Tempo de espera  é aqui
        }
        
    }

    void update(){

    }

    void render(){

    }

    bool is_over(){

        return false;
    }



};