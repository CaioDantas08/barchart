#include <iostream>
#include <string>

enum Estado{

    iniciar = 0,
    bem-vindo,
    leitura,
    corrida,
    fim

}

struct BarItem{
    std::string time_stamp;
    std::string label;
    std:: string other_info;
    int value{};
    std::string category;

    BarItem(std::string time_stamp,std::string label, std::string other_info,
         int value, std::string category){

         this->time_stamp{time_stamp};
         this->label{label};
         this->other_info{other_info};
         this->value{value};
         this->category{category};

    }
    
};

class Barchart {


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