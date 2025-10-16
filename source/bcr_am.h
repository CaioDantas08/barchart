#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>  

enum Estado{

    iniciar = 0,
    bem-vindo,
    leitura,
    corrida,
    fim

};

struct BarItem{
    
    //std:: string other_info; // Informação sobre o dado que não será usado na vizualização
    std::string label; // Nome do dado
    int value{}; // O valor do item de dados a ser representado por uma única barra em um gráfico.
    std::string category; // Categoria ao qual os dados pertencem

    BarItem(std::string label, int value, std::string category){ // Construtor padrão

         //Passando os elementos para os atributos
       
         this->label{label};
         this->value{value};
         this->category{category};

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


class AnimationController {

    void initialize(int argc, **char argv){

    }

    void process_events(){

    }

    void update(){

    }

    void render(){

    }

    bool is_over(){

        
    }



};