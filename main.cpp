#include <iostream>
#include <fstream>
#include <string>

class address{
    private:
        std::string name_city{};
        std::string name_street{};
        int number_house{};
        int number_flat{};
    public:
        address(std::string name_city, std::string name_street, int number_house, int number_flat){this->name_city=name_city; this->name_street=name_street; this->number_house=number_house; this->number_flat=number_flat;}
        std::string get_output_address(){
            return name_city+", "+name_street+", "+std::to_string(number_house)+", "+std::to_string(number_flat);
        }
};

int main(){
    std::ifstream file("in.txt");
    int number{};
    address** addresses=nullptr;
    if (file.is_open()){
        file>>number;
        addresses=new address*[number];
        std::string name_city{}, name_street{};
        int number_house{}, number_flat{};
        for (int i=0; i<number; ++i){
            file>>name_city>>name_street>>number_house>>number_flat;
            addresses[i]=new address(name_city, name_street, number_house, number_flat);
        }
        file.close();
    } else {
        std::cout<<"File not found"<<std::endl;
        return 1;
    }
    std::ofstream file2("out.txt",std::ios::out);
    if (file2.is_open()){
        file2<<number<<std::endl;
        for (int i=number-1; i>=0; --i){
            file2<<addresses[i]->get_output_address()<<std::endl;
        }
        file2.close();
    }
    if (addresses!=nullptr){
        for (int i=0; i<number; ++i){
            delete addresses[i];
        }
        delete[] addresses;
        addresses=nullptr;
    }
    return 0;
}