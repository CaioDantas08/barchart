#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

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

class Barchart {
    private:
    std::vector<BarItem> BarItens; // Vector de BarItem(itens do gráfico)
    std::string time_stamp; // Tempo em que os dados foram capturados

    public:

    // Métodos setters para acessar os elementos da classe
    void setTimeStamp(const std::string& time_stamp){
        this->time_stamp = time_stamp;
    }

    void setBarItens(const BarItem& BarItem){
        BarItens.push_back(BarItem);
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

class Database {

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